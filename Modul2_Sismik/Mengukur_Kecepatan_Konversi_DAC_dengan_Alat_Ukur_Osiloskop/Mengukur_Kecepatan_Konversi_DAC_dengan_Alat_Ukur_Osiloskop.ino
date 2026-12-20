// 5.5 Mengukur Kecepatan Konversi DAC dengan Alat Ukur (Osiloskop)
// Tujuan: Mengukur kecepatan DAC dengan output sinyal persegi, gunakan osiloskop untuk melihat frekuensi
// Bandingkan antara dacWrite() dan dac_output_voltage()
// William Anthony 12345678
const int dacPin = 25; // GPIO 25 = DAC_CHANNEL_1

// Pilih library: 1 = dacWrite(), 2 = dac_output_voltage()
#define USE_DAC_WRITE 1  // Ubah jadi 0 jika ingin uji dac_output_voltage()

void setup() {
  Serial.begin(115200);
  delay(1000);

  #if USE_DAC_WRITE
    Serial.println("=== MENGUKUR KECEPATAN DAC DENGAN dacWrite() dan OSILLOSKOP ===");
  #else
    Serial.println("=== MENGUKUR KECEPATAN DAC DENGAN dac_output_voltage() dan OSILLOSKOP ===");
  #endif

  Serial.println("Hubungkan osiloskop ke GPIO 25.");
  Serial.println("Sinyal output akan berupa gelombang persegi (0V → 3.3V).");
  Serial.println("Frekuensi ditentukan oleh kecepatan loop().");
}

void loop() {
  Serial.println("\nTekan tombol di Serial Monitor untuk memulai... (10 detik)");
  while (!Serial.available()) {
    delay(100);
  }
  Serial.read();

  Serial.println("Menghasilkan sinyal persegi... ");
  unsigned long start = millis();

  while (millis() - start < 10000) { // 10 detik
    #if USE_DAC_WRITE
      dacWrite(dacPin, 0);     // kulit 0-255
      delayMicroseconds(10);   // kecil, agar konversi cepat
      dacWrite(dacPin, 255);
      delayMicroseconds(10);
    #else
      dac_output_voltage(dacPin, 0);
      delayMicroseconds(10);
      dac_output_voltage(dacPin, 255);
      delayMicroseconds(10);
    #endif
  }

  Serial.println("Pengukuran selesai. Amati frekuensi pulsa di osiloskop.");
  Serial.println("Periode sinyal = waktu satu siklus (high + low) → kecepatan konversi = 1 / periode.");
  delay(5000);
}
