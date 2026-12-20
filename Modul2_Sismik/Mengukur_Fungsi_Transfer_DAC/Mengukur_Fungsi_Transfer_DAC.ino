// 5.2 Mengukur Fungsi Transfer DAC pada ESP32
// Tujuan: Mengukur hubungan antara nilai digital masukan dan tegangan analog keluaran DAC
// Konfigurasi: Gunakan DAC output pada GPIO 25 (DAC_CHANNEL_1), ukur tegangan keluaran dengan multimeter

// Pin dipakai
const int DAC_PIN = 25; // DAC (GPIO 25)
const int ADC_PIN = 34; // ADC1

// Setup baudrate, print serial header
void setup() {
  Serial.begin(115200);
  Serial.println("DAC Raw , ADC Raw , Tegangan terukur di ESP");
}

void loop() {
  // DACWRITE hanya menyediakan 8 bit, 0 - 55
  // Ceiling 255/10sample = 26. Begitu >255, stop generate
  for (int dacValue = 0; dacValue <= 255; dacValue += 26) { // Supaya dapat semua titik data yang ada
    dacWrite(DAC_PIN, dacValue);
    delay(2000); // delay 10ms (adjustable)
    int adcRawValue = analogRead(ADC_PIN); // ADC akan membaca
    float measuredVoltage = (adcRawValue / 4095.0) * 3.3; // 12 bit
    // VREF 3.3 untuk headroom agar lebih luas untuk pengukuran tegangan

   // Print hasil (serial monitor)
    Serial.print(dacValue);
    Serial.print(",");
    Serial.print(adcRawValue);
    Serial.print(",");
    Serial.println(measuredVoltage, 4);
  };
}
