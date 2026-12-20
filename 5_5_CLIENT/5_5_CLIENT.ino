/*
 * KODE 2: ESP32 CLIENT (Pengirim & Pembaca Tombol)
 * Peran: Wifi Station (Connect ke Server)
 */

#include <WiFi.h>
#include <HTTPClient.h>

// --- KONFIGURASI JARINGAN ---
// HARUS SAMA PERSIS dengan yang ada di Kode Server
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "CHANGE_ME_WIFI_PASSWORD";

// IP Address Default ESP32 saat mode AP adalah 192.168.4.1
String serverURL = "http://192.168.4.1/update";

// --- PIN TOMBOL ---
const int btn1 = 17;
const int btn2 = 18;
const int btn3 = 19;
const int btn4 = 23;

void setup() {
  Serial.begin(115200);

  // Setup Tombol dengan Pullup Internal
  pinMode(btn1, INPUT_PULLUP);
  pinMode(btn2, INPUT_PULLUP);
  pinMode(btn3, INPUT_PULLUP);
  pinMode(btn4, INPUT_PULLUP);

  // Connect ke Wifi Server
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  Serial.print("Menghubungkan ke Server ESP32");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nTerhubung ke Server!");
}

void loop() {
  // Cek koneksi wifi
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;

    // Baca status tombol (Logic terbalik: LOW = ditekan = 1)
    int s1 = !digitalRead(btn1);
    int s2 = !digitalRead(btn2);
    int s3 = !digitalRead(btn3);
    int s4 = !digitalRead(btn4);

    // Membuat URL Query String
    // Contoh hasil: http://192.168.4.1/update?s1=1&s2=0&s3=1&s4=0
    String url = serverURL + "?s1=" + String(s1) +
                 "&s2=" + String(s2) +
                 "&s3=" + String(s3) +
                 "&s4=" + String(s4);

    // Memulai koneksi
    http.begin(url);

    // Kirim Request GET
    int httpCode = http.GET();

    if (httpCode > 0) {
       Serial.printf("Dikirim: %s | Response: %d\n", url.c_str(), httpCode);
    } else {
      Serial.printf("Gagal kirim! Error: %s\n", http.errorToString(httpCode).c_str());
    }

    http.end(); // Tutup koneksi
  }

  // Delay kecil agar tidak membanjiri server (Rate limiting)
  // 50-100ms cukup responsif untuk manusia
  delay(100);
}
