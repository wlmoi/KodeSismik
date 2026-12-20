/*
  Nama : William Anthony
  NIM  : 12345678
  Percobaan 5.3 - I2C OLED + MPU6050
  Tujuan : Menampilkan data sensor (gyro & accel) ke OLED via I2C
*/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <MPU6050.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

MPU6050 mpu;

void setup() {
  Wire.begin(21, 22);  // SDA=21, SCL=22
  Serial.begin(115200);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED gagal!");
    for (;;);
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(10, 10);
  display.println("Inisialisasi MPU6050...");
  display.display();

  mpu.initialize();
  if (!mpu.testConnection()) {
    Serial.println("Koneksi MPU6050 gagal!");
    while (1);
  }
  Serial.println("MPU6050 Siap");
}

void loop() {
  int16_t ax, ay, az, gx, gy, gz;
  mpu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);

  display.clearDisplay();
  display.setCursor(0, 0);
  display.println("Accel (x,y,z):");
  display.printf("%d %d %d\n", ax, ay, az);

  display.println("Gyro (x,y,z):");
  display.printf("%d %d %d\n", gx, gy, gz);

  display.display();

  delay(500);
}
