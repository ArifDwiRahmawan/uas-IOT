#define BLYNK_TEMPLATE_ID "TMPL6yQULa3KQ"
#define BLYNK_TEMPLATE_NAME "arif"
#define BLYNK_AUTH_TOKEN "oU5oJF164wcSk6YxMUeJV0AjXihyDujo"  // Arif

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <DHT11.h>

// ================== BLYNK & WIFI ==================
char auth[] = BLYNK_AUTH_TOKEN;
char ssid[] = "vivo Y22";
char pass[] = "12345678";

// ================== SENSOR ==================
const int sensorPin = 32;
DHT11 dht11(sensorPin);

// ================== VIRTUAL PIN ==================
#define VPIN_SUHU V0
#define VPIN_HUMID V1
#define VPIN_STATUS V2  // LED ONLINE / OFFLINE

// ================== TIMER ==================
BlynkTimer timer;

// ================== SETUP ==================
void setup() {
  Serial.begin(115200);
  Serial.println("Mulai...");



  Blynk.begin(auth, ssid, pass);

  Serial.println("Menunggu koneksi Blynk...");
}

// ================== SAAT TERHUBUNG KE BLYNK ==================

BLYNK_CONNECTED() {
  Blynk.virtualWrite(VPIN_STATUS, 0);  // LED ON (OFFLINE)
  delay(2000);
  Serial.println("Blynk Connected");
  Blynk.virtualWrite(VPIN_STATUS, 1);  // LED ON (ONLINE)
}
// ================== LOOP ==================
void loop() {
  Blynk.run();
  timer.run();
}

// ================== BACA SENSOR ==================
void bacaSuhu() {
  int temperature = dht11.readTemperature();
  int humidity = dht11.readHumidity();

  Serial.print("Suhu: ");
  Serial.print(temperature);
  Serial.print(" °C | Kelembapan: ");
  Serial.print(humidity);
  Serial.println(" %");

  Blynk.virtualWrite(VPIN_SUHU, temperature);
  Blynk.virtualWrite(VPIN_HUMID, humidity);
}

// ================== TIMER SETUP ==================
void setupTimer() {
  timer.setInterval(1000L, bacaSuhu);  // tiap 1 detik
}

// ================== PANGGIL TIMER SETELAH CONNECT ==================
BLYNK_WRITE_DEFAULT() {
  // kosong, cuma placeholder
}

// Tambahkan ini di akhir setup()
__attribute__((constructor)) void initTimer() {
  setupTimer();
}
