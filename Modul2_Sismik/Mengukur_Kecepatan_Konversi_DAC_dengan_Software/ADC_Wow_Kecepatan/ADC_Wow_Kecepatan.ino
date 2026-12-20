// Mengukur Kecepatan Konversi DAC ESP32 dengan Software

const int PinDAC = 25;  // DAC1
const int N_SAMPEL = 10000;

// 12345678
void setup() {
  Serial.begin(115200);
  pinMode(PinDAC, OUTPUT);

  // Mirip percobaan 5.5, declare start time
  unsigned long start_time = millis();
  // Saat 2 nilai dideclare dengan dacWrite, dilakukan sebanyak 2*N_SAMPEL
  for (int i = 0; i<N_SAMPEL; i++) {
    dacWrite(PinDAC, 0); // 0
    dacWrite(PinDAC, 255); // 3.3V
  }
  // declare end time
  unsigned long end_time = millis();
  float time_diff = end_time - start_time;
  float avg_time = time_diff / (N_SAMPEL*2.0);
  float frek = 1000 / avg_time; // konversi ke frekuensi 1/tavg karena t dalam
  // Display hasil
  Serial.print("Start time (ms): ");
  Serial.println(start_time);
  Serial.print("End time (ms): ");
  Serial.println(end_time);
  Serial.print("Selisih waktu (ms): ");
  Serial.println(time_diff);
  Serial.print("Waktu rata-rata per konversi (ms): ");
  Serial.println(avg_time, 8);
  Serial.print("Kecepatan konversi (Hz): ");
  Serial.println(frek);
}
void loop() {
    Serial.begin(115200);
  pinMode(PinDAC, OUTPUT);

  // Mirip percobaan 5.5, declare start time
  unsigned long start_time = millis();
  // Saat 2 nilai dideclare dengan dacWrite, dilakukan sebanyak 2*N_SAMPEL
  for (int i = 0; i<N_SAMPEL; i++) {
    dacWrite(PinDAC, 0); // 0
    dacWrite(PinDAC, 255); // 3.3V
  }
  // declare end time
  unsigned long end_time = millis();
  float time_diff = end_time - start_time;
  float avg_time = time_diff / (N_SAMPEL*2.0);
  float frek = 1000 / avg_time; // konversi ke frekuensi 1/tavg karena t dalam
  // Display hasil
  Serial.print("Start time (ms): ");
  Serial.println(start_time);
  Serial.print("End time (ms): ");
  Serial.println(end_time);
  Serial.print("Selisih waktu (ms): ");
  Serial.println(time_diff);
  Serial.print("Waktu rata-rata per konversi (ms): ");
  Serial.println(avg_time, 8);
  Serial.print("Kecepatan konversi (Hz): ");
  Serial.println(frek);
  delay(6000);
}
