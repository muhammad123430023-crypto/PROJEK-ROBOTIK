<p align="center">
  <img src="docs/header.png" alt="Smart Room &amp; Medicine Cabinet Monitor Banner" width="90%">
</p>

<h1 align="center">🤖 ROS2 + ESP32 Smart Room &amp; Medicine Cabinet Monitoring System</h1>
<p align="center">
  <i>Project UAS MK Robotika Medis (BM25-41203) — Studi Kasus Ruang Rawat Inap RS (Ramah Disabilitas Tuli)</i>
</p>

---
 
## 👥 Anggota Kelompok
| Nama | NIM |
| :--- | :--- |
| *(Zahra Salim)* | *(123430033)* |
| *( Muhammad Raffi Adh dhuha)* | *(123430023)* |
| *(Geofany Srydevy Sinambela)* | *(123430014)* |

---

## 📌 Pendahuluan
Sistem ini merupakan implementasi **ROS2** yang terintegrasi dengan mikrokontroler **ESP32 DevKit V1** untuk memantau **bukaan pintu** dan **suhu ruangan** secara *real-time* pada ruang rawat inap / penyimpanan obat rumah sakit.

**Latar Belakang**

Pemantauan kondisi lingkungan dan akses penyimpanan obat menjadi aspek penting dalam operasional ruang rawat inap rumah sakit untuk menjaga keselamatan pasien serta kualitas sediaan farmasi. Kondisi suhu dan kelembapan yang tidak terpantau dapat memengaruhi stabilitas penyimpanan obat, sehingga diperlukan sistem pemantauan secara berkala dan berkelanjutan. Permenkes RI Nomor 40 Tahun 2022 mencantumkan persyaratan temperatur 24 ± 2 °C pada ruang pos perawat. Implementasi sistem monitoring berbasis ESP32 dan sensor DHT22 telah diteliti untuk memperoleh data suhu dan kelembapan secara real-time serta mendukung pengawasan kondisi lingkungan [1]–[3], [6], [11].

Selain kondisi lingkungan, pengawasan akses lemari obat juga diperlukan untuk mengetahui perubahan posisi pintu dan aktivitas pembukaan lemari. Penelitian mengenai sistem lemari obat berbasis IoT menunjukkan bahwa integrasi ESP32 dan sensor ultrasonik HC-SR04 dapat dimanfaatkan untuk mendukung pemantauan serta pengamanan penyimpanan obat [4], [7]. Keandalan pembacaan sensor ultrasonik juga perlu diperhatikan karena hasil pengukuran dapat dipengaruhi oleh gangguan sinyal dan ketidakstabilan pembacaan. Penggunaan metode penyaringan data menjadi salah satu pendekatan untuk mengurangi noise dan memperoleh hasil pengukuran yang lebih stabil [5].

Di samping pemantauan sensor, sistem peringatan juga perlu mempertimbangkan aksesibilitas terhadap pengguna. Penggunaan notifikasi yang hanya mengandalkan suara berpotensi membatasi penerimaan informasi oleh individu dengan gangguan pendengaran. Penelitian mengenai teknologi peringatan bagi penyandang tuli menunjukkan bahwa pentingnya penyediaan mekanisme peringatan alternatif, termasuk indikator visual dan perangkat getaran [8], [9]. Oleh karena itu, kombinasi buzzer dan tiga LED indikator dapat diterapkan sebagai mekanisme peringatan audio-visual agar informasi kondisi sistem lebih mudah dikenali oleh pengguna.

Berdasarkan kebutuhan tersebut, proyek mata kuliah Robotika Medis (BM25-41203) ini mengembangkan ROS2 + ESP32 Smart Room & Medicine Cabinet Monitoring System. Sistem mengintegrasikan sensor HC-SR04 dengan metode median filter untuk mendeteksi kondisi pintu lemari obat dan sensor DHT22 untuk mengukur suhu serta kelembapan ruangan. Seluruh proses akuisisi data dan peringatan lokal menggunakan ESP32 DevKit V1 dengan buzzer non-blocking dan tiga LED indikator. Data sensor kemudian dikirimkan melalui komunikasi Serial UART menggunakan format CSV dengan kecepatan 115200 baud menuju komputer yang menjalankan ROS2. Integrasi tersebut mengadopsi konsep komunikasi serial antara ESP32 dan ekosistem ROS2 dengan mekanisme publisher dan subscriber [10].

Pada sisi perangkat lunak, data diteruskan melalui /cabinet_publisher, dipublikasikan pada /cabinet_door_topic, kemudian diterima oleh /cabinet_subscriber. Sistem juga menerapkan mekanisme fault-aware menggunakan statusCode = 4 untuk menandai kondisi kesalahan sensor atau pembacaan yang tidak valid. Dengan rancangan tersebut, sistem diharapkan mampu menyediakan pemantauan kondisi ruangan dan lemari obat secara terintegrasi, sekaligus memberikan peringatan dini ketika ditemukan kondisi yang memerlukan perhatian petugas.

## Tujuan

1. Merancang sistem pemantauan suhu dan kelembapan ruang rawat inap serta kondisi pintu lemari obat menggunakan ESP32 DevKit V1, sensor DHT22, dan sensor ultrasonik HC-SR04.

2. Mengimplementasikan metode median filter pada pembacaan sensor HC-SR04 untuk mengurangi fluktuasi data dan meningkatkan kestabilan deteksi kondisi pintu lemari obat.

3. Mengembangkan sistem peringatan audio-visual menggunakan buzzer non-blocking dan tiga LED indikator untuk memberikan informasi ketika terdeteksi kondisi yang memerlukan perhatian petugas.

4. Mengintegrasikan ESP32 dengan ROS2 melalui komunikasi Serial UART berbasis format CSV untuk mengirimkan dan memproses data sensor menggunakan mekanisme publisher dan subscriber.

5. Menerapkan mekanisme fault-aware untuk mendeteksi kesalahan pembacaan sensor dan memberikan informasi status sistem berdasarkan kode kondisi yang telah ditentukan.

6. Menguji fungsionalitas sistem dalam melakukan pemantauan lingkungan, mendeteksi kondisi pintu lemari obat, serta menyampaikan peringatan secara terintegrasi dan real-time.

**Keunggulan & Fitur Utama:**
- **Monitoring Multi-Sensor:** Ultrasonik **HC-SR04** (jarak bukaan pintu `≤ 25,0 cm` dengan *median filter* 3 sampel) dan **DHT22** (suhu ruang rawat inap mengacu **Permenkes No. 40 Tahun 2022: 22,0 – 26,0 °C / 24 ± 2 °C**).
- **Peringatan Ganda (Audio + Visual / Ramah Disabilitas Tuli):** **Active Buzzer** (*non-blocking* `millis()`, makin dekat pintu makin cepat bunyinya) dan **3 LED Indikator** (Merah, Kuning, Hijau).
- **Fault-Aware (`statusCode = 4`):** Mendeteksi gangguan sensor (DHT22 stale `> 6 detik` / HC-SR04 gagal baca) sehingga tidak pernah salah melapor `AMAN`.
- **Integrasi ROS2:** Komunikasi Serial UART (`115200 baud`, format CSV `suhu,jarak,statusCode`) dengan fitur **auto-detect port COM** (`CP210`/`CH340`, fallback `COM9`).

---
- **Integrasi ROS2:** Komunikasi Serial UART (`115200 baud`, format CSV `suhu,jarak,statusCode`) dengan fitur **auto-detect port COM** (`CP210`/`CH340`, fallback `COM9`).

---


## 🧩 Diagram Blok Sistem

<p align="center">
  <img src="docs/diagramblok.png" alt="Diagram Blok Sistem" width="92%">
</p>

### 🔄 Diagram Alir Sistem

<p align="center">
  <img src="docs/diagram%20alir%201.0.jpeg"
       alt="Diagram Alir Sistem ESP32 dan ROS2"
       width="85%">
</p>

---

Diagram blok **ROS2 + ESP32 Smart Room & Medicine Cabinet Monitor** menggambarkan sistem pemantauan suhu, kelembapan, dan kondisi pintu lemari obat yang mengintegrasikan perangkat keras ESP32 dengan sistem komunikasi ROS2. Sistem bekerja dengan membaca data sensor, mengirimkan informasi ke komputer, dan menampilkan status pemantauan melalui terminal ROS2.

Komponen utama sistem terdiri atas:

**1. ESP32 DevKit V1 (Sensor + Buzzer + 3 LED)**

ESP32 berfungsi sebagai pusat kendali yang membaca data sensor dan mengaktifkan indikator sesuai kondisi sistem. Komponen yang digunakan meliputi:

- **HC-SR04:** Mendeteksi perubahan posisi pintu lemari obat berdasarkan jarak.
- **DHT22:** Mengukur suhu dan kelembapan ruangan.
- **Buzzer:** Memberikan peringatan suara.
- **3 LED:** Memberikan indikator visual kondisi sistem.

**2. Serial UART (CSV – 115200 Baud)**

Berfungsi mengirimkan data dari ESP32 ke komputer menggunakan komunikasi serial dengan format CSV dan kecepatan 115200 baud. Sistem mendukung deteksi otomatis port COM dengan fallback COM9.

**3. Node Publisher (**`publisher_cabinet.py`**)**

Menerima data dari ESP32 dan menerbitkannya ke topik ROS2 `/cabinet_door_topic` menggunakan tipe pesan `std_msgs/String`.

**4. Node Subscriber (**`subscriber_cabinet.py`**)**

Menerima data dari topik `/cabinet_door_topic`, kemudian membaca dan mencatat informasi kondisi sistem sebagai peringatan.

**5. Terminal ROS2**

Menampilkan hasil pemantauan dalam tiga kategori:

- **INFO (AMAN):** Sistem dalam kondisi normal.
- **WARN (PINTU):** Terdapat kondisi pintu yang memerlukan perhatian.
- **ERR (KRITIS):** Terdapat kesalahan atau gangguan sistem.

**6. Alur Kerja Sistem**

1. Sensor HC-SR04 dan DHT22 membaca kondisi lingkungan dan pintu lemari obat.
2. ESP32 memproses data serta mengaktifkan buzzer dan LED.
3. Data dikirim melalui Serial UART menuju komputer.
4. ROS2 Publisher meneruskan data ke `/cabinet_door_topic`.
5. ROS2 Subscriber menerima dan mencatat informasi.
6. Status sistem ditampilkan pada terminal ROS2.


## 📊 Tabel Indeks Status (Audio + Visual)

| `statusCode` | Kondisi Sistem | LED Indikator (Ramah Tuli) | Respons Buzzer |
| :---: | :--- | :--- | :--- |
| **`0`** | **AMAN** (`22,0–26,0 °C` & jarak `> 25,0 cm`) | **Hijau** menyala diam | `OFF` |
| **`1`** | **PERINGATAN — Pintu Terbuka** (`≤ 25,0 cm`, suhu normal) | **Kuning** berkedip (makin dekat makin cepat) | *Beep* makin dekat makin cepat (`≤ 10 cm` bunyi terus) |
| **`2`** | **PERINGATAN — Suhu Abnormal** (`< 22,0 °C` atau `> 26,0 °C`) | **Kuning** menyala diam | `1×` *beep* pendek tiap 3 detik |
| **`3`** | **KRITIS / BAHAYA** (Pintu `≤ 25,0 cm` **&** Suhu abnormal) | **Merah** berkedip cepat (nyala terus jika `≤ 10 cm`) | *Beep* cepat / bunyi terus (`≤ 10 cm`) |
| **`4`** | **ERROR SENSOR** (DHT22 / HC-SR04 gagal baca) | **Merah & Kuning** kedip bergantian | `2×` *beep* gangguan tiap 3 detik |

---

## 🛠️ LANGKAH-LANGKAH PEMBUATAN SISTEM

### 1 — Persiapan Komponen
| No | Komponen | Jumlah |
| :---: | :--- | :---: |
| 1 | ESP32 DevKit V1 (30-pin) | 1 |
| 2 | Sensor Ultrasonik HC-SR04 | 1 |
| 3 | Sensor Suhu DHT22 (AM2302) | 1 |
| 4 | Active Buzzer 3,3V–5V | 1 |
| 5 | LED 5mm (Merah, Kuning, Hijau) | 3 |
| 6 | Resistor `220 Ω – 1 kΩ` (untuk LED) | 3 |
| 7 | Breadboard, kabel jumper, kabel Micro-USB data | Secukupnya |
| 8 | PC Windows + Python + PIXI + ROS2 | 1 |
| 9 | Kabel jumper | 12 |

*(Opsional tapi disarankan: pembagi tegangan `1 kΩ + 2 kΩ` pada jalur `ECHO` HC-SR04 untuk menurunkan sinyal 5V ke ~3,3V agar pin ESP32 lebih aman.)*

### 2 — Perakitan & Pemetaan Pin (ESP32 DevKit V1)
| Komponen | Pin Komponen | Pin ESP32 | Keterangan |
| :--- | :--- | :--- | :--- |
| **HC-SR04** | `VCC` | `VIN` (5V) | Catu daya sensor ultrasonik |
| **HC-SR04** | `TRIG` | `D15` (GPIO 15) | Sinyal pemicu ultrasonik |
| **HC-SR04** | `ECHO` | `D4` (GPIO 4) | Sinyal pantulan (disarankan divider `1kΩ/2kΩ`) |
| **HC-SR04** | `GND` | `GND` | Ground bersama |
| **DHT22** | `VCC` | `3V3` | Catu daya sensor suhu |
| **DHT22** | `DATA` | `D23` (GPIO 23) | Sinyal data suhu 1-wire |
| **DHT22** | `GND` | `GND` | Ground bersama |
| **Active Buzzer** | `+` | `D18` (GPIO 18) | Alarm audio *non-blocking* |
| **Active Buzzer** | `-` | `GND` | Ground bersama |
| **LED 1 (Merah)** | `+` (seri R `220Ω–1kΩ`) | `D19` (GPIO 19) | Indikator **KRITIS / ERROR** |
| **LED 2 (Kuning)** | `+` (seri R `220Ω–1kΩ`) | `D21` (GPIO 21) | Indikator **PERINGATAN** |
| **LED 3 (Hijau)** | `+` (seri R `220Ω–1kΩ`) | `D22` (GPIO 22) | Indikator **AMAN** |
| **LED 1–3** | `-` (Katoda) | `GND` | Ground bersama (rel biru blok yang sama) |

### 3 — Upload Firmware ESP32 (Arduino IDE)
1. Buka file [`firmware/med_cabinet_esp32/med_cabinet_esp32.ino`](firmware/med_cabinet_esp32/med_cabinet_esp32.ino) di **Arduino IDE**.
2. Pilih Board **`DOIT ESP32 DEVKIT V1`** (atau **`ESP32 Dev Module`**) dan Port **`COM9`**.
3. Klik **Upload (`→`)** sampai selesai (`Hard resetting via RTS pin...`).
4. Cek hasil di **Serial Monitor (`115200 baud`)**.
5. **Penting:** Tutup Arduino IDE sepenuhnya sebelum menjalankan ROS2 agar port `COM9` tidak terkunci.

### 4 — Instalasi ROS2 (Windows + PIXI) & Pembuatan Package
1. **Siapkan environment ROS2 dengan PIXI di Windows:**
   - Pastikan **Python** dan **PIXI** sudah terinstal, lalu buat/buka workspace di `C:\pixi_ws`.
   - Aktifkan shell PIXI:
     ```bat
     cd /d C:\pixi_ws
     pixi shell
     ```
2. **Install dependency serial Python (`pyserial`):**
   ```bat
   pip install pyserial
   pip show pyserial
   ```
   Pastikan `pyserial` juga ditambahkan ke `install_requires` pada `setup.py`:
   ```python
   install_requires=['setuptools', 'pyserial'],
   ```
3. **Buat workspace & package ROS2 (`ament_python`):**
   ```bat
   mkdir C:\pixi_ws\ros2_ws\src
   cd /d C:\pixi_ws\ros2_ws\src
   ros2 pkg create med_cabinet_monitor --build-type ament_python
   ```
4. **Struktur direktori (`tree`) package `med_cabinet_monitor`:**
   ```text
   med_cabinet_monitor/
   ├── firmware/
   │   └── med_cabinet_esp32/
   │       └── med_cabinet_esp32.ino
   ├── med_cabinet_monitor/
   │   ├── __init__.py
   │   ├── publisher_cabinet.py
   │   └── subscriber_cabinet.py
   ├── resource/
   │   └── med_cabinet_monitor
   ├── package.xml
   ├── setup.cfg
   ├── setup.py
   └── README.md
   ```
   <p align="center">
     <img src="docs/tree_folder.png" alt="Tree Folder Package" width="75%">
   </p>

5. **Tambahkan `entry_points` di `setup.py`:**
   ```python
   entry_points={
       'console_scripts': [
           'publisher_cabinet = med_cabinet_monitor.publisher_cabinet:main',
           'subscriber_cabinet = med_cabinet_monitor.subscriber_cabinet:main',
       ],
   },
   ```

### 5 — Pembuatan *Publisher* dan *Subscriber*

#### **Publisher: [`publisher_cabinet.py`](med_cabinet_monitor/publisher_cabinet.py)**
Membaca data CSV (`suhu,jarak,statusCode`) dari port serial ESP32 (dengan *auto-detect* port `COM`, fallback `COM9`) lalu mem-publish ke topik `/cabinet_door_topic`.

```python
import rclpy
from rclpy.node import Node
from std_msgs.msg import String
import serial
import serial.tools.list_ports


def detect_esp32_port(fallback='COM9'):
    for port in serial.tools.list_ports.comports():
        desc = (port.description or '').lower()
        if any(k in desc for k in ['cp210', 'ch340', 'usb serial', 'uart']):
            return port.device
    return fallback


class CabinetPublisher(Node):
    def __init__(self):
        super().__init__('cabinet_publisher')
        self.publisher_ = self.create_publisher(String, 'cabinet_door_topic', 10)
        port = detect_esp32_port('COM9')
        self.serial_port = serial.Serial(port, 115200, timeout=1)
        self.get_logger().info(f'Terhubung ke ESP32 Lemari Obat pada port: {port}')
        self.timer = self.create_timer(0.5, self.publish_data)

    def publish_data(self):
        if self.serial_port.in_waiting > 0:
            raw = self.serial_port.readline().decode('utf-8', errors='ignore').strip()
            parts = raw.split(',')
            if len(parts) == 3:
                try:
                    suhu = float(parts[0])
                    dist = float(parts[1])
                    status = int(parts[2])
                except ValueError:
                    return
                msg = String()
                msg.data = f'{suhu:.1f},{dist:.1f},{status}'
                self.publisher_.publish(msg)
                self.get_logger().info(
                    f'Suhu: {suhu:.1f} C | Jarak Pintu: {dist:.1f} cm | Status: {status}'
                )


def main(args=None):
    rclpy.init(args=args)
    node = CabinetPublisher()
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    finally:
        if hasattr(node, 'serial_port') and node.serial_port.is_open:
            node.serial_port.close()
        node.destroy_node()
        if rclpy.ok():
            rclpy.shutdown()


if __name__ == '__main__':
    main()
```

#### **Subscriber: [`subscriber_cabinet.py`](med_cabinet_monitor/subscriber_cabinet.py)**
Berlangganan (*subscribe*) ke topik `/cabinet_door_topic`, mem-parsing `suhu,jarak,statusCode`, dan menampilkan status peringatan *real-time* di layar terminal.

```python
import rclpy
from rclpy.node import Node
from std_msgs.msg import String


class CabinetSubscriber(Node):
    def __init__(self):
        super().__init__('cabinet_subscriber')
        self.subscription = self.create_subscription(
            String,
            'cabinet_door_topic',
            self.listener_callback,
            10,
        )
        self.get_logger().info('Monitoring Pintu & Suhu Ruang Rawat Inap Aktif...')

    def listener_callback(self, msg):
        try:
            suhu_str, dist_str, status_str = msg.data.split(',')
            suhu = float(suhu_str)
            dist = float(dist_str)
            status = int(status_str)

            if status == 4:
                self.get_logger().error(
                    f'[ERROR SENSOR] Suhu: {suhu:.1f} C | Jarak: {dist:.1f} cm -> Cek koneksi DHT22/HC-SR04!'
                )
            elif status == 3:
                self.get_logger().error(
                    f'[KRITIS - PINTU TERBUKA & SUHU ABNORMAL] '
                    f'Jarak: {dist:.1f} cm (<= 25.0 cm) | Suhu: {suhu:.1f} C (di luar 22-26 C) -> Buzzer AKTIF!'
                )
            elif status == 1:
                self.get_logger().warn(
                    f'[PERINGATAN - PINTU TERBUKA] '
                    f'Jarak: {dist:.1f} cm (<= 25.0 cm) | Suhu: {suhu:.1f} C -> Buzzer AKTIF!'
                )
            elif status == 2:
                ket = 'TERLALU RENDAH (< 22.0 C)' if suhu < 22.0 else 'TERLALU TINGGI (> 26.0 C)'
                self.get_logger().warn(
                    f'[PERINGATAN - SUHU {ket}] '
                    f'Suhu: {suhu:.1f} C | Jarak: {dist:.1f} cm (> 25.0 cm) -> Buzzer AKTIF!'
                )
            else:
                self.get_logger().info(
                    f'[AMAN] Suhu: {suhu:.1f} C (22.0-26.0 C) | Jarak Pintu: {dist:.1f} cm (> 25.0 cm)'
                )
        except ValueError:
            pass


def main(args=None):
    rclpy.init(args=args)
    node = CabinetSubscriber()
    try:
        rclpy.spin(node)
    except KeyboardInterrupt:
        pass
    finally:
        node.destroy_node()
        if rclpy.ok():
            rclpy.shutdown()


if __name__ == '__main__':
    main()
```

### 6 — Build Workspace ROS2 (Windows + PIXI)
```bat
cd /d C:\pixi_ws
pixi shell
cd /d C:\pixi_ws\ros2_ws
colcon build
call install\setup.bat
```

### 7 — Menjalankan Node Publisher & Subscriber
- **Terminal 1 (Publisher):**
  ```bat
  cd /d C:\pixi_ws
  pixi shell
  cd /d C:\pixi_ws\ros2_ws
  call install\setup.bat
  ros2 run med_cabinet_monitor publisher_cabinet
  ```
- **Terminal 2 (Subscriber):**
  ```bat
  cd /d C:\pixi_ws
  pixi shell
  cd /d C:\pixi_ws\ros2_ws
  call install\setup.bat
  ros2 run med_cabinet_monitor subscriber_cabinet
  ```
*(Atau cukup klik dua kali `run_publisher.bat` dan `run_subscriber.bat` di `C:\pixi_ws\ros2_ws\`.)*

### 8 — Menampilkan RQT Graph (Wajib untuk Dokumentasi UAS)
Saat **Terminal 1 (`publisher_cabinet`)** dan **Terminal 2 (`subscriber_cabinet`)** sedang aktif berjalan, buka **Terminal 3** lalu jalankan:
```bat
cd /d C:\pixi_ws
pixi shell
rqt_graph
```
Pastikan opsi **Nodes/Topics (active)** terpilih dan klik tombol *Refresh*, sehingga terlihat jelas node `/cabinet_publisher` ⟶ topik `/cabinet_door_topic` ⟶ node `/cabinet_subscriber`.

<p align="center">
  <img src="docs/rqt_graph.png" alt="RQT Graph ROS2" width="90%">
</p>

### 9 — Menghentikan Node
- Tekan `Ctrl + C` di masing-masing terminal.

---

## 🎥 OUTPUT & VIDEO DEMONSTRASI SISTEM

### 1. Skema Rangkaian (Fritzing)
<p align="center">
  <img src="docs/fritzing_smart_room_monitor.png" alt="Skema Rangkaian Fritzing" width="92%">
</p>

<<<<<<< HEAD

Skema Fritzing ini menggambarkan rancangan perangkat keras **Smart Room Monitor** berbasis **ESP32 DevKit V1** yang dihubungkan ke ROS2 melalui komunikasi Serial **115200 baud**, dengan seluruh modul berbagi referensi ground pada rel **GND BERSAMA (-)** di breadboard. Mikrokontroler bertugas membaca sensor jarak ultrasonik **HC-SR04** (pin `VCC`, `TRG`, `ECH`, `GND`) dan sensor suhu-kelembapan **DHT11** (`VCC`, `DAT`, `GND`), lalu menyalakan **buzzer** serta **3 LED indikator aksesibilitas (ramah tuli)** beresistor `1kΩ` untuk status kritis (merah di `D19`), peringatan (kuning di `D21`), dan aman (hijau di `D22`). Saat perakitan fisik, perlu diperhatikan batas tegangan sinyal `ECHO` HC-SR04 terhadap GPIO ESP32—yang di dokumentasi disinggung lewat opsi *voltage divider* `1kΩ/2kΩ`—serta kecerahan LED di tegangan 3,3V. Selain itu, ada dua catatan konsistensi repositori: label **DHT11** pada skema berbeda dari rujukan **DHT22** pada bagian sebelumnya, dan di bawah gambar masih tampak sisa penanda *merge conflict* `<<<<<<< HEAD` pada `README.md`.

### 2. Output Serial Monitor Arduino IDE (`115200 baud`)
<p align="center">
  <img src="docs/output_arduino.png" alt="Output Serial Monitor Arduino IDE" width="85%">
</p>
=======
| Nama | NIM | Peran |
|---|---|---|

| [Zahra Salim] | [123430033] | [Ketua] |  | [Integrasi Sistem ROS2, Hardware & Firmware ESP32, perbaikan laporan github] |

| [ Muhammad Raffi Adh dhuha] | [123430026] | [Dokumentasi GitHub, pembuatan rancangan video] |

| [ Geofany Sinambela ] | [123430014] | [Dokumentasi laporan GitHub dan video] |
>>>>>>> 8220a1b009c6e17599d960f0ff9d26056f23453c

### 3. Output Terminal ROS2 Publisher (`cabinet_publisher`)
<p align="center">
  <img src="docs/output_publisher.png" alt="Output ROS2 Publisher" width="90%">
</p>

### 4. Output Terminal ROS2 Subscriber (`cabinet_subscriber`)
<p align="center">
  <img src="docs/output_subscriber.png" alt="Output ROS2 Subscriber" width="90%">
</p>

### 5. Video Demo Sistem

**Link Video Demonstrasi**

[![Video Demonstrasi Smart Room & Medicine Cabinet Monitor](https://img.youtube.com/vi/i_h8n9YRCjQ/hqdefault.jpg)](https://www.youtube.com/watch?v=i_h8n9YRCjQ)

**Tonton Video Demonstrasi:**

[Klik di sini untuk menonton video di YouTube](https://www.youtube.com/watch?v=i_h8n9YRCjQ)

---
## **Hasil Pengerjaan Proyek**

Berdasarkan perancangan dan implementasi **ROS2 + ESP32 Smart Room & Medicine Cabinet Monitoring System**, diperoleh sistem monitoring ruang rawat inap yang mengintegrasikan pemantauan suhu dan kelembapan ruangan serta sistem peringatan audio-visual. ESP32 DevKit V1 berfungsi sebagai pusat kendali yang membaca data sensor, mengaktifkan indikator, dan mengirimkan informasi ke komputer untuk dipantau menggunakan ROS2.

### **1. Hasil Implementasi Perangkat Keras**

Perangkat keras dirancang menggunakan ESP32 DevKit V1 dengan komponen sebagai berikut:

- **HC-SR04:** Mendeteksi jarak untuk mengetahui kondisi monitoring rawat inap dengan batas deteksi 25 cm.
- **DHT22:** Mengukur suhu dan kelembapan ruang rawat inap.
- **Active Buzzer:** Memberikan peringatan berupa suara.
- **Tiga LED:** Menampilkan indikator visual berwarna merah, kuning, dan hijau.

### **2. Hasil Implementasi Sistem Peringatan**

Sistem menghasilkan lima status kondisi berdasarkan pembacaan sensor:

| Status | Kondisi          | Indikator                                                                   |
| ------ | ---------------- | --------------------------------------------------------------------------- |
| 0      | AMAN             | LED hijau menyala, buzzer mati                                              |
| 1      | Pintu terbuka    | LED kuning berkedip, buzzer berbunyi                                        |
| 2      | Suhu abnormal    | LED kuning menyala, buzzer berbunyi singkat                                 |
| 3      | Kondisi kritis   | LED merah berkedip, buzzer berbunyi cepat                                   |
| 4      | Kesalahan sensor | LED merah dan kuning berkedip bergantian, buzzer memberikan tanda kesalahan |

Penggunaan buzzer dan tiga LED menghasilkan sistem peringatan multimodal berbasis audio-visual yang turut mempertimbangkan aksesibilitas bagi penyandang tuli.

### **3. Hasil Implementasi Komunikasi ESP32 dan ROS2**

Komunikasi ESP32 dengan komputer menggunakan Serial UART dengan kecepatan 115200 baud dan format data CSV yang terdiri atas suhu, jarak, dan kode status (`suhu,jarak,statusCode`). Program Publisher juga dilengkapi fitur deteksi otomatis port COM untuk mengenali koneksi ESP32.

### **4. Hasil Implementasi ROS2**

Integrasi ROS2 menggunakan dua node utama:

- **Publisher (**`publisher_cabinet`**):** Membaca data serial dari ESP32 dan menerbitkannya ke topik `/cabinet_door_topic`.
- **Subscriber (**`subscriber_cabinet`**):** Menerima data dari topik tersebut dan menampilkan informasi kondisi sistem pada terminal.

Hubungan komunikasi kedua node dapat ditampilkan menggunakan `rqt_graph` dengan alur:

`/cabinet_publisher` → `/cabinet_door_topic` → `/cabinet_subscriber`

### **5. Hasil Akhir Sistem**

Hasil akhir proyek berupa rancangan sistem monitoring terintegrasi dengan kemampuan:

1. Memantau suhu dan kelembapan ruang rawat inap.
2. Mendeteksi kondisi pintu lemari obat menggunakan HC-SR04.
3. Memberikan peringatan audio-visual melalui buzzer dan LED.
4. Mengirimkan data sensor dari ESP32 menuju komputer.
5. Menampilkan informasi pemantauan melalui ROS2 Publisher dan Subscriber.
6. Mendeteksi kesalahan pembacaan sensor menggunakan mekanisme *fault-aware* (`statusCode = 4`).






## 🚧 KENDALA & SOLUSI (TROUBLESHOOTING)

1. **Port COM ESP32 Berubah-ubah / Hilang**
   - *Kendala:* Nomor port COM bisa berubah saat USB dicabut-pasang atau muncul `NO PORTS DISCOVERED` di Arduino IDE.
   - *Solusi:* `publisher_cabinet.py` sudah dilengkapi fungsi **auto-detect port** (`cp210`, `ch340`, `usb serial`, `uart`) dengan fallback `COM9`. Jika Arduino IDE macet tidak menampilkan port, centang *Show all ports* atau tutup dan buka ulang Arduino IDE.
2. **Serial Monitor Arduino Mengunci Port (`PermissionError: Access is denied`)**
   - *Kendala:* ROS2 gagal membuka `COM9` karena masih dipakai oleh Arduino IDE / Serial Monitor.
   - *Solusi:* Tutup Serial Monitor dan seluruh jendela Arduino IDE sepenuhnya sebelum menjalankan node `publisher_cabinet`.
3. **Jalur Rel Pinggir Breadboard Terputus di Tengah**
   - *Kendala:* DHT11, buzzer, dan 3 LED sempat tidak menyala karena rel biru (`GND`) dan merah (`+`) pada breadboard 830 titik terputus di tengah (~baris 30).
   - *Solusi:* Pastikan kabel `GND` dari ESP32 berada pada **blok rel biru yang sama** dengan kabel `-` komponen (atau langsung dihubungkan ke baris pin `GND` ESP32).
4. **LED Indikator Tidak Menyala**
   - *Kendala:* Penggunaan resistor nilai terlalu besar (`220 kΩ`) atau polaritas kaki LED terbalik membuat arus terlalu kecil sehingga LED padam.
   - *Solusi:* Gunakan resistor **`220 Ω – 1 kΩ`** dan pastikan kaki panjang (`+`) menuju resistor/pin ESP32 serta kaki pendek (`-`) menuju `GND`.
5. **Logika Deteksi Pintu & Fault Sensor (`statusCode = 4`)**
   - *Kendala:* Pembacaan gagal/timeout HC-SR04 yang awalnya diubah ke `0 cm` serta DHT yang gagal dibaca berpotensi memicu status palsu `AMAN`, dan `delay()` panjang memperlambat respons sensor.
   - *Solusi:* Gunakan **median filter 3 sampel**, kembalikan `-1.0` saat sensor gagal baca (`statusCode = 4` / `ERROR SENSOR`), kontrol buzzer & 3 LED secara **non-blocking (`millis()`)**, dan pisahkan pembacaan `DHT22` (16-bit *signed-magnitude*) dengan jeda ketat minimal 2 detik.

**Kesimpulan**
1. Sistem telah berhasil dirancang untuk memantau suhu dan kelembapan ruang rawat inap menggunakan ESP32 dan sensor.
2. Sistem menggunakan buzzer dan tiga LED sebagai peringatan multimodal berbasis audio-visual yang ramah bagi penyandang tuli.
3. Integrasi ROS2 memungkinkan data sensor dikirim dan dipantau melalui mekanisme Publisher dan Subscriber.
4. Sistem memiliki lima status, yaitu AMAN, pintu terbuka, suhu abnormal, kritis, dan error sensor.
5. Secara keseluruhan, sistem ini dirancang untuk membantu petugas rumah sakit memantau kondisi ruang rawat inap serta memberikan peringatan ketika terjadi kondisi yang memerlukan perhatian.

**Referensi**

[1]. S. Supriyanto and N. D. Setiawan, "Rancang Bangun Sistem Real-Time Monitoring Suhu dan Kelembaban Menggunakan ESP32," ELKOM, vol. 18, no. 1, 2024. DOI: 10.51903/elkom.v18i1.3064.

[2]. A. I. Bakti, M. A. Laoh, H. I. R. Mosey, Jumriadi, M. M. Lumembang, and V. A. Suoth, "Sistem Monitoring Suhu dan Kelembaban dan Kadar CO2 di Udara Berbasis Internet of Things," Jurnal MIPA, vol. 13, no. 2, 2024. DOI: 10.35799/jm.v13i2.56234.

[3]. E. C. I. Sitopu and A. Subari, "Rancang Bangun Sistem Pemantauan Kualitas Udara (CO2, NH3, Partikulat Debu PM2.5, Suhu, dan Kelembapan) dengan Sensor MQ 135, DHT22, dan DSM501A secara Real-Time Berbasis ESP32 dan IoT," Gema Teknologi, vol. 21, no. 4, pp. 159–166, 2022. DOI: 10.14710/gt.v21i4.90286.

[4]. A. Adhamatika, B. A. Salsabilah, D. Triardianto, D. A. Putri, and S. C. Yuansah, "Pengujian Akurasi Sensor Ultrasonik HC-SR04 dalam Mengukur Jarak Suatu Benda," NACIA, vol. 2, no. 1, 2024. DOI: 10.25047/nacia.v2i1.236.

[5]. I. Hudati, E. S. A. Nugroho, and N. D. Resty, "Implementasi Filter Kalman pada Sensor Jarak Berbasis Ultrasonik," Jurnal Listrik, Instrumentasi, dan Elektronika Terapan, vol. 2, no. 2, 2021. DOI: 10.22146/juliet.v2i2.71147.

[6]. M. F. Hidayat, B. Rahmat, and A. N. Sihananto, "Monitoring dan Kontrol Ruangan Obat dengan Sistem IoT dan Fuzzy," Jurnal Informatika dan Rekayasa Elektronika, vol. 7, no. 2, pp. 312–322, 2024. DOI: 10.36595/jire.v7i2.1286.

[7]. S. Balachandran and S. Mohd Shah, "IoT-Based Automated Cabinet System for Drugs Storage and Accurate Retrieval for Operation Theater Application," Journal of Electronic Voltage and Application, vol. 5, no. 2, pp. 17–28, 2024. Artikel jurnal.

[8]. U. Kshirsagar, T. Oh, B. Tomaszewski, and G. Behm, "Inclusive Emergency Alerts: A Cloud-Based Haptic and Visual Notification System for the Deaf and Hard of Hearing," in Proceedings of the International ISCRAM Conference, vol. 22, 2025. DOI: 10.59297/xgzym310.

[9]. E. Smedberg, E. Ronchi, and V. Hutchison, "Alarm Technologies to Wake Sleeping People Who are Deaf or Hard of Hearing," Fire Technology, vol. 58, pp. 2485–2507, 2022. DOI: 10.1007/s10694-022-01265-8.

[10]. B. F. Abaza, "AI-Driven Dynamic Covariance for ROS 2 Mobile Robot Localization," Sensors, vol. 25, no. 10, Art. no. 3026, 2025. DOI: 10.3390/s25103026.

[11]. Kementerian Kesehatan Republik Indonesia, Peraturan Menteri Kesehatan Republik Indonesia Nomor 40 Tahun 2022 tentang Persyaratan Teknis Bangunan, Prasarana, dan Peralatan Kesehatan Rumah Sakit, 2022.
