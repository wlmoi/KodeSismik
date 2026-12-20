// 5.1 Mengukur Fungsi Transfer ADC pada ESP32
// Tujuan: Mengukur hubungan antara tegangan analog masukan dan nilai digital keluaran ADC
// Konfigurasi: Gunakan potensio meter terhubung ke GPIO 34 (ADC1_CH6), ukur tegangan masukan dengan multimeter / osiloskop

// 12345678

// Pin ADC setup untuk perobaan
const int ADC1_PIN = 34;
// 8 channels: GPIO32 - GPIO39
const int ADC2_PIN = 4;
// 0 hgg 511 utk 9 bit
// 0 hgg 4095 utk 12bit
const float max_raw_9_bit = 511;
const float VREF_9_bit = 1.1;
const float max_raw_12_bit = 4095;
const float VREF_12_bit = 3.3;

void setup() {
  Serial.begin(115200);
  Serial.println("\n Hasil ADC (Baca level tegangan): ");
}

void loop() {
  int adc1_raw, adc2_raw; // isinya level tegangan
  float adc1_voltage, adc2_voltage;

  // SET CONFIG

  // CHANNEL ADC1
  // Data ke-1
  // 9 bit (max 1.1V), 0 dB
  analogReadResolution(9);
  analogSetAttenuation(ADC_0db);
  adc1_raw = analogRead(ADC1_PIN);
  adc1_voltage = (adc1_raw / max_raw_9_bit) * VREF_9_bit;
  Serial.printf("Data 1 Raw: %4d\n", adc1_raw);
  Serial.printf("Data 1 Voltage: %.3f V\n", adc1_voltage);

  // Data ke-2
  // 12 bit (max 1.1V), 0 dB
  analogReadResolution(12);
  analogSetAttenuation(ADC_0db);
  adc1_raw = analogRead(ADC1_PIN);
  adc1_voltage = (adc1_raw / max_raw_12_bit) * VREF_12_bit;
  Serial.printf("Data 2 Raw: %4d\n", adc1_raw);
  Serial.printf("Data 2 Voltage: %.3f V\n", adc1_voltage);

  // Data ke-3
  // 12 bit (max 3.3V), 11 dB
  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);
  adc1_raw = analogRead(ADC1_PIN);
  adc1_voltage = (adc1_raw / max_raw_12_bit) * VREF_12_bit;
  Serial.printf("Data 3 Raw: %4d\n", adc1_raw);
  Serial.printf("Data 3 Voltage: %.3f V\n", adc1_voltage);

  // CHANNEL ADC2
  // Data 4
  // 9 bit (max 1.1V), 0 dB
  analogReadResolution(9);
  analogSetAttenuation(ADC_0db);
  adc2_raw = analogRead(ADC2_PIN);
  adc2_voltage = (adc2_raw / max_raw_9_bit) * VREF_9_bit;
  Serial.printf("Data 4 Raw: %4d\n", adc2_raw);
  Serial.printf("Data 4 Voltage: %.3f V\n", adc2_voltage);

  // Data 5
  // 12 bit (max 1.1V), 0 dB
  analogReadResolution(12);
  analogSetAttenuation(ADC_0db);
  adc2_raw = analogRead(ADC2_PIN);
  adc2_voltage = (adc2_raw / max_raw_12_bit) * VREF_12_bit;
  Serial.printf("Data 5 Raw: %4d\n", adc2_raw);
  Serial.printf("Data 5 Voltage: %.3f V\n", adc2_voltage);

  // Data 6
  // 12 bit (max 3.3V), 11 dB
  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);
  adc1_raw = analogRead(ADC2_PIN);
  adc1_voltage = (adc1_raw / max_raw_12_bit) * VREF_12_bit; // Set Voltagenya
  Serial.printf("Data 6 Raw: %4d\n", adc1_raw);
  Serial.printf("Data 6 Voltage: %.3f V\n", adc1_voltage);
  Serial.printf(" ---------------------------------------------\n");
  Serial.println("\nPengukuran selesai. Ulangi jika perlu.");
  delay(400); // Agar aman
}
