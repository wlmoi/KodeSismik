// DAC WRITE Kecepatan Konversi DAC ESP32 (versi dacWrite)
// 12345678
const int dacPin = 25;
 // Sinyal Rectangular DAC, tanpa delay (pakai dacWrite)
void setup() {
  pinMode(dacPin, OUTPUT); // output
  Serial.begin(115200); // baudrate
}

void loop() {
  // Dari praktikum, digunakan 3.3V yaitu dengan 11dB untuk max pembacaan
  int value = 0;
  dacWrite(dacPin, value);
  // Serial.println(value); // Hanya untuk lihat di serial monitor (0)
  value = 255;
  dacWrite(dacPin, value); // max 3.3V
  // Serial.println(value); // Hanya untuk lihat di serial monitor (255)
}
