# SERVER USING PHYTON
# MAIN REFERENCE : https://www.digitalocean.com/community/tutorials/python-simplehttpserver-http-server
# Library

import http.server
import socketserver
import json
from datetime import datetime
import sys

PORT = 8000

#  FILE LOG
LOG_FILE = "esp32_button_log.txt"

class CustomHandler(http.server.SimpleHTTPRequestHandler):
    # Metode yang dipanggil saat server menerima permintaan POST
    def do_POST(self):
        # Catat panjang konten (dari *referensi juga)
        content_length = int(self.headers['Content-Length'])

        # Body dari permintaan POST (*Ref)
        post_data_bytes = self.rfile.read(content_length)
        post_data_str = post_data_bytes.decode('utf-8')

        # LOG data, tambahkan time stamp
        print(f"[{datetime.now().strftime('%Y-%m-%d %H:%M:%S')}] Received POST data: {post_data_str}")

        # MENULIS DATA KE FILE LOG (*) Lihat referensi
        try:
            with open(LOG_FILE, 'a') as f:
                f.write(f"[{datetime.now().isoformat()}] {post_data_str}\n")
        except Exception as e:
            print(f"ERROR writing to log file: {e}", file=sys.stderr)

        self.send_response(200)
        self.send_header('Content-type', 'text/html')
        self.end_headers()
        response_message = b"POST request received successfully!"
        self.wfile.write(response_message)

# Menjalankan server
with socketserver.TCPServer(("", PORT), CustomHandler) as httpd:
    print(f"Python Web Server is running on port {PORT}")
    httpd.serve_forever()