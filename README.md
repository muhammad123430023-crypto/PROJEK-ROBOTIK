# Smart Room & Medicine Cabinet Monitoring System (ROS 2 + ESP32)

Proyek UAS Robotika Medis (BM25-41203), Program Studi Teknik Biomedis ITERA.

## Ringkasan
Sistem ini mengintegrasikan ESP32 dengan ROS 2 untuk memantau suhu menggunakan DHT22 dan jarak menggunakan HC-SR04 sebagai indikator kondisi pintu. ESP32 mengolah pembacaan sensor, mengendalikan indikator LED dan buzzer secara lokal, lalu mengirimkan data CSV melalui USB serial ke node ROS 2 Publisher. Node Subscriber menerima pesan dari topic ROS 2 dan menampilkan status sistem pada terminal.

> Catatan: pada implementasi saat ini, LED dan buzzer dikendalikan langsung oleh firmware ESP32. Subscriber ROS 2 menampilkan hasil monitoring pada terminal, bukan mengendalikan output fisik.

## Arsitektur
```text
DHT22 + HC-SR04
       |
       v
     ESP32
  (sensor + status
   + LED/buzzer)
       |
   USB Serial
       |
       v
ROS 2 Publisher: /cabinet_publisher
       |
       | topic: /cabinet_door_topic
       v
ROS 2 Subscriber: /cabinet_subscriber
       |
       v
Terminal monitoring
```

## Komponen
- ESP32 DevKit V1
- Sensor suhu DHT22
- Sensor ultrasonik HC-SR04
- Active buzzer
- LED merah, kuning, hijau
- Resistor LED 220 ohm–1 kohm
- Breadboard, kabel jumper, kabel USB data

**Keselamatan rangkaian:** pin ECHO HC-SR04 umumnya mengeluarkan sinyal 5 V. Gunakan pembagi tegangan atau logic-level shifter agar sinyal ke GPIO ESP32 menjadi sekitar 3,3 V. Pastikan semua ground terhubung bersama.

## Status sistem
| Kode | Kondisi | Indikator |
|---|---|---|
| 0 | Aman: suhu 22–26 °C dan jarak pintu > 25 cm | LED hijau, buzzer mati |
| 1 | Pintu terindikasi terbuka | LED kuning berkedip, buzzer |
| 2 | Suhu di luar rentang konfigurasi | LED kuning, buzzer berkala |
| 3 | Pintu terbuka dan suhu abnormal | LED merah, buzzer |
| 4 | Sensor gagal dibaca / data tidak valid | LED merah-kuning, pola buzzer gangguan |

Rentang dan ambang di atas adalah parameter konfigurasi proyek, bukan klaim bahwa semua jenis obat harus disimpan pada rentang tersebut. Kondisi penyimpanan harus disesuaikan dengan label produk dan ketentuan fasilitas kesehatan.

## Struktur repository
```text
PROJEK-ROBOTIK/
├── README.md
├── firmware/
│   └── med_cabinet_esp32/
│       └── med_cabinet_esp32.ino
└── ros2_ws/
    └── src/
        └── med_cabinet_monitor/
            ├── med_cabinet_monitor/
            │   ├── __init__.py
            │   ├── publisher_cabinet.py
            │   └── subscriber_cabinet.py
            ├── resource/
            │   └── med_cabinet_monitor
            ├── package.xml
            ├── setup.cfg
            └── setup.py
```

## Persiapan firmware ESP32
1. Buka `firmware/med_cabinet_esp32/med_cabinet_esp32.ino` menggunakan Arduino IDE.
2. Pilih board ESP32 DevKit V1 / ESP32 Dev Module.
3. Sesuaikan pin dengan rangkaian aktual.
4. Upload firmware dan atur Serial Monitor pada 115200 baud untuk pengujian.
5. Tutup Serial Monitor sebelum menjalankan node ROS 2 agar port serial tidak sedang digunakan aplikasi lain.

## Persiapan ROS 2
Contoh berikut untuk lingkungan ROS 2 berbasis Linux/Ubuntu dan workspace colcon. Nama port serial perlu disesuaikan dengan perangkat.

1. Buat workspace:
   ```bash
   mkdir -p ~/ros2_ws/src
   ```
2. Letakkan folder package `med_cabinet_monitor` di dalam `~/ros2_ws/src/`.
3. Install dependency Python:
   ```bash
   python3 -m pip install pyserial
   ```
4. Build package:
   ```bash
   cd ~/ros2_ws
   source /opt/ros/<distro>/setup.bash
   rosdep install --from-paths src --ignore-src -r -y
   colcon build
   source install/setup.bash
   ```
   Ganti `<distro>` dengan distro ROS 2 yang benar-benar terpasang.

## Menjalankan sistem
Pastikan firmware sudah berjalan dan port serial ESP32 diketahui. Ubah port default pada `publisher_cabinet.py` jika diperlukan.

Terminal 1:
```bash
source /opt/ros/<distro>/setup.bash
source ~/ros2_ws/install/setup.bash
ros2 run med_cabinet_monitor publisher_cabinet
```

Terminal 2:
```bash
source /opt/ros/<distro>/setup.bash
source ~/ros2_ws/install/setup.bash
ros2 run med_cabinet_monitor subscriber_cabinet
```

Terminal 3 untuk memeriksa topic dan graph:
```bash
ros2 topic list
ros2 topic echo /cabinet_door_topic
rqt_graph
```

## Node dan topic
- Publisher node: `/cabinet_publisher`
- Subscriber node: `/cabinet_subscriber`
- Topic: `/cabinet_door_topic`
- Message type: `std_msgs/msg/String`
- Payload: `suhu,jarak,statusCode`

## Dokumentasi dan bukti pengujian
Tambahkan screenshot aktual ke repository setelah sistem diuji:
- Struktur folder package (tree).
- RQT Graph saat kedua node aktif.
- Output publisher dan subscriber.
- Serial Monitor ESP32.
- Foto rangkaian hardware.
- Video demonstrasi (opsional).

Jangan menggunakan screenshot contoh sebagai bukti pengujian kelompok. Ganti dengan hasil yang benar-benar diperoleh saat menjalankan sistem.

## Troubleshooting
| Masalah | Pemeriksaan / solusi |
|---|---|
| Port serial tidak ditemukan | Periksa kabel USB data, Device Manager / `ls /dev/ttyUSB*` atau `ls /dev/ttyACM*`, dan sesuaikan port pada publisher. |
| Port sedang digunakan | Tutup Arduino Serial Monitor dan aplikasi lain yang memakai port tersebut. |
| Publisher tidak mengirim pesan | Periksa format serial CSV, baud rate 115200, dan pastikan setiap baris berisi tiga nilai. |
| Subscriber tidak menerima pesan | Periksa nama topic, domain ROS 2, dan jalankan `ros2 topic list`. |
| Sensor ultrasonik tidak stabil | Periksa wiring, ground bersama, posisi sensor, dan pembagi tegangan pada ECHO. |
| Sensor suhu error | Periksa pin DATA, catu daya, koneksi, dan jeda pembacaan DHT22. |

## Anggota kelompok
Lengkapi tabel berikut dengan data anggota kelompok yang sebenarnya.

| Nama | NIM | Peran |
|---|---|---|
| [Nama anggota 1] | [NIM] | [Peran] |
| [Nama anggota 2] | [NIM] | [Peran] |
| [Nama anggota 3] | [NIM] | [Peran] |

## Catatan
Proyek ini merupakan prototipe akademik untuk pembelajaran integrasi ROS 2 dan mikrokontroler. Sistem bukan perangkat medis tervalidasi dan tidak boleh digunakan sebagai satu-satunya dasar keputusan klinis atau penyimpanan obat.
