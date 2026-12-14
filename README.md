# Automatski sustav za hranjenje kućnog ljubimca

Seminarski rad iz kolegija Ugrađeni sustavi, Fakultet primijenjene matematike i informatike, Osijek, 2025.

Autorica: Mia Macan

---

## Sadržaj

- [Kako radi](#kako-radi)
- [Hardver](#hardver)
- [Pokretanje](#pokretanje)
- [Struktura repozitorija](#struktura-repozitorija)

---

## Kako radi

Kad se ljubimac približi na manje od 15 cm, servo motor na pola sekunde otvori dozator. Sljedeće hranjenje moguće je nakon 5 sekundi (kratka pauza za demonstraciju), a OLED zaslon prikazuje stanje sustava.

## Hardver

- ESP32
- ultrazvučni senzor HC-SR04
- servo motor MG996R
- OLED zaslon 128x64 (SSD1306, I2C)
- napajanje MB102
- 3D printano kućište (Onshape, Ender 3)

| Signal | ESP32 pin |
| --- | --- |
| HC-SR04 Trig | GPIO 5 |
| HC-SR04 Echo | GPIO 18 |
| Servo MG996R | GPIO 26 |
| OLED SDA / SCL | zadani I2C pinovi (na većini pločica GPIO 21 / 22) |

## Pokretanje

1. U Arduino IDE-u dodati podršku za ESP32 pločice.
2. Instalirati biblioteke `Adafruit GFX Library`, `Adafruit SSD1306` i `ESP32Servo`.
3. Otvoriti `hranilica/hranilica.ino`, odabrati pločicu i port te učitati kod.

## Struktura repozitorija

- `hranilica/hranilica.ino`: programski kod
- `seminarski_rad.pdf`: seminarski rad sa shemom i slikama kućišta
