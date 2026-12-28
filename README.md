# SlusniModul - a robot that listens

A hearing module (ESP32-S3 and two INMP441 microphones) mounted on a TurtleBot3.
The goal is to estimate the direction of a sound on the board, combine directions
measured from several robot positions in ROS2, and drive to the sound source with Nav2.

Project for the Mobile Robotics course, winter semester 2026/27.

## Hardware

- TurtleBot3 (ROS2 Humble)
- Soldered NULA DeepSleep ESP32-S3 (8 MB flash, 8 MB octal PSRAM)
- 2x INMP441 I2S microphone

## Repository structure

| Path | Content |
|---|---|
| `ESP/firmware/hello_psram` | First board test: chip info and PSRAM check |
| `docs/dnevnik.md` | Work log (in Croatian) |

## Running the board test

Requires ESP-IDF 5.5. Load the ESP-IDF environment, connect the board over USB and run:

```bash
cd ESP/firmware/hello_psram
idf.py set-target esp32s3
idf.py -p <PORT> flash monitor
```

On macOS, find the port with `ls /dev/cu.*`. Exit the monitor with `Ctrl+]`.

Expected output: 8 MB flash, 8.0 MB PSRAM and `PSRAM test 4 MB: OK`.
