// 5.4 Mengukur Kecepatan Konversi ADC dengan Software
// Tujuan: Hitung waktu rata-rata konversi ADC menggunakan Timer millis() — tanpa osiloskop
#define ADC1 34
#define N_SAMPEL 10000

// 12345678
// GUNAKAN PEMBAGI TEGANGAN PADA RESISTOR

void setup() {
  // BAUDRATE
  Serial.begin(115200);
  analogReadResolution(12); // UNTUK DEKLARASI RESOLUSI BIT
  // analogReadResolution(12); uncomment ini kalau mau ganti ke 12****
  // Catat start time
  float start_time = millis();
  for (int i = 0; i<N_SAMPEL; i++) {
    int value = analogRead(ADC1);
  }
  // catat end time
  float end_time = millis();
  float time_diff = end_time - start_time;
  float avg_time = time_diff / N_SAMPEL;

  // Display di serial monitor
  Serial.print("Resolusi: 12 bit, Selish waktu: ");
  Serial.print(time_diff);
  Serial.print(" ms, Rata-rata per konversi: ");
  Serial.print(avg_time, 4);
  Serial.println(" ms");
}

void loop() {

  analogReadResolution(12); // UNTUK DEKLARASI RESOLUSI BIT
  // analogReadResolution(12); uncomment ini kalau mau ganti ke 12****
  // Catat start time
  float start_time = micros();
  for (int i = 0; i<N_SAMPEL; i++) {
    int value = analogRead(ADC1);
  }
  // catat end time
  float end_time = micros();
  float time_diff = end_time - start_time;
  float avg_time = time_diff / N_SAMPEL;

  // Display di serial monitor
  Serial.print("Resolusi: 9 bit, Selish waktu: ");
  Serial.print(time_diff);
  Serial.print(" ms, Rata-rata per konversi: ");
  Serial.print(avg_time, 4);
  Serial.println(" ms");
}
