# Paddle Rally

An original two-player paddle-and-ball arcade game written in C++17. No third-party libraries required. Runs in a modern terminal on Windows, Linux, or macOS.

## Build
With GCC or MinGW:
```sh
g++ -std=c++17 -O2 -Wall -Wextra main.cpp -o paddle-rally
```
On Windows, use `-o paddle-rally.exe` instead.

## Play
Run `./paddle-rally` (Windows PowerShell: `.\paddle-rally.exe`). Use a terminal at least 64 columns wide and 26 rows high.

| Key | Action |
|---|---|
| W / S | Left paddle up / down |
| I / K | Right paddle up / down |
| R | Restart |
| Q | Quit |

First player to 7 points wins. The ball speeds up on paddle hits; the impact position changes its direction. Hold movement keys or tap repeatedly.

## Test
```sh
./paddle-rally --test
```
