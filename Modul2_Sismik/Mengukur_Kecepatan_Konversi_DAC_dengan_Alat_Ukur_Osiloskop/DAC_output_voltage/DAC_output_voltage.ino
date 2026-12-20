// Kecepatan Konversi DAC ESP32 (versi dac_output_voltage)
// Sinyal Rectangular DAC, tanpa delay (pakai dac_output_voltage)
#include "driver/dac.h"
// 12345678


void setup() {
  dac_output_enable(DAC_CHANNEL_1); // DAC
  Serial.begin(115200);
}
void loop() {
  int value = 0;
  dac_output_voltage(DAC_CHANNEL_1, value); // 0v
  value = 255;
  dac_output_voltage(DAC_CHANNEL_1, 255); // 3.3V
}
