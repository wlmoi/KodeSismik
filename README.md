# KodeSismik

Kumpulan contoh praktik mikrokontroler dengan ESP32. Setiap sketch merupakan percobaan terpisah.

| Bagian | Percobaan |
| --- | --- |
| Modul 2 | Fungsi transfer ADC/DAC, waktu konversi, dan aliasing |
| Praktikum 3 | Timer, interupsi, PWM, penghitung pulsa, dan pengukuran frekuensi |
| Modul 4 | Komunikasi serial dan penggunaan layar melalui SPI |
| Modul 5 | Pemindaian Wi-Fi, access point, HTTP, serta pengukuran latensi |

## Menjalankan percobaan

1. Buka file .ino pada folder percobaan yang sesuai. Pilih board ESP32 serta port serial di Arduino IDE. Periksa pin, library, dan dukungan ADC/DAC sesuai board.
2. Pada contoh Wi-Fi, masukkan SSID dan kata sandi uji pada salinan lokal. Kedua perangkat perlu memakai konfigurasi yang cocok. Jangan commit kredensial asli.
3. Ganti IP contoh 192.0.2.10 dengan alamat server di jaringan uji. Untuk mode access point, cek alamat dari Serial Monitor. Untuk contoh HTTP yang memakai Flask, jalankan server.py pada komputer uji dan cocokkan port pada sketch. Gunakan jaringan lokal; jangan buka port contoh ke internet.

Repositori berisi contoh sumber, bukan berkas build, panduan kuliah, atau data pribadi. Pengujian perangkat fisik perlu diulang pada board dan konfigurasi jaringan yang digunakan.