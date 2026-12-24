// ============================================================
// Sistem Monitoring Pintu & Suhu Ruang Rawat Inap (ROS2 + ESP32)
// Fitur: HC-SR04 + DHT22 + Buzzer + 3 LED Aksesibilitas (Tuli)
// Arsitektur: Non-Blocking (millis), Fault-Aware, Median Filter
// ============================================================

#define DEBUG_MODE true

// Definisi Pin ESP32 DevKit V1
#define TRIG_PIN       15  // Pin Trig HC-SR04 -> D15 (GPIO 15)
#define ECHO_PIN       4   // Pin Echo HC-SR04 -> D4  (GPIO 4)
#define BUZZER_PIN     18  // Pin Positif (+) Buzzer -> D18 (GPIO 18)
#define DHT_PIN        23  // Pin DATA DHT22 -> D23 (GPIO 23)

// Pin 3 LED Aksesibilitas (masing-masing seri Resistor 220R - 1K, JANGAN 220K!)
#define LED_MERAH_PIN  19  // LED 1 Merah  (Bahaya / Kritis / Error) -> D19
#define LED_KUNING_PIN 21  // LED 2 Kuning/Putih (Peringatan)        -> D21
#define LED_HIJAU_PIN  22  // LED 3 Hijau  (Aman / Normal)           -> D22

// Ambang batas sistem (Permenkes No. 40 Tahun 2022: 24 +/- 2 C)
const float BATAS_PINTU_CM   = 25.0f;
const float BATAS_SUHU_MIN_C = 22.0f;
const float BATAS_SUHU_MAX_C = 26.0f;

const unsigned long DHT_INTERVAL_MS    = 2000;
const unsigned long SENSOR_INTERVAL_MS = 1000;
const unsigned long MAX_DHT_AGE_MS     = 6000;

float suhuTerakhir = -1.0f;
float jarakTerakhir = -1.0f;
bool suhuPernahValid = false;
unsigned long lastDhtAttemptMs = 0;
unsigned long lastDhtSuccessMs = 0;
unsigned long lastSampleMs = 0;
int statusAktif = 4;

unsigned long lastBuzzerToggleMs = 0;
bool buzzerState = false;
int buzzerStep = 0;

unsigned long lastLedToggleMs = 0;
bool ledBlinkState = false;

bool waitForLevel(int level, unsigned long timeoutUs) {
  unsigned long start = micros();
  while (digitalRead(DHT_PIN) != level) {
    if (micros() - start > timeoutUs) {
      return false;
    }
  }
  return true;
}

bool bacaDHT22Langsung(float &suhuOut) {
  uint8_t data[5] = {0, 0, 0, 0, 0};

  // Sinyal start DHT22 (minimal 1 ms LOW; pakai 5 ms agar stabil)
  pinMode(DHT_PIN, OUTPUT);
  digitalWrite(DHT_PIN, LOW);
  delay(5);
  pinMode(DHT_PIN, INPUT_PULLUP);
  delayMicroseconds(15);

  if (!waitForLevel(LOW, 250))  return false;
  if (!waitForLevel(HIGH, 250)) return false;
  if (!waitForLevel(LOW, 250))  return false;

  for (int i = 0; i < 40; i++) {
    if (!waitForLevel(HIGH, 200)) return false;
    unsigned long tHigh = micros();
    if (!waitForLevel(LOW, 200))  return false;
    unsigned long dur = micros() - tHigh;

    data[i / 8] <<= 1;
    if (dur > 42) {
      data[i / 8] |= 1;
    }
  }

  uint8_t checksum = (uint8_t)(data[0] + data[1] + data[2] + data[3]);
  if (data[4] != checksum) {
    return false;
  }

  // Decode suhu 16-bit signed-magnitude khusus DHT22 (resolusi 0.1 C)
  uint16_t rawTemp = ((uint16_t)(data[2] & 0x7F) << 8) | data[3];
  float t = rawTemp * 0.1f;
  if (data[2] & 0x80) {
    t = -t;
  }

  if (t < -40.0f || t > 80.0f) {
    return false;
  }
  suhuOut = t;
  return true;
}

float bacaJarakSekali() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(5);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) {
    return -1.0f;
  }
  return (duration * 0.0343f) / 2.0f;
}

float bacaJarakMedian() {
  float samples[3];
  int validCount = 0;

  for (int i = 0; i < 3; i++) {
    float d = bacaJarakSekali();
    if (d >= 1.5f && d <= 400.0f) {
      samples[validCount++] = d;
    }
    if (i < 2) {
      delay(25);
    }
  }

  if (validCount == 0) return -1.0f;
  if (validCount == 1) return samples[0];
  if (validCount == 2) return (samples[0] + samples[1]) * 0.5f;

  if (samples[0] > samples[1]) { float tmp = samples[0]; samples[0] = samples[1]; samples[1] = tmp; }
  if (samples[1] > samples[2]) { float tmp = samples[1]; samples[1] = samples[2]; samples[2] = tmp; }
  if (samples[0] > samples[1]) { float tmp = samples[0]; samples[0] = samples[1]; samples[1] = tmp; }
  return samples[1];
}

void updateBuzzerNonBlocking(unsigned long now) {
  if (statusAktif == 0) {
    buzzerState = false;
    buzzerStep = 0;
    digitalWrite(BUZZER_PIN, LOW);
    return;
  }

  if (statusAktif == 1 || statusAktif == 3) {
    if (jarakTerakhir > 0.0f && jarakTerakhir <= 10.0f) {
      buzzerState = true;
      digitalWrite(BUZZER_PIN, HIGH);
      return;
    }
    unsigned long onTime  = (jarakTerakhir <= 18.0f) ? 100 : 150;
    unsigned long offTime = (jarakTerakhir <= 18.0f) ? 100 : 250;
    unsigned long interval = buzzerState ? onTime : offTime;
    if (now - lastBuzzerToggleMs >= interval) {
      lastBuzzerToggleMs = now;
      buzzerState = !buzzerState;
      digitalWrite(BUZZER_PIN, buzzerState ? HIGH : LOW);
    }
    return;
  }

  if (statusAktif == 2) {
    unsigned long interval = buzzerState ? 120 : 2880;
    if (now - lastBuzzerToggleMs >= interval) {
      lastBuzzerToggleMs = now;
      buzzerState = !buzzerState;
      digitalWrite(BUZZER_PIN, buzzerState ? HIGH : LOW);
    }
    return;
  }

  const unsigned long faultPattern[4] = {80, 80, 80, 2760};
  if (now - lastBuzzerToggleMs >= faultPattern[buzzerStep]) {
    lastBuzzerToggleMs = now;
    buzzerStep = (buzzerStep + 1) % 4;
    buzzerState = (buzzerStep == 0 || buzzerStep == 2);
    digitalWrite(BUZZER_PIN, buzzerState ? HIGH : LOW);
  }
}

void updateLedNonBlocking(unsigned long now) {
  if (statusAktif == 0) {
    digitalWrite(LED_MERAH_PIN, LOW);
    digitalWrite(LED_KUNING_PIN, LOW);
    digitalWrite(LED_HIJAU_PIN, HIGH);
    return;
  }

  if (statusAktif == 1) {
    digitalWrite(LED_MERAH_PIN, LOW);
    digitalWrite(LED_HIJAU_PIN, LOW);
    unsigned long blinkMs = (jarakTerakhir <= 10.0f) ? 100 : ((jarakTerakhir <= 18.0f) ? 200 : 400);
    if (now - lastLedToggleMs >= blinkMs) {
      lastLedToggleMs = now;
      ledBlinkState = !ledBlinkState;
      digitalWrite(LED_KUNING_PIN, ledBlinkState ? HIGH : LOW);
    }
    return;
  }

  if (statusAktif == 2) {
    digitalWrite(LED_MERAH_PIN, LOW);
    digitalWrite(LED_KUNING_PIN, HIGH);
    digitalWrite(LED_HIJAU_PIN, LOW);
    return;
  }

  if (statusAktif == 3) {
    digitalWrite(LED_KUNING_PIN, LOW);
    digitalWrite(LED_HIJAU_PIN, LOW);
    if (jarakTerakhir > 0.0f && jarakTerakhir <= 10.0f) {
      digitalWrite(LED_MERAH_PIN, HIGH);
    } else if (now - lastLedToggleMs >= 150) {
      lastLedToggleMs = now;
      ledBlinkState = !ledBlinkState;
      digitalWrite(LED_MERAH_PIN, ledBlinkState ? HIGH : LOW);
    }
    return;
  }

  digitalWrite(LED_HIJAU_PIN, LOW);
  if (now - lastLedToggleMs >= 300) {
    lastLedToggleMs = now;
    ledBlinkState = !ledBlinkState;
    digitalWrite(LED_MERAH_PIN, ledBlinkState ? HIGH : LOW);
    digitalWrite(LED_KUNING_PIN, ledBlinkState ? LOW : HIGH);
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(DHT_PIN, INPUT_PULLUP);

  pinMode(LED_MERAH_PIN, OUTPUT);
  pinMode(LED_KUNING_PIN, OUTPUT);
  pinMode(LED_HIJAU_PIN, OUTPUT);

  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(TRIG_PIN, LOW);

  // Tes nyala singkat 3 LED saat boot
  digitalWrite(LED_MERAH_PIN, HIGH);
  digitalWrite(LED_KUNING_PIN, HIGH);
  digitalWrite(LED_HIJAU_PIN, HIGH);
  delay(500);
  digitalWrite(LED_MERAH_PIN, LOW);
  digitalWrite(LED_KUNING_PIN, LOW);
  digitalWrite(LED_HIJAU_PIN, LOW);

  delay(1500);
  lastDhtAttemptMs = millis() - DHT_INTERVAL_MS;
  lastSampleMs = millis() - SENSOR_INTERVAL_MS;

  if (DEBUG_MODE) {
    Serial.println("SISTEM SIAP (DHT22 + 3 LED)");
  }
}

void loop() {
  unsigned long now = millis();

  if (now - lastDhtAttemptMs >= DHT_INTERVAL_MS) {
    lastDhtAttemptMs = now;
    float t = 0.0f;
    if (bacaDHT22Langsung(t)) {
      suhuTerakhir = t;
      suhuPernahValid = true;
      lastDhtSuccessMs = now;
    }
  }

  if (now - lastSampleMs >= SENSOR_INTERVAL_MS) {
    lastSampleMs = now;

    jarakTerakhir = bacaJarakMedian();

    bool sensorSuhuError  = (!suhuPernahValid) || (now - lastDhtSuccessMs > MAX_DHT_AGE_MS);
    bool sensorJarakError = (jarakTerakhir < 0.0f);

    float suhuKirim = sensorSuhuError ? -1.0f : suhuTerakhir;

    if (sensorSuhuError || sensorJarakError) {
      statusAktif = 4;
    } else {
      bool pintuTerbuka = (jarakTerakhir <= BATAS_PINTU_CM);
      bool suhuAbnormal = (suhuTerakhir < BATAS_SUHU_MIN_C || suhuTerakhir > BATAS_SUHU_MAX_C);

      if (pintuTerbuka && suhuAbnormal) {
        statusAktif = 3;
      } else if (pintuTerbuka) {
        statusAktif = 1;
      } else if (suhuAbnormal) {
        statusAktif = 2;
      } else {
        statusAktif = 0;
      }
    }

    // Baris CSV untuk ROS2
    Serial.print(suhuKirim, 1);
    Serial.print(",");
    Serial.print(jarakTerakhir, 1);
    Serial.print(",");
    Serial.println(statusAktif);

    // Tampilan Serial Monitor jelas & tetap pendek (<= 30 karakter/baris)
    if (DEBUG_MODE) {
      Serial.print("Suhu: ");
      if (sensorSuhuError) {
        Serial.print("ERR");
      } else {
        Serial.print(suhuTerakhir, 1);
        Serial.print(" C");
      }
      Serial.print(" | Jarak: ");
      if (sensorJarakError) {
        Serial.println("ERR");
      } else {
        Serial.print(jarakTerakhir, 1);
        Serial.println(" cm");
      }

      if (statusAktif == 4) {
        Serial.println("Status: ERROR SENSOR");
        Serial.println("Indikator: LED MERAH+KUNING");
      } else if (statusAktif == 3) {
        Serial.println("Status: KRITIS (Pintu & Suhu)");
        Serial.println("Indikator: LED MERAH (Kedip)");
      } else if (statusAktif == 1) {
        Serial.println("Status: PINTU TERBUKA (<=25cm)");
        Serial.println("Indikator: LED KUNING (Kedip)");
      } else if (statusAktif == 2) {
        if (suhuTerakhir < BATAS_SUHU_MIN_C) {
          Serial.println("Status: SUHU RENDAH (<22C)");
        } else {
          Serial.println("Status: SUHU TINGGI (>26C)");
        }
        Serial.println("Indikator: LED KUNING (Diam)");
      } else {
        Serial.println("Status: AMAN (22-26C, >25cm)");
        Serial.println("Indikator: LED HIJAU");
      }
      Serial.println("---");
    }
  }

  updateBuzzerNonBlocking(now);
  updateLedNonBlocking(now);
}
