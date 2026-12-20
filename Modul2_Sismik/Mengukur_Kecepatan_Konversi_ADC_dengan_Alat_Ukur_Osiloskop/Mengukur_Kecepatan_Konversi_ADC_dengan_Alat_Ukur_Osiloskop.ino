// 5.3 Mengukur Kecepatan Konversi ADC dengan Alat Ukur (Osiloskop)
// Tujuan: Mengukur waktu konversi ADC secara real-time menggunakan sinyal digital output
// Cara: Pulsa digital setiap kali ADC selesai membaca → ukur frekuensi pulsa di osiloskop

// 12345678
// Pin settingnya
const int adcPin = 34; // Input adc
const int digitalPin = 5; // Output digital setiap selesai baca

// set up func
void setup() {
  pinMode(digitalPin, OUTPUT);
  Serial.begin(115200); // baudrate
  analogReadResolution(9); // ganti ke 9 atau 12 (BIT NYA NANTI)
  // // analogReadResolution(9);
  // Serial.println("Pembacaan : "); // header
}

void loop() {
  digitalWrite(digitalPin, HIGH);
  int value = analogRead(adcPin);
  digitalWrite(digitalPin, LOW);
  // Serial.print("ADC Value: ");
  // Serial.println(value);
} // Dari Pulsenya
