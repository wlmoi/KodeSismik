/*
Nama : William Anthony
NIM : 12345678
Tanggal Praktikum : Rabu, 29 Oktober 2025
*/

#include <Arduino.h>
#include "driver/ledc.h"

// Definisikan pin GPIO untuk output PWM
#define LED_PIN_1  2   // LED untuk 1% duty cycle
#define LED_PIN_2  4   // LED untuk 50% duty cycle
#define LED_PIN_3  16  // LED untuk 99% duty cycle

// Konfigurasi umum PWM
#define PWM_FREQ       10000                 // Frekuensi PWM: 10 kHz
#define PWM_RESOLUTION LEDC_TIMER_8_BIT      // Resolusi PWM: 8 bit
#define PWM_MODE       LEDC_LOW_SPEED_MODE   // Mode low speed
#define PWM_TIMER      LEDC_TIMER_0          // Timer digunakan untuk semua channel

// Channel yang digunakan
#define CH1 LEDC_CHANNEL_0
#define CH2 LEDC_CHANNEL_1
#define CH3 LEDC_CHANNEL_2

void setup() {
  Serial.begin(115200);
  Serial.println("--- Percobaan 5.2: Pulse Width Modulation (PWM) ---");

  // --- Konfigurasi timer PWM ---
  ledc_timer_config_t pwm_timer = {
      .speed_mode       = PWM_MODE,
      .duty_resolution  = PWM_RESOLUTION,
      .timer_num        = PWM_TIMER,
      .freq_hz          = PWM_FREQ,
      .clk_cfg          = LEDC_AUTO_CLK
  };
  ledc_timer_config(&pwm_timer);

  // --- Konfigurasi channel 1 (1% duty cycle) ---
  ledc_channel_config_t ch1 = {
      .gpio_num   = LED_PIN_1,
      .speed_mode = PWM_MODE,
      .channel    = CH1,
      .intr_type  = LEDC_INTR_DISABLE,
      .timer_sel  = PWM_TIMER,
      .duty       = 3,   // 1% duty cycle dari 255 ≈ 2.55
      .hpoint     = 0
  };
  ledc_channel_config(&ch1);

  // --- Konfigurasi channel 2 (50% duty cycle) ---
  ledc_channel_config_t ch2 = {
      .gpio_num   = LED_PIN_2,
      .speed_mode = PWM_MODE,
      .channel    = CH2,
      .intr_type  = LEDC_INTR_DISABLE,
      .timer_sel  = PWM_TIMER,
      .duty       = 128, // 50% duty cycle
      .hpoint     = 0
  };
  ledc_channel_config(&ch2);

  // --- Konfigurasi channel 3 (99% duty cycle) ---
  ledc_channel_config_t ch3 = {
      .gpio_num   = LED_PIN_3,
      .speed_mode = PWM_MODE,
      .channel    = CH3,
      .intr_type  = LEDC_INTR_DISABLE,
      .timer_sel  = PWM_TIMER,
      .duty       = 252, // 99% duty cycle
      .hpoint     = 0
  };
  ledc_channel_config(&ch3);

  Serial.println("PWM berhasil dikonfigurasi!");
  Serial.printf("GPIO%d (CH0): 1%% Duty @ %d Hz\n", LED_PIN_1, PWM_FREQ);
  Serial.printf("GPIO%d (CH1): 50%% Duty @ %d Hz\n", LED_PIN_2, PWM_FREQ);
  Serial.printf("GPIO%d (CH2): 99%% Duty @ %d Hz\n", LED_PIN_3, PWM_FREQ);
}

void loop() {
  // PWM diatur secara hardware, jadi loop bisa kosong
  Serial.println("--- Analisis (Percobaan 5.2) ---");
  Serial.println("Ukur frekuensi dan duty cycle dengan osiloskop:");
  Serial.println("GPIO2 → 1% Duty");
  Serial.println("GPIO4 → 50% Duty");
  Serial.println("GPIO16 → 99% Duty");
  Serial.println("Bandingkan hasil pengukuran dengan nilai yang disetel di kode.");
  delay(5000);
}
