/*
Nama : William Anthony
NIM : 12345678
Tanggal Praktikum : Rabu, 29 Oktober 2025
*/

// Definisikan pin GPIO untuk output sinyal
const int LED_PIN = 2; // Contoh: Gunakan GPIO2 (biasanya LED onboard)

// Variabel untuk melacak waktu dan status LED
unsigned long previousMillis = 0;
const long interval = 5000; // Interval untuk toggle LED, dalam ms (5000 ms = 5 detik)
                            // Untuk 100 Hz, periode 10 ms, interval 5 ms
volatile bool ledState = false;

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  Serial.println("Timer and Interrupt Demo (simulated in loop) Started");
  Serial.printf("LED_PIN: %d\n", LED_PIN);
}

void loop() {
  unsigned long currentMillis = millis();

  // Membangkitkan sinyal dengan simulasi timer di loop
  // Untuk 100 Hz, interval harus 5 ms (5000 us).
  // Di sini kita pakai 5 detik biar bisa diamati perubahannya.
  // Jika ingin 100 Hz, ubah interval menjadi 5 (ms)
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;
    ledState = !ledState;
    digitalWrite(LED_PIN, ledState);
    Serial.printf("LED_PIN state: %s at %lu ms\n", ledState ? "HIGH" : "LOW", currentMillis);
  }

  // --- Analisis ---
  // Analisis ini hanya akan dijalankan sekali setiap 5 detik
  Serial.println("--- Analisis (Percobaan 5.1) ---");
  Serial.println("1. Ketepatan Frekuensi Timer secara teoritis terhadap hasil pengukuran:");
  Serial.println("   (Ukur frekuensi sinyal di GPIO2 dengan osiloskop dan bandingkan)");
  Serial.println("2. Pengaruh perubahan clock ESP32 terhadap frekuensi timer:");
  Serial.println("   (Ubah Tools > CPU Frequency di Arduino IDE, upload ulang, dan ukur kembali)");

  delay(5000); // Penundaan di akhir loop agar output serial tidak terlalu cepat
}
