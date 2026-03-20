# ESP32-Trafffic-Light-System

Berikut merupakan simulasi lampu lalu lintas sebuah pertigaan berbasis ESP32 yang mengintegrasikan logika State Machine (dengan switch-case pada kode program) dan seven-segment sebagai timer count-down dengan modul TM1637 Seven-Segment.

## Fitur
1. Non-Blocking Multitasking. Alih-alih menggunakakn delay() yang menghentikan eksekusi program selama jeda waktu tertentu sehingga semua kode program terhenti selama delay berlangsung, di sini saya menggunakan millis() yang dapat mengambil interval jeda waktu dari selisih waktu sekarang dan waktu sebelumnya sehingga didapatkan nilai waktu yang diinginkan tanpa menghentikan proses kode keseluruhan.
2. Integrated State Machine. Daripada menggunakan if-else yang bertumpuk dan rentan terhadap kesalahan logika, di sini saya berusaha mencegah konflik sinyal pada kesembilan lampu menggunakan switch-case sehingga meminimalisir kesalahan logika teknis yang dapat menyebabkan error / konflik di antara kesembilan lampu tersebut.
3. Embedded Optimization. Di sini juga digunakan tipe data uint8_t dan uint16_t yang hanya memakan ruang sebesar 1 byte (8 bit) dan 2 byte (16 bit) daripada menggunakan tipe data int yang menggunakan memori sebesar 4 byte (32 bit) sehingga lebih penggunaan RAM pada ESP-32 lebih optimal dan efisien. Dengan alasan yang sama, saya menggunakan static const supaya tidak membebani RAM karena data disimpan dalam memori Flash (R0M).

## Hardware Components
1. Microcontroller: ESP32 DevKit V1
2. Displays: 2 buah TM1637 4-Digit Seven Segment (6 digits used)
3. Indicators: 3 buah modul Traffic Light atau dapat menggunakan 9 buah LED (Red, Yellow, Green) dengan resistor 220 Ohm
4. Breadboard
5. Jumper Wires

## Wiring
Traffic Light 1 >> 16, 4, 2   >> R1, Y1, G1
Traffic Light 2 >> 18, 5, 17  >> R2, Y2, G2
Traffic Light 3 >> 22, 21, 19	>> R3, Y3, G3
7-Segment DIO 1	>> 25	        >> Data Pin for TL 1 & 2
7-Segment DIO 2	>> 27	        >> Data Pin for TL 3
7-Segment CLK	  >> 26	(Shared Clock Pin)
