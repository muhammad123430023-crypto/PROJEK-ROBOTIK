# Firmware ESP32

Simpan sketch utama pada folder ini dengan nama `med_cabinet_esp32.ino`.

Sketch yang diberikan bersama bahan proyek bernama `robotfiksya.ino`. Isinya cocok ditempatkan sebagai firmware proyek setelah kelompok memastikan versi final dan wiring pin. Unggah melalui Arduino IDE dengan board ESP32 yang sesuai.

Serial output yang dibaca node ROS 2 harus berupa satu baris CSV:
`suhu,jarak,statusCode`

Baud rate: 115200.
