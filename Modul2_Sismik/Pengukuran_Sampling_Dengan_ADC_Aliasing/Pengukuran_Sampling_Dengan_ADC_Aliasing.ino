// 5.7 Pengukuran Sampling Dengan ADC (Aliasing)
// Tujuan: Menunjukkan fenomena aliasing lewat sampling sinyal sinus dengan frekuensi di atas batas Nyquist
// Konfigurasi: Input sinyal dari generator (sinusoid) → ADC → serial → Python/Matlab visualisasi
// Gunakan interupsi timer untuk sampling periodik

#include <esp_timer.h>

const int adcPin = 34;
volatile uint16_t sampleBuffer[1024]; // buffer sampling
volatile int sampleCount = 0;
volatile bool bufferFull = false;

// Frekuensi sampling (Hz) — sesuaikan dengan Tabel 6 (100Hz, 500Hz, dst)
const unsigned long SAMPLING_INTERVAL_US = 2000; // → 500 Hz (1/500 = 0.002 s = 2000 µs)
// Ubah ke 10000 untuk 100 Hz, 2000 untuk 500 Hz, 1000 untuk 1000 Hz

void IRAM_ATTR timerCallback() {
  if (sampleCount < 1024) {
    sampleBuffer[sampleCount++] = analogRead(adcPin);
  } else {
    bufferFull = true;
  }
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  analogSetAttenuation(ADC_ATTEN_DB_11);

  // Konfigurasi timer interupsi
  esp_timer_create_args_t timer_args = {
    .callback = &timerCallback,
    .name = "adc_sampling"
  };
  esp_timer_handle_t adc_timer;
  esp_timer_create(&timer_args, &adc_timer);
  esp_timer_start_periodic(adc_timer, SAMPLING_INTERVAL_US);

  Serial.println("=== PENGUKURAN SAMPLING DAN ALIASING (ADC) ===");
  Serial.println("Hubungkan generator sinyal ke GPIO 34.");
  Serial.println("Frekuensi input: 10 Hz (di bawah Nyquist) / 75 Hz / 300 Hz (di atas Nyquist).");
  Serial.println("Tunggu sampai buffer penuh... (sekitar 2 detik)");

  // Tunggu buffer penuh
  while (!bufferFull) {
    delay(10);
  }

  // Kirim data ke serial
  Serial.println("\n### DATA SAMPLING ###");
  for (int i = 0; i < 1024; i++) {
    Serial.println(sampleBuffer[i]);
  }

  Serial.println("\n### KIRIM KE PC DAN VISUALISASI ###");
  Serial.println("Copy dan tempel data di file .txt, lalu baca dengan Python:");
  Serial.println("import numpy as np\nimport matplotlib.pyplot as plt\n");
  Serial.println("data = np.loadtxt('samples.txt')\nplt.plot(data)\nplt.show()");
  Serial.println("Lakukan FFT untuk lihat frekuensi sebenarnya.");
}

void loop() {
  // Biarkan loop kosong — semua di interupsi
}
