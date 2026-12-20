// 5.6 Mengukur Kecepatan Konversi DAC dengan Software
// Tujuan: Hitung waktu rata-rata konversi DAC menggunakan millis() — bandingkan library

const int dacPin = 25;
// 12345678
#define USE_DAC_WRITE 1  // Ubah jadi 0 untuk uji dac_output_voltage()

void setup() {
  Serial.begin(115200);
  delay(1000);

  #if USE_DAC_WRITE
    Serial.println("=== MENGUKUR KECEPATAN DAC DENGAN SOFTWARE (dacWrite) ===");
  #else
    Serial.println("=== MENGUKUR KECEPATAN DAC DENGAN SOFTWARE (dac_output_voltage) ===");
  #endif

  Serial.println("Jumlah iterasi: 10.000x");
}

void loop() {
  Serial.println("\nTekan tombol di Serial Monitor untuk memulai...");
  while (!Serial.available()) {
    delay(100);
  }
  Serial.read();

  int numTests = 10000;
  unsigned long startTime = millis();

  for (int i = 0; i < numTests; i++) {
    #if USE_DAC_WRITE
      dacWrite(dacPin, 0);
      dacWrite(dacPin, 255);
    #else
      dac_output_voltage(dacPin, 0);
      dac_output_voltage(dacPin, 255);
    #endif
  }

  unsigned long endTime = millis();
  float totalTime = endTime - startTime;
  float avgTimePerConversion = totalTime / (2 * numTests); // karena 2 konversi per loop (0→255→0)

  Serial.print("Waktu rata-rata per konversi DAC: ");
  Serial.print(avgTimePerConversion * 1000); // µs
  Serial.println(" µs");

  Serial.print("Frekuensi konversi maksimum: ");
  Serial.print(1000 / avgTimePerConversion); // Hz
  Serial.println(" Hz");

  Serial.println("Bandinkan dengan hasil 5.5 (osiloskop).");
  Serial.println("Note: dac_output_voltage() biasanya lebih cepat daripada dacWrite().");
  delay(3000);
}
