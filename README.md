<p align="center">
  <img src="https://readme-typing-svg.demolab.com?font=Fira+Code&weight=700&size=28&pause=1200&color=38BDF8&center=true&vCenter=true&width=620&lines=CYD+Availability+Display;ESP32-2432S028R+Desk+Status" alt="CYD Availability Display" />
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Hardware-ESP32--2432S028R-0284C7?style=for-the-badge" alt="ESP32-2432S028R" />
  <img src="https://img.shields.io/badge/ESP32_Core-3.3.13-00979D?style=for-the-badge" alt="ESP32 Core 3.3.13" />
  <img src="https://img.shields.io/badge/Board-ESP32_Dev_Module-334155?style=for-the-badge" alt="ESP32 Dev Module" />
</p>

Portrait-mode (`240x320`) touchscreen desk status display for the **ESP32-2432S028R** (CYD, USB-C / CH340) with three states: **Available**, **Busy**, and **In a Meeting**.

- Tap any full pill on the menu to switch status and return to the status view.
- Tap anywhere on an active status screen to open the menu.

## Screens

<p align="center">
  <img src="menu.png" width="180" alt="Menu screen" />
  <img src="available.png" width="180" alt="Available screen" />
  <img src="busy.png" width="180" alt="Busy screen" />
  <img src="meeting.png" width="180" alt="In a Meeting screen" />
</p>

## Setup & Gotchas

- **IDE:** Arduino IDE 2.x on Windows 11
- **ESP32 Core:** `esp32` **3.3.13** (avoids SPI host/core mismatches in newer releases)
- **Board:** `ESP32 Dev Module`
- **Libraries:** `TFT_eSPI` (configured for CYD pins, including `SPI3_HOST` / touch SPI setup) and `XPT2046_Touchscreen`
- **Touch calibration:** Adjust `TS_MIN_X`, `TS_MAX_X`, `TS_MIN_Y`, and `TS_MAX_Y` in `cyd_status_display.ino` if your panel's edges feel offset.
