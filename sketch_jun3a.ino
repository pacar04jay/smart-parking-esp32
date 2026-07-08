#define BLYNK_TEMPLATE_ID "TMPL6wwXzBAk8"
#define BLYNK_TEMPLATE_NAME "Parking Smart"
#define BLYNK_AUTH_TOKEN "gxFqZQp2e1cnT1KuaQVhE7qDOzFaCmjJ"

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <ESP32Servo.h>

// ================= WIFI =================
char ssid[] = "arya";
char pass[] = "aryaa777";

// ================= PIN ==================
#define TRIG_PIN   19
#define ECHO_PIN   27
#define SERVO_PIN  13
#define IR_PIN     23
#define LED_PIN    4

Servo palang;
BlynkTimer timer;

// ================= VARIABEL =================
bool palangTerbuka = false;

const int kapasitasMaks = 10;
int jumlahMobil = 0;

bool irTerhalang = false;
unsigned long waktuTerhalang = 0;

const float JARAK_DETEKSI = 15.0;

// ================= FUNGSI SERVO + LED =================
void bukaPalang() {
  if (!palangTerbuka) {
    palang.write(90);
    palangTerbuka = true;
    digitalWrite(LED_PIN, HIGH);  // <-- dibalik
  }
}

void tutupPalang() {
  if (palangTerbuka) {
    palang.write(0);
    palangTerbuka = false;
    digitalWrite(LED_PIN, LOW); // <-- dibalik
  }
}

// ================= ULTRASONIK =================
float ukurJarak() {
  const int jumlahSampel = 5;
  float total = 0;
  int valid = 0;

  for (int i = 0; i < jumlahSampel; i++) {
    digitalWrite(TRIG_PIN, LOW);
    delayMicroseconds(2);
    digitalWrite(TRIG_PIN, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIG_PIN, LOW);

    long duration = pulseIn(ECHO_PIN, HIGH, 30000);

    if (duration > 0) {
      float jarak = duration * 0.0343 / 2.0;
      if (jarak < 200) {
        total += jarak;
        valid++;
      }
    }

    delayMicroseconds(30000);
  }

  if (valid == 0) return 400;
  return total / valid;
}

// ================= CEK SENSOR =================
void cekSensor() {
  float jarak = ukurJarak();
  bool irSekarang = digitalRead(IR_PIN);
  String status;

  // ======== CEK IR SENSOR ========
  if (irSekarang == LOW && !irTerhalang) {
    irTerhalang = true;
    waktuTerhalang = millis();
  }

  if (irSekarang == HIGH && irTerhalang) {
    if (millis() - waktuTerhalang > 800) {
      if (jumlahMobil < kapasitasMaks) {
        jumlahMobil++;
        Blynk.logEvent(
          "parking_alert",
          "Mobil masuk. Total: " + String(jumlahMobil)
        );
      }
    }
    irTerhalang = false;
  }

  // ======== PARKIR PENUH ========
  if (jumlahMobil >= kapasitasMaks) {
    status = "PARKIR PENUH";
    tutupPalang(); // tutup paksa + LED mati
  }

  // ======== MASIH ADA SLOT ========
  else {
    if (jarak > 0 && jarak <= JARAK_DETEKSI) {
      status = "SILAHKAN MASUK";
      bukaPalang(); // buka servo + LED nyala
    }
    else {
      status = "MENUNGGU KENDARAAN";
      tutupPalang(); // tutup servo + LED mati
    }
  }

  // ======== KIRIM KE BLYNK ========
  Blynk.virtualWrite(V0, jarak);
  Blynk.virtualWrite(V1, jumlahMobil);
  Blynk.virtualWrite(V2, kapasitasMaks - jumlahMobil);
  Blynk.virtualWrite(V3, status);
}

// ================= SETUP =================
void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(IR_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);

  digitalWrite(LED_PIN, LOW);

  palang.setPeriodHertz(50);
  palang.attach(SERVO_PIN, 500, 2400);
  palang.write(0);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  timer.setInterval(500L, cekSensor);
}

// ================= LOOP =================
void loop() {
  Blynk.run();
  timer.run();
}