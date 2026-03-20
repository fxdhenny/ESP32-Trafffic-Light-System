#include <Arduino.h>
#include <TM1637Display.h>

// --- KONFIGURASI PIN TRAFFIC LIGHT ---
const uint8_t ledR1 = 16, ledY1 = 4, ledG1 = 2;
const uint8_t ledR2 = 18, ledY2 = 5, ledG2 = 17;
const uint8_t ledR3 = 22, ledY3 = 21, ledG3 = 19;

// --- KONFIGURASI PIN SEVEN SEGMENT ---
#define CLK_PIN 26
#define DIO1_PIN 25 // Untuk TL1 dan TL2
#define DIO2_PIN 27 // Untuk TL3

TM1637Display display1(CLK_PIN, DIO1_PIN);
TM1637Display display2(CLK_PIN, DIO2_PIN);

// --- PENGATURAN WAKTU & STATE ---
const int waktuHijau = 5;  // 5 detik
const int waktuKuning = 2; // 2 detik

int fase = 0; 
int waktu1, waktu2, waktu3;// Variabel hitung mundur untuk masing-masing jalan
unsigned long waktuSebelumnya = 0;

// Array untuk mematikan 2 digit di Seven Segment
const uint8_t blankDigit[] = { 0x00, 0x00 };

// --- PROTOTYPE FUNGSI ---
void setLampu(uint8_t s1, uint8_t s2, uint8_t s3);
void updateLayar();
void pindahFase();

void setup() {
  Serial.begin(115200);

  // Inisialisasi Pin Output
  const uint8_t pinLampu[] = {ledR1, ledY1, ledG1, ledR2, ledY2, ledG2, ledR3, ledY3, ledG3};
  for (uint8_t p : pinLampu) {
    pinMode(p, OUTPUT);
    digitalWrite(p, LOW);
  }

  // Kecerahan Seven Segment (0 = redup, 7 = paling terang)
  display1.setBrightness(4);
  display2.setBrightness(4);
  display2.setSegments(blankDigit, 2, 2); // Matikan 2 digit kanan di layar 2 permanen

  // Kalkulasi awal waktu tunggu
  waktu1 = waktuHijau; 
  waktu2 = waktuHijau + waktuKuning; 
  waktu3 = (waktuHijau + waktuKuning) * 2; 

  setLampu(2, 0, 0); // Mulai: TL1 Hijau, sisanya Merah
  updateLayar();
}

void loop() {
  unsigned long waktuSekarang = millis();

  // Eksekusi kode di bawah ini TEPAT setiap 1 detik (1000 ms)
  if (waktuSekarang - waktuSebelumnya >= 1000) {
    waktuSebelumnya = waktuSekarang;

    // Kurangi waktu mundur
    if (waktu1 > 0) waktu1--;
    if (waktu2 > 0) waktu2--;
    if (waktu3 > 0) waktu3--;

    // Cek apakah ada timer yang habis untuk pindah fase
    if ((fase == 0 || fase == 1) && waktu1 == 0) pindahFase();
    else if ((fase == 2 || fase == 3) && waktu2 == 0) pindahFase();
    else if ((fase == 4 || fase == 5) && waktu3 == 0) pindahFase();

    updateLayar();
  }
}

// Fungsi pengatur lampu terpusat (0=Merah, 1=Kuning, 2=Hijau)
void setLampu(uint8_t s1, uint8_t s2, uint8_t s3) {
  digitalWrite(ledR1, (s1 == 0)); digitalWrite(ledY1, (s1 == 1)); digitalWrite(ledG1, (s1 == 2));
  digitalWrite(ledR2, (s2 == 0)); digitalWrite(ledY2, (s2 == 1)); digitalWrite(ledG2, (s2 == 2));
  digitalWrite(ledR3, (s3 == 0)); digitalWrite(ledY3, (s3 == 1)); digitalWrite(ledG3, (s3 == 2));
}

// Fungsi perpindahan logika state machine
void pindahFase() {
  fase++;
  if (fase > 5) fase = 0; // Reset ke awal

  switch (fase) {
    case 1: // TL1 Kuning
      setLampu(1, 0, 0);
      waktu1 = waktuKuning; 
      break;
    case 2: // TL2 Hijau
      setLampu(0, 2, 0);
      waktu2 = waktuHijau; 
      waktu1 = (waktuHijau + waktuKuning) * 2; // Tunggu TL2 dan TL3 selesai
      break;
    case 3: // TL2 Kuning
      setLampu(0, 1, 0);
      waktu2 = waktuKuning;
      break;
    case 4: // TL3 Hijau
      setLampu(0, 0, 2);
      waktu3 = waktuHijau;
      waktu2 = (waktuHijau + waktuKuning) * 2; // Tunggu TL3 dan TL1 selesai
      break;
    case 5: // TL3 Kuning
      setLampu(0, 0, 1);
      waktu3 = waktuKuning;
      break;
    case 0: // TL1 Hijau (Kembali)
      setLampu(2, 0, 0);
      waktu1 = waktuHijau;
      waktu3 = (waktuHijau + waktuKuning) * 2; // Tunggu TL1 dan TL2 selesai
      break;
  }
}

// Fungsi untuk mencetak angka ke modul Seven Segment
void updateLayar() {
  // TL1 (Display 1, Kiri)
  if (fase == 1) display1.setSegments(blankDigit, 2, 0); // Matikan saat Kuning
  else display1.showNumberDec(waktu1, true, 2, 0);           // true = tampilkan angka 0 di depan

  // TL2 (Display 1, Kanan)
  if (fase == 3) display1.setSegments(blankDigit, 2, 2); 
  else display1.showNumberDec(waktu2, true, 2, 2);

  // TL3 (Display 2, Kiri)
  if (fase == 5) display2.setSegments(blankDigit, 2, 0); 
  else display2.showNumberDec(waktu3, true, 2, 0);
}