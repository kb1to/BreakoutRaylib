BREAKOUT (UPR projekt)
======================

Použité technológie
-------------------
- CMake
- raylib

Hra a jej cieľ
--------------
- udržať v hre aspoň jednu loptičku
- pomocou loptičiek rozbiť všetky tehly

Inštalácia a spustenie
----------------------
Testované iba na Linux zariadeniach.

1. Nainštalovať systémové závislosti

  Ubuntu/Debian:
    sudo apt update
    sudo apt install build-essential git cmake
    sudo apt install libasound2-dev libx11-dev libxrandr-dev libxi-dev libgl1-mesa-dev libglu1-mesa-dev libxcursor-dev libxinerama-dev libwayland-dev libxkbcommon-dev

  Arch Linux:
    sudo pacman -S --needed base-devel git cmake
    sudo pacman -S --needed alsa-lib libx11 libxrandr libxi mesa libxcursor libxinerama wayland libxkbcommon


2. Preklad a spustenie (CMake)

  git clone https://github.com/kb1to/BreakoutRaylib
  cd BreakoutRaylib
  cmake -B build
  cmake --build build
  ./build/Breakout

Poznámky k hre
--------------
- Odporúčané nastavenia sú vopred nastavené (dokiaľ ich používateľ nezmení).
- Rýchlosti 1 až 3 pri paddle a loptičkách sú DEBUG rýchlosti (na hranie je ideálna rýchlosť 2).