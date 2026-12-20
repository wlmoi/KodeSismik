# Simpan file ini sebagai: server.py
from flask import Flask, request
import json

app = Flask(__name__)

# Ini alamat yang dituju ESP32: http://IP_LAPTOP/data
@app.route('/data', methods=['POST'])
def receive_data():
    try:
        # Ambil data JSON dari ESP32
        content = request.json

        # TAMPILKAN DI LAYAR LAPTOP (CMD/TERMINAL)
        print("\n--- DATA DITERIMA DARI ESP32 ---")
        print(f"Isi JSON : {json.dumps(content)}")

        # Cek tombol mana yang ditekan
        if content.get('btn1') == 1: print(">> Tombol 1 Ditekan!")
        if content.get('btn2') == 1: print(">> Tombol 2 Ditekan!")
        if content.get('btn3') == 1: print(">> Tombol 3 Ditekan!")
        if content.get('btn4') == 1: print(">> Tombol 4 Ditekan!")

        # Kirim balasan 200 OK ke ESP32
        return "Data Masuk", 200

    except Exception as e:
        print(f"Error: {e}")
        return "Error", 400

if __name__ == '__main__':
    # Host 0.0.0.0 agar bisa diakses dari luar (ESP32)
    # Port 80 adalah default HTTP
    print("Server Berjalan... Menunggu data dari ESP32...")
    print("Pastikan ESP32 terhubung ke IP Laptop Anda.")
    app.run(host='0.0.0.0', port=80)