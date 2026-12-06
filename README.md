# ESP32-S3 Pac-Man Arcade Game

A classic-inspired Pac-Man game built with an ESP32-S3 and an ILI9341 TFT display. The project is designed and tested in Wokwi.

## Features

- Four-button directional control
- Animated Pac-Man character
- Four coloured ghosts
- Ghost chase and scatter behaviour
- Power pellets and frightened mode
- Score and lives system
- Left/right tunnel movement
- Win and game-over screens

## Hardware

- ESP32-S3 DevKitC-1
- ILI9341 TFT display
- Four pushbuttons
- Jumper wires

## Button Wiring

| Direction | ESP32-S3 GPIO |
| --- | --- |
| Left | GPIO 4 |
| Right | GPIO 5 |
| Up | GPIO 6 |
| Down | GPIO 7 |

Each button connects between its GPIO pin and GND. The sketch uses `INPUT_PULLUP`.

## ILI9341 Wiring

| ILI9341 pin | ESP32-S3 connection |
| --- | --- |
| VCC | 3V3 |
| GND | GND |
| CS | GPIO 10 |
| DC | GPIO 9 |
| RST | GPIO 14 |
| MOSI | GPIO 11 |
| SCK | GPIO 12 |
| MISO | GPIO 13 |
| LED | 3V3 |

## Required Arduino Libraries

Install these libraries using the Arduino Library Manager:

- Adafruit GFX Library
- Adafruit ILI9341

The Wokwi project uses the same library names in `libraries.txt`.

## Project Files

```text
ESP32-Pacman-Game/
├── sketch.ino
├── diagram.json
├── libraries.txt
├── CHAT_HISTORY.md
└── README.md
```

- `sketch.ino` — Arduino game source code
- `diagram.json` — Wokwi circuit and wiring
- `libraries.txt` — Required libraries
- `CHAT_HISTORY.md` — Project development notes

## Run in Wokwi

1. Open the project in Wokwi.
2. Check that `diagram.json` contains the ESP32-S3, ILI9341 display and four buttons.
3. Check that `libraries.txt` lists the two required libraries.
4. Start the simulation.
5. Press any directional button to start the game.

## Notes

This is a custom, classic-inspired Pac-Man implementation. The maze and ghost behaviour are simplified and are not an exact reproduction of the original arcade game.

## Author

Mainak
