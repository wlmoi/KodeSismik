/*
 * KODE 2: ESP32 CLIENT (SUMBER SINYAL)
 * Peran: Membaca Generator Sinyal, Kirim ke Server.
 */

#include <WiFi.h>
#include <HTTPClient.h>

// --- KONFIGURASI ---
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "CHANGE_ME_WIFI_PASSWORD";
String serverUrl = "http://192.168.4.1/set?val=";

// Pin Input dari Generator Sinyal (Gunakan Pin yang support INPUT saja aman)
const int signalPin = 34;

// Variabel Volatile untuk Interupsi
volatile bool signalChanged = false;
volatile int signalState = 0;

// Interrupt Service Routine (ISR)
// Fungsi ini jalan otomatis saat tegangan generator berubah
void IRAM_ATTR handleSignalChange() {
  signalState = digitalRead(signalPin);
  signalChanged = true;
}

void setup() {
  Serial.begin(115200);

  pinMode(signalPin, INPUT);

  // Attach Interrupt pada perubahan (CHANGE): baik naik (RISING) atau turun (FALLING)
  attachInterrupt(digitalPinToInterrupt(signalPin), handleSignalChange, CHANGE);

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  Serial.print("Menghubungkan WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nTerhubung! Siap mengukur latency.");
}

void loop() {
  // Cek apakah baru saja ada perubahan sinyal dari generator
  if (signalChanged) {
    // Reset flag segera
    signalChanged = false;

    if (WiFi.status() == WL_CONNECTED) {
      HTTPClient http;

      // Ambil waktu awal (software latency measurement)
      unsigned long startTime = micros();

      // Kirim Request: http://192.168.4.1/set?val=1 atau 0
      String url = serverUrl + String(signalState);
      http.begin(url);

      int httpCode = http.GET();

      // Ambil waktu selesai (Round Trip Time)
      unsigned long endTime = micros();

      if (httpCode > 0) {
        // Hitung selisih waktu (Software Latency - RTT)
        unsigned long latency = endTime - startTime;
        Serial.printf("Status: %d | SW Latency (RTT): %lu us | Code: %d\n", signalState, latency, httpCode);
      } else {
        Serial.println("Error mengirim data");
      }
      http.end();
    }
  }
}
