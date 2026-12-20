/*
Nama : William Anthony
NIM : 12345678
Tanggal Praktikum : Rabu, 29 Oktober 2025
*/

// Versi untuk ESP32 Arduino Core v3.3.2 (IDF v5.x)

#include <Arduino.h>

// Definisikan pin GPIO untuk output sinyal
const int LED_PIN = 2; // Contoh: Gunakan GPIO2 (LED onboard)

// Deklarasi objek timer
// ISR (Interrupt Service Routine)
void IRAM_ATTR onTimer() {
  ledState = !ledState;           // Toggle status LED
  digitalWrite(LED_PIN, ledState);
}
hw_timer_t *timer = NULL;

// Variabel untuk status LED
volatile bool ledState = false;

// ISR (Interrupt Service Routine)
void IRAM_ATTR onTimer() {
  ledState = !ledState;
  digitalWrite(LED_PIN, ledState);
}

void setup() {
  Serial.begin(115200);
  delay(100);

  Serial.println("======================================");
  Serial.println("Percobaan 5.1: Timer dan Interupsi Timer (ESP32 Core 3.3.2)");
  Serial.println("======================================");
  Serial.printf("Output sinyal akan dihasilkan di GPIO%d\n", LED_PIN);
  Serial.println("Silakan ukur frekuensi dengan osiloskop.");
  Serial.flush();

  pinMode(LED_PIN, OUTPUT);

  // Inisialisasi timer dengan frekuensi alarm (Hz)
  const uint32_t timerFrequency = 200; // ISR dipanggil 200 kali per detik
  timer = timerBegin(timerFrequency);

  if (timer == NULL) {
    Serial.println("Gagal menginisialisasi timer!");
    while (true);
  }

  Serial.printf("Timer berhasil diinisialisasi pada frekuensi alarm: %lu Hz\n", timerFrequency);

  // Pasang ISR
  timerAttachInterrupt(timer, &onTimer);
  Serial.println("ISR berhasil di-attach.");

  // Aktifkan timer (autoreload = true)
  timerAlarm(timer, 1, true, 0);

  Serial.println("Timer dan Interupsi diaktifkan.");
  Serial.printf("Frekuensi keluaran LED teoritis: %.2f Hz\n", timerFrequency / 2.0);
  Serial.flush();

  Serial.println("\n--- Analisis (Percobaan 5.1) ---");
  Serial.println("1. Ukur frekuensi sinyal di GPIO2 dengan osiloskop dan bandingkan dengan teoritis.");
  Serial.println("2. Coba ubah timerFrequency di kode untuk mengamati perubahan frekuensi output.");
  Serial.println("3. Ubah CPU Frequency di Tools > CPU Frequency, upload ulang, lalu ukur kembali.");
}

void loop() {
  delay(5000); // Loop kosong, ISR bekerja di background
}
