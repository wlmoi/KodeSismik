// 5.1 Mengukur Fungsi Transfer ADC pada ESP32
// Tujuan: Mengukur hubungan antara tegangan analog masukan dan nilai digital keluaran ADC
// Konfigurasi: Gunakan potensio meter terhubung ke GPIO 34 (ADC1_CH6), ukur tegangan masukan dengan multimeter

const int adcPin = 34;        // GPIO 34 - ADC1_CHANNEL_6 (input analog)
const int numReadings = 15;   // Jumlah pengukuran, sesuaikan dengan rentang tegangan yang diuji

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("=== MENGUKUR FUNGSI TRANSFER ADC ===");
  Serial.println("Tegangan referensi: 1.1V | Resolusi: 12 bit | Attenuation: 11 dB");

  // Konfigurasi ADC: Resolusi 12 bit, Attenuation 11 dB (rentang 0-3.6V)
  analogReadResolution(12);                   // 12 bit = 0-4095
  analogSetAttenuation(ADC_ATTEN_DB_11);      // Rentang input: 0 - 3.6V
}

void loop() {
  Serial.println("\nMasukkan tegangan input dengan potensio meter, lalu tekan tombol di Serial Monitor.");
  Serial.println("Tunggu 2 detik setelah menyetel potensiometer sebelum membaca.");

  // Tunggu input dari pengguna
  while (!Serial.available()) {
    delay(100);
  }
  Serial.read(); // Baca tekanan tombol (misalnya tekan Enter)

  Serial.println("Membaca 15 nilai ADC sambil mengukur tegangan dengan multimeter... \n");

  // Hasil akan ditampilkan di Serial Monitor
  for (int i = 0; i < numReadings; i++) {
    // Baca nilai ADC
    int adcValue = analogRead(adcPin);
    float voltage = (adcValue * 3.6) / 4095.0; // Konversi ke volt (dengan attenuation 11dB, rentang 0-3.6V)

    // Tampilkan nilai ADC dan tegangan aktual (role pengguna: catat nilai multimeter secara manual)
    Serial.print("Pengukuran "); Serial.print(i+1); Serial.print(": ADC = ");
    Serial.print(adcValue); Serial.print(" | Tegangan (multimeter) = ");
    Serial.print(voltage, 3); Serial.println(" V");

    delay(500); // Jeda agar pengguna punya waktu mencatat nilai multimeter
  }

  Serial.println("\nPengukuran selesai. Ulangi jika perlu.");
  delay(3000);
}
