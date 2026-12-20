
int dacPin = 25;
// Kalau mau baca DAC saja (Sudah ada di Kode awal sebenarnya)
void setup() {
  Serial.begin(115200);
}

void loop() {
  for (int value = 0; value <= 255; value += 26) {
    dacWrite(dacPin, value);
    Serial.print("Nilai DAC: ");
    Serial.print(value);
    Serial.print("\n");
    delay(2000);
  } while (true);
}
