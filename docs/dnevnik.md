# Dnevnik rada

## 12. 10. 2026. - plan projekta

Napravljen je plan projekta: slušni modul na TurtleBotu3 određuje smjer zvuka, a robot
spaja smjerove izmjerene s više mjesta i vozi do izvora.

Dogovoreni pinovi na ploči NULA DeepSleep ESP32-S3:

| Signal | Pin |
|---|---|
| I2S SCK | IO4 |
| I2S WS | IO5 |
| I2S SD (zajednički za oba mikrofona) | IO6 |
| I2C za INA219 (Qwiic konektor) | IO8 / IO9 |

Jedan mikrofon ima L/R na GND, a drugi na 3V3, pa svaki šalje svoj kanal po istoj liniji.
Izbjegavam IO0, IO19/IO20 (USB) i RX0/TX0.

## 8. 11. 2026. - prvi program na ESP32

Prvi put je spojena ploča i napisan je program `hello_psram` (ESP-IDF 5.5.6). Ispisuje podatke
o čipu i provjerava PSRAM tako da upiše i pročita 4 MB.

Važne postavke u `sdkconfig.defaults`:

- `CONFIG_SPIRAM_MODE_OCT=y`: modul N8R8 ima octal PSRAM, pa tu treba octal način rada
- octal PSRAM zauzima GPIO35, GPIO36 i GPIO37, pa se ne smiju koristiti
- flash je postavljen na 8 MB

Rezultat: program je ispisao 8 MB flasha, 8 MB PSRAM-a i `PSRAM test 4 MB: OK`, pa ploča i postavke rade.

## 28. 12. 2026. - sređivanje repozitorija

Stanje: ništa još nije zalemljeno. TurtleBot3 Burger i ostala oprema su kod mene doma. Kasnim za
početnim planom, a rok predaje je 20. 1. 2027. Na projektu radim sam.

- dodani su `.gitignore`, README i ovaj dnevnik
- komentari i ispisi u `hello_psram` prevedeni su na engleski jer kod mora biti na engleskom

## Korištenje AI alata

| Datum | Alat | Za što je korišten |
|---|---|---|
| 12. 10. 2026. | Claude Opus 5.5 | Plan projekta, izrađen zajedno s AI alatom |
| 8. 11. 2026. | Claude Opus 5.5 | Prva verzija programa `hello_psram`, izrađena zajedno s AI alatom |
| 28. 12. 2026. | Claude Code (Claude Opus 5.6) | `.gitignore`, README, nacrt dnevnika, prijevod komentara i ispisa u `hello_psram` |
