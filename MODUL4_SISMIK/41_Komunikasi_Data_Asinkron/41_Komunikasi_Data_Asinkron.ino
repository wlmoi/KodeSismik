/*
  Percobaan 4.1 - Komunikasi Data Asinkron (UART)
  Nama : William Anthony
  NIM  : 12345678
  Tujuan : Mengirimkan data asinkron dari ESP32 ke PC/ESP32 lain
            serta mengamati sinyal UART dengan berbagai baudrate
  QUICK COMMAND
  Gunakan mySerial.begin(115200, SERIAL_8E1, RXD1, TXD1); Even parity
  Gunakan mySerial.begin(115200, SERIAL_8O1, RXD1, TXD1); Odd parity
  Gunakan SERIAL_7N1 jika ingin 7 data bit.
*/

#include <HardwareSerial.h>  // Library bawaan Arduino untuk UART tambahan

HardwareSerial mySerial(1);  // Gunakan UART1 (Serial1)

// Tentukan pin TX dan RX untuk UART1
#define TXD1 17
#define RXD1 16

// Data yang dikirim: 3 digit terakhir NIM
String dataKirim = "048";

void setup() {
  Serial.begin(115200);                      // Serial utama untuk debugging
  mySerial.begin(1200, SERIAL_8N1, RXD1, TXD1);  // UART1: baudrate 1200, 8 data bit, no parity, 1 stop bit

  Serial.println("=== UART Asynchronous Test ===");
  Serial.println("Mengirim data: " + dataKirim);
}

void loop() {
  mySerial.println(dataKirim);     // Kirim data ke TX1
  Serial.println("Data terkirim: " + dataKirim); // Tampilkan di Serial Monitor
  delay(1000);                     // Delay antar pengiriman
}
