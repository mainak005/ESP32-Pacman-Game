# ESP32-S3 Pac-Man Project — Chat History

## Project overview

The project is a Pac-Man-style arcade game running on an ESP32-S3 DevKitC-1 with an ILI9341 TFT display in Wokwi. The display is 320 × 240 in landscape orientation. The game is controlled by four physical pushbuttons.

## Hardware and wiring

### ILI9341 TFT

| TFT pin | ESP32-S3 connection |
|---|---:|
| VCC | 3V3 |
| GND | GND |
| CS | GPIO 10 |
| DC | GPIO 9 |
| RST | GPIO 14 |
| MOSI | GPIO 11 |
| SCK | GPIO 12 |
| MISO | GPIO 13 |
| LED | 3V3 |

The sketch initializes SPI with:

```cpp
SPI.begin(TFT_SCK, TFT_MISO, TFT_MOSI, TFT_CS);
tft.begin(40000000);
tft.setRotation(1);
```

### Direction buttons

All buttons use `INPUT_PULLUP`. Connect one terminal of each button to its GPIO and the other terminal to GND.

| Button | ESP32-S3 GPIO | Action |
|---|---:|---|
| btn1 | GPIO 4 | Left |
| btn3 | GPIO 5 | Right |
| btn2 | GPIO 6 | Up |
| btn4 (added later) | GPIO 7 | Down |

The fourth button was added because the initial three-button version used simultaneous left+right presses for DOWN. The user requested a dedicated DOWN button.

### Arduino libraries

`libraries.txt`:

```text
Adafruit GFX Library
Adafruit ILI9341
```

## Development history

### 1. Initial display and game

- The project started as an ESP32 Mini OS / display experiment.
- The user clarified that the display was not a touchscreen; physical pushbuttons were used for interaction.
- A retro game direction was selected.
- Pac-Man was chosen as the game.

### 2. First Pac-Man version

The initial game included:
- A generated grid maze.
- Pac-Man controlled by buttons.
- Three randomly moving ghosts.
- Pellets, score, lives, and game-over/win conditions.
- A 10-pixel tile grid on the 320 × 240 display.

Initial button mapping:
- GPIO 4: Left
- GPIO 5: Right
- GPIO 6: Up
- Initially, Left + Right together were used for Down.

### 3. Dedicated DOWN button

The user requested a separate DOWN button. GPIO 7 was assigned:
- GPIO 4: Left
- GPIO 5: Right
- GPIO 6: Up
- GPIO 7: Down

The fourth button is wired between GPIO 7 and GND, with `INPUT_PULLUP`.

### 4. Classic Pac-Man upgrade request

The user asked to make the game realistic, then specified the original/classic style rather than a modern 3D appearance.

The planned classic-inspired features:
- Animated yellow Pac-Man with mouth facing the movement direction.
- Blue maze walls and pellets.
- Four ghosts: red, pink, cyan, and orange.
- Ghost chase/scatter behaviour.
- Power pellets and frightened ghosts.
- Ghost-eating bonus points.
- Score, lives, win and game-over screens.

### 5. Display glitches

The user shared a screenshot showing sprite trails/glitching.

Diagnosis:
- The rendering code was restoring and drawing actor tiles inconsistently.
- Characters were being redrawn over old sprites without a reliable background restoration strategy.
- Pac-Man's own mouth animation could also leave visual artefacts.

The recommended correction was to track the previous positions of Pac-Man and ghosts, restore the previous tiles, restore the current tiles, and then draw the characters once.

### 6. Invisible wall at the screen edge

The user reported an invisible wall at the screen edge.

Diagnosis:
- The original maze generation marked the entire outer boundary as walls.
- A horizontal tunnel opening was added at maze row 10.
- Player and ghost movement were updated to wrap from the left edge to the right edge and vice versa.
- Ghost pathfinding was also updated to account for tunnel wrapping.

## Latest game-code version

The latest complete replacement `sketch.ino` was provided in the conversation immediately before this file was created. It includes:

- ESP32-S3 and ILI9341 configuration using the pin map above.
- Four independent directional buttons.
- A custom 32 × 22 maze with a left/right tunnel at row 10.
- Pellets and four power pellets.
- Pac-Man directional mouth animation.
- Four coloured ghosts.
- Simplified chase/scatter targeting and grid-distance pathfinding.
- Frightened mode after collecting a power pellet.
- Ghost-eating score bonuses.
- Three lives, score, win and game-over screens.
- Previous actor position tracking for incremental rendering.

Important: the latest implementation is classic-inspired, not a bit-perfect recreation of the original arcade game. The maze is custom and the ghost AI is simplified.

## Current testing checklist

1. Confirm the display initializes and shows the start screen.
2. Confirm all four buttons work independently.
3. Confirm Pac-Man turns and his mouth faces the direction of travel.
4. Confirm Pac-Man can cross the tunnel at row 10 in both directions.
5. Confirm ghosts can also use the tunnel.
6. Check that Pac-Man and ghosts do not leave trails.
7. Collect a small pellet and verify the score increases.
8. Collect a power pellet and verify ghosts become frightened.
9. Check ghost collision, life loss, and respawn.
10. Check win/game-over screens and restart behaviour.

## Known limitations / things to verify

- The maze is a custom compact maze, not the original arcade maze.
- Ghost personalities and pathfinding are simplified approximations.
- The latest code should be compiled and tested in Wokwi. If glitches remain, inspect the exact current `sketch.ino` and revise the rendering architecture rather than stacking old patches on top.
- The rendering implementation tracks previous positions and restores tiles; overlapping actors and rapid state changes should be tested carefully.
- The tunnel is intended to open only at row 10. Other edge positions should remain blocked.

## Project files

Recommended Wokwi project files:

```text
Pac-Man/
├── sketch.ino
├── diagram.json
└── libraries.txt
```

Keep the existing TFT wiring and button wiring unless the Wokwi diagram is changed intentionally.
