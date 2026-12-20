/*
Nama : William Anthony
NIM : 12345678
Tanggal Praktikum : Rabu, 29 Oktober 2025
*/

#include <driver/pcnt.h>

// Definisikan pin GPIO untuk input pulsa
const int PCNT_INPUT_PIN = 4; // Contoh: GPIO4 sebagai input

// Unit PCNT yang akan digunakan (0–7)
const pcnt_unit_t PCNT_UNIT = PCNT_UNIT_0;

void setup() {
  Serial.begin(115200);

  // --- Konfigurasi Pulse Counter ---
  pcnt_config_t pcnt_config = {
      .pulse_gpio_num = PCNT_INPUT_PIN,
      .ctrl_gpio_num = PCNT_PIN_NOT_USED,
      .lctrl_mode = PCNT_MODE_KEEP,
      .hctrl_mode = PCNT_MODE_KEEP,
      .pos_mode = PCNT_COUNT_INC,  // Hitung naik pada tepi positif
      .neg_mode = PCNT_COUNT_DIS,  // Abaikan tepi negatif
      .counter_h_lim = 0,
      .counter_l_lim = 0,
      .unit = PCNT_UNIT,
      .channel = PCNT_CHANNEL_0,
  };

  // Inisialisasi konfigurasi unit PCNT
  pcnt_unit_config(&pcnt_config);

  // Opsional: aktifkan filter agar pulsa singkat (<100 tick) diabaikan
  pcnt_set_filter_value(PCNT_UNIT, 100);
  pcnt_filter_enable(PCNT_UNIT);

  // Reset dan mulai counter
  pcnt_counter_clear(PCNT_UNIT);
  pcnt_counter_resume(PCNT_UNIT);

  Serial.println("Penghitung Pulsa (PCNT) Dimulai.");
  Serial.printf("Sambungkan generator sinyal ke GPIO%d\n", PCNT_INPUT_PIN);
  Serial.println("Output jumlah pulsa akan ditampilkan setiap 1 detik.");
}

void loop() {
  int16_t count = 0;

  // Fungsi baru untuk membaca nilai counter (pengganti pcnt_get_counter)
  pcnt_get_counter_value(PCNT_UNIT, &count);

  Serial.printf("Pulsa terhitung: %d\n", count);

  // Jika ingin menghitung per interval waktu (misalnya per detik):
  // reset counter agar menghitung ulang dari 0
  // pcnt_counter_clear(PCNT_UNIT);

  // --- Analisis ---
  Serial.println("--- Analisis (Percobaan 5.4) ---");
  Serial.println("1. Ketepatan fungsional sistem:");
  Serial.println("   (Bandingkan hitungan ESP32 dengan generator sinyal pada berbagai frekuensi)");

  delay(6000); // Tampilkan hasil setiap 0.1 detik
}
