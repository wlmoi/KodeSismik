/*
  ================================================================
  Percobaan 4.4 - Komunikasi SPI dengan Display ST7789
  Nama : William Anthony
  NIM  : 12345678
  Tujuan : Menghubungkan ESP32 dengan display ST7789 via SPI dan
           menampilkan nama serta NIM.
  ================================================================
*/

#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <SPI.h>

// Pin koneksi SPI
#define TFT_CS   5   // Chip Select
#define TFT_DC   2   // Data/Command
#define TFT_RST  4   // Reset

// Buat objek display ST7789
Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_RST);

void setup() {
  Serial.begin(115200);
  Serial.println("Inisialisasi ST7789...");

  // Inisialisasi display dengan resolusi 240x240
  tft.init(240, 240, SPI_MODE0);
  tft.setRotation(1);
  tft.fillScreen(ST77XX_BLACK);

  // Tampilkan teks
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(2);
  tft.setCursor(20, 50);
  tft.println("William Anthony");
  tft.setCursor(20, 80);
  tft.println("NIM: 12345678");
  delay(2000);
}

void loop() {
  // Ganti warna layar untuk melihat kecepatan SPI
  tft.fillScreen(ST77XX_RED);
  delay(300);
  tft.fillScreen(ST77XX_GREEN);
  delay(300);
  tft.fillScreen(ST77XX_BLUE);
  delay(300);
}
