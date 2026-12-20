/*
Nama : William Anthony
NIM : 12345678
Tanggal Praktikum : Rabu, 29 Oktober 2025
*/

#include <Arduino.h>
#include "driver/ledc.h"

// Pin PWM output
#define PWM_OUT_PIN 2

// Konfigurasi PWM
#define PWM_FREQ        40000000                     // Frekuensi awal 1 kHz
#define PWM_DUTY_8BIT   128                      // Duty 50% untuk 8-bit
#define PWM_RESOLUTION  LEDC_TIMER_8_BIT         // Resolusi 8-bit (0–255)
#define PWM_MODE        LEDC_LOW_SPEED_MODE      // Mode kecepatan rendah
#define PWM_TIMER       LEDC_TIMER_0             // Timer yang digunakan
#define PWM_CHANNEL     LEDC_CHANNEL_0           // Channel PWM

void setup() {
  Serial.begin(115200);
  Serial.println("--- Percobaan 5.3: Kemampuan PWM (API baru ESP-IDF v5.x) ---");

  // --- Konfigurasi Timer PWM ---
  ledc_timer_config_t ledc_timer = {
      .speed_mode       = PWM_MODE,
      .duty_resolution  = PWM_RESOLUTION,
      .timer_num        = PWM_TIMER,
      .freq_hz          = PWM_FREQ,
      .clk_cfg          = LEDC_AUTO_CLK
  };
  ledc_timer_config(&ledc_timer);

  // --- Konfigurasi Channel PWM ---
  ledc_channel_config_t ledc_channel = {
      .gpio_num   = PWM_OUT_PIN,
      .speed_mode = PWM_MODE,
      .channel    = PWM_CHANNEL,
      .intr_type  = LEDC_INTR_DISABLE,
      .timer_sel  = PWM_TIMER,
      .duty       = PWM_DUTY_8BIT,   // 50% duty cycle
      .hpoint     = 0
  };
  ledc_channel_config(&ledc_channel);

  Serial.printf("PWM aktif di GPIO%d @ %d Hz (resolusi 8-bit, duty 50%%)\n",
                PWM_OUT_PIN, PWM_FREQ);
}

void loop() {
  // --- Uji Duty Cycle Maksimum (100%) ---
  Serial.println("\n--- Duty Cycle Maksimum (100%) ---");
  ledc_set_duty(PWM_MODE, PWM_CHANNEL, 254);
  ledc_update_duty(PWM_MODE, PWM_CHANNEL);
  delay(3000);

  // --- Uji Duty Cycle Minimum (0%) ---
  Serial.println("\n--- Duty Cycle Minimum (0%) ---");
  ledc_set_duty(PWM_MODE, PWM_CHANNEL, 1);
  ledc_update_duty(PWM_MODE, PWM_CHANNEL);
  delay(3000);

  // --- Uji Duty Cycle Tengah (50%) ---
  Serial.println("\n--- Duty Cycle Tengah (50%) ---");
  ledc_set_duty(PWM_MODE, PWM_CHANNEL, 128);
  ledc_update_duty(PWM_MODE, PWM_CHANNEL);
  delay(3000);

  // --- Analisis ---
  Serial.println("\n--- Analisis (Percobaan 5.3) ---");
  Serial.println("1. Frekuensi maksimum yang dapat dicapai (ubah freq_hz).");
  Serial.println("2. Amati bentuk sinyal pada osiloskop.");
  Serial.println("3. Coba dengan pembebanan (LED) dan lihat perubahannya.");
  delay(5000);
}
