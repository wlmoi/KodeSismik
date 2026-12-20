/*
Nama : William Anthony
NIM : 12345678
Tanggal Praktikum : Rabu, 29 Oktober 2025
*/

#include <driver/timer.h>

// Definisikan pin GPIO untuk input interupsi eksternal
const int PULSE_INPUT_PIN = 4; // Contoh: GPIO4

// Variabel untuk menghitung pulsa dan status timer
volatile unsigned long pulseCount = 0;
volatile bool timerFlag = false;

// ISR untuk interupsi eksternal (setiap pulsa)
void IRAM_ATTR pulseISR() {
  pulseCount++;
}

// ISR untuk interupsi timer (setiap interval pengukuran)
void IRAM_ATTR timerISR(void *arg) {
  timerFlag = true;
}

void setup() {
  Serial.begin(115200);

  // --- Konfigurasi pin input ---
  pinMode(PULSE_INPUT_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(PULSE_INPUT_PIN), pulseISR, RISING); // Deteksi tepi naik

  // --- Konfigurasi Timer (gunakan API baru ESP32 v3.x) ---
  timer_config_t config = {
      .alarm_en = TIMER_ALARM_EN,        // aktifkan alarm
      .counter_en = TIMER_PAUSE,         // mulai dalam keadaan pause
      .intr_type = TIMER_INTR_LEVEL,     // jenis interupsi level
      .counter_dir = TIMER_COUNT_UP,     // hitung naik
      .auto_reload = TIMER_AUTORELOAD_EN,// aktifkan auto reload
      .divider = 80                      // prescaler 80 MHz / 80 = 1 MHz (1 µs per tick)
  };

  timer_init(TIMER_GROUP_0, TIMER_0, &config);
  timer_set_counter_value(TIMER_GROUP_0, TIMER_0, 0);
  timer_set_alarm_value(TIMER_GROUP_0, TIMER_0, 1000000); // 1 detik (1.000.000 µs)
  timer_enable_intr(TIMER_GROUP_0, TIMER_0);
  timer_isr_register(TIMER_GROUP_0, TIMER_0, timerISR, NULL, 0, NULL);
  timer_start(TIMER_GROUP_0, TIMER_0);

  Serial.println("Pengukur Frekuensi (Interupsi Eksternal + Timer) Dimulai.");
  Serial.printf("Sambungkan generator sinyal ke GPIO%d\n", PULSE_INPUT_PIN);
}

void loop() {
  if (timerFlag) {
    unsigned long currentPulseCount;

    // Lindungi variabel volatile saat diakses dari loop
    portDISABLE_INTERRUPTS();
    currentPulseCount = pulseCount;
    pulseCount = 0;
    portENABLE_INTERRUPTS();

    float frequency = (float)currentPulseCount; // karena 1 detik interval
    Serial.printf("Frekuensi: %.2f Hz\n", frequency);

    timerFlag = false;
  }

  // --- Analisis ---
  Serial.println("--- Analisis (Percobaan 5.5) ---");
  Serial.println("1. Frekuensi maksimum yang dapat diukur.");
  Serial.println("2. Ketepatan pengukuran dibandingkan dengan instrumen alat ukur.");
  Serial.println("   (Uji dengan berbagai frekuensi dari generator sinyal dan bandingkan hasilnya).");

  delay(100000);
}
