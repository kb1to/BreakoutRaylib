# Breakout

UPR projekt

## Použité technológie
- CMake
- Raylib

## HRA A JEJ CIEĽ
- udržať (aspoň jednu) loptičku
- pomocou loptičiek rozbiť všetky tehly

## INŠTALÁCIA
Testované iba na Linux zariadeniach

1. Nainštalovať systémové závislosti
### Ubuntu / Debian
```bash
sudo apt update
sudo apt install build-essential git cmake
sudo apt install libasound2-dev libx11-dev libxrandr-dev libxi-dev libgl1-mesa-dev libglu1-mesa-dev libxcursor-dev libxinerama-dev libwayland-dev libxkbcommon-dev
```

### Arch Linux
```bash
sudo pacman -S --needed base-devel git cmake
sudo pacman -S --needed alsa-lib libx11 libxrandr libxi mesa libxcursor libxinerama wayland libxkbcommon
```

2. Preklad s CMake

```bash
git clone https://github.com/kb1to/BreakoutRaylib 
cd BreakoutRaylib
cmake -B build
cmake --build build
```

## Poznámky k hre
- Odporúčane nastavenia su predom nastavené (dokiaľ ich použivateľ nezmení)
- Rýchlosti 1 až 3 pri paddle a loptičkách sú DEBUG rýchlosti (Na hru je ideálna rýchlosť 2)

