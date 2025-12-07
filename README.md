# SDL2 Pomodoro Timer

A simple Pomodoro timer built with C++ and SDL2. Supports setting minutes and seconds, pausing, and basic keyboard controls.

## Features

- Countdown timer in `MM:SS` format
- Pause/resume with `P`
- Command-line arguments:
  - `-m <minutes>` — set minutes (default 25)
  - `-s <seconds>` — set seconds (default 0)
  - `-h` or `--help` — display this help message

## Controls

- `P` — pause/resume
- `ESC` — exit the timer

## Requirements

- C++17 or newer
- SDL2
- SDL2_ttf

## Build with CMake

```bash
mkdir build
cd build
cmake ..
make
./pomo -m 10 -s 0

