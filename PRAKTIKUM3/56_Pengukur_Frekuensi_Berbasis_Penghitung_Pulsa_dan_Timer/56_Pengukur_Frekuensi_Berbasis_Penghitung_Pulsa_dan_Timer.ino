/*
Nama : William Anthony
NIM : 12345678
Tanggal Praktikum : Rabu, 29 Oktober 2025
*/

#include <driver/pcnt.h>
#include <driver/timer.h>

// Definisikan pin GPIO untuk input pulsa PCNT
const int PCNT_INPUT_FREQ_PIN = 4; // Contoh: GPIO4

// Unit PCNT yang akan digunakan (0-7)
const pcnt_unit_t PCNT_UNIT_FREQ = PCNT_UNIT_0;

// Variabel global
volatile bool freqTimerFlag = false;

// ISR untuk timer
void IRAM_ATTR measurementTimerISR(void *arg) {
  freqTimerFlag = true;
}

void setup() {
  Serial.begin(115200);

  // --- Konfigurasi Pulse Counter ---
  pcnt_config_t pcnt_config = {
      .pulse_gpio_num = PCNT_INPUT_FREQ_PIN,
      .ctrl_gpio_num = PCNT_PIN_NOT_USED,
      .lctrl_mode = PCNT_MODE_KEEP,
      .hctrl_mode = PCNT_MODE_KEEP,
      .pos_mode = PCNT_COUNT_INC,
      .neg_mode = PCNT_COUNT_DIS,
      .counter_h_lim = 0,
      .counter_l_lim = 0,
      .unit = PCNT_UNIT_FREQ,
      .channel = PCNT_CHANNEL_0,
  };

  pcnt_unit_config(&pcnt_config);
  pcnt_counter_clear(PCNT_UNIT_FREQ);
  pcnt_counter_resume(PCNT_UNIT_FREQ);

  // --- Konfigurasi Timer ---
  timer_config_t config = {
      .alarm_en = TIMER_ALARM_EN,       // aktifkan alarm
      .counter_en = TIMER_PAUSE,        // timer tidak langsung berjalan
      .intr_type = TIMER_INTR_LEVEL,    // interupsi level
      .counter_dir = TIMER_COUNT_UP,    // hitung naik
      .auto_reload = TIMER_AUTORELOAD_EN, // auto reload aktif (bukan bool!)
      .divider = 80                     // prescaler (80 MHz / 80 = 1 MHz)
  };

  timer_init(TIMER_GROUP_0, TIMER_1, &config);
  timer_set_counter_value(TIMER_GROUP_0, TIMER_1, 0);
  timer_set_alarm_value(TIMER_GROUP_0, TIMER_1, 1000000); // 1 detik = 1.000.000 µs
  timer_enable_intr(TIMER_GROUP_0, TIMER_1);
  timer_isr_register(TIMER_GROUP_0, TIMER_1, measurementTimerISR, NULL, 0, NULL);
  timer_start(TIMER_GROUP_0, TIMER_1);

  Serial.println("Pengukur Frekuensi (PCNT + Timer) Dimulai.");
  Serial.printf("Sambungkan generator sinyal ke GPIO%d\n", PCNT_INPUT_FREQ_PIN);
}

void loop() {
  if (freqTimerFlag) {
    int16_t count = 0;
    pcnt_get_counter_value(PCNT_UNIT_FREQ, &count);
    pcnt_counter_clear(PCNT_UNIT_FREQ);

    float frequency = (float)count;
    Serial.printf("Frekuensi: %.2f Hz\n", frequency);

    freqTimerFlag = false;
  }

  // --- Analisis ---
  Serial.println("--- Analisis (Percobaan 5.6) ---");
  Serial.println("1. Frekuensi maksimum yang dapat diukur.");
  Serial.println("2. Ketepatan pengukuran dibandingkan dengan instrumen alat ukur.");
  Serial.println("3. Perbandingan dengan metode sebelumnya (interupsi eksternal + timer).");
  delay(5000);
}
