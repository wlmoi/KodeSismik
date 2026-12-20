 // Kecepatan Konversi DAC ESP32 (Software Dihitung, adc_output_voltage)
#include "driver/dac.h"
const int N_SAMPEL = 10000;  // jumlah iterasi sistem

// 12345678
void setup() {
  Serial.begin(115200);
  dac_output_enable(DAC_CHANNEL_1);

  unsigned long start_time = millis();  // Waktu awal disetel dulu

  for (int i = 0; i < N_SAMPEL; i++) {
    dac_output_voltage(DAC_CHANNEL_1, 0); // 0
    dac_output_voltage(DAC_CHANNEL_1, 255); // 3.3 V
  }

  unsigned long end_time = millis(); // waktu akhir
  float time_diff = end_time - start_time;
  float avg_time = time_diff / (2.0*N_SAMPEL);
  float frekuensi = 1000 / avg_time;
  // Display hasil
  Serial.print("Start time (ms): ");
  Serial.println(start_time);
  Serial.print("End time (ms): ");
  Serial.println(end_time);
  Serial.print("Selisih waktu (ms): ");
  Serial.println(time_diff);
  Serial.print("Waktu rata-rata per konversi (ms): ");
  Serial.println(avg_time, 8);
  Serial.print("Kecepatan konversi (Hz): ");
  Serial.println(frekuensi);
}
void loop() {
    Serial.begin(115200);
  dac_output_enable(DAC_CHANNEL_1);

  unsigned long start_time = millis();  // Waktu awal disetel dulu

  for (int i = 0; i < N_SAMPEL; i++) {
    dac_output_voltage(DAC_CHANNEL_1, 0); // 0
    dac_output_voltage(DAC_CHANNEL_1, 255); // 3.3 V
  }

  unsigned long end_time = millis(); // waktu akhir
  float time_diff = end_time - start_time;
  float avg_time = time_diff / (2.0*N_SAMPEL);
  float frekuensi = 1000 / avg_time;
  // Display hasil
  Serial.print("Start time (ms): ");
  Serial.println(start_time);
  Serial.print("End time (ms): ");
  Serial.println(end_time);
  Serial.print("Selisih waktu (ms): ");
  Serial.println(time_diff);
  Serial.print("Waktu rata-rata per konversi (ms): ");
  Serial.println(avg_time, 8);
  Serial.print("Kecepatan konversi (Hz): ");
  Serial.println(frekuensi);
  delay(4000);
}
