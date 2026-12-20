/*
  Percobaan 4.2 - Komunikasi I2C dengan OLED Display
  Nama : William Anthony
  NIM  : 12345678
  Tujuan : Menghubungkan ESP32 dengan display OLED via I2C dan
           menampilkan nama & NIM pada layar
*/

#include <Wire.h>                  // Library untuk komunikasi I2C
#include <Adafruit_GFX.h>          // Library grafis dasar
#include <Adafruit_SSD1306.h>      // Library khusus OLED SSD1306

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1               // Tidak menggunakan reset hardware

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);               // SDA = GPIO 21, SCL = GPIO 22
  Serial.println("Inisialisasi OLED...");

  // Coba inisialisasi OLED dengan alamat default (0x3C)
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED tidak ditemukan!");
    for (;;);  // Berhenti di sini jika gagal
  }

  // Bersihkan layar dan tampilkan teks
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(10, 10);
  display.println("William Anthony");
  display.setCursor(10, 25);
  display.println("NIM: 12345678");
  display.display();               // Tampilkan hasil ke layaru

  Serial.println("Teks berhasil ditampilkan ke OLED.");
}

void loop() {
  // Tidak ada loop berulang
}
