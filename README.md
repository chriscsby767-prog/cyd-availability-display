<p align="center">
  <img src="https://readme-typing-svg.demolab.com?font=Fira+Code&weight=700&size=30&pause=1200&color=38BDF8&center=true&vCenter=true&width=640&lines=CYD+Availability+Display;ESP32-2432S028R+Desk+Status" alt="CYD Availability Display" />
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Hardware-ESP32--2432S028R-0284C7?style=for-the-badge" alt="ESP32-2432S028R" />
  <img src="https://img.shields.io/badge/ESP32_Core-3.3.13-00979D?style=for-the-badge" alt="ESP32 Core 3.3.13" />
  <img src="https://img.shields.io/badge/Board-ESP32_Dev_Module-334155?style=for-the-badge" alt="ESP32 Dev Module" />
</p>

A dedicated, zero-friction desk presence sign for the **ESP32-2432S028R** (CYD, USB-C / CH340). Chat statuses get missed, buried, or stale—this keeps **Available**, **Busy**, and **In a Meeting** visible at a glance in portrait (`240×320`) with one tap to switch and no software or account overhead.

## 🎯 Why This Exists

- 👀 **Glanceable room-level signal:** Anyone approaching the desk knows your interruptibility immediately without waiting on a chat client or asking first.
- 👆 **Context-switch free control:** Tap anywhere on the active screen to open the menu, then tap a full pill to flip state—no alt-tabbing out of work or unlocking a phone.
- 🔒 **Self-contained & local:** Runs directly on ESP32 firmware with zero cloud polling, subscriptions, or external dashboards required to stay readable.

## ⚙️ What It Does

- 🎨 **Full-screen status states:** High-contrast **Available** (`0x0C86`), **Busy** (`0x0359`), and two-line **In a Meeting** (`0xC8C2`) views with `FreeSansBold24pt7b` typography.
- 💊 **Full-pill touch targets:** Tapping anywhere on a status pill in the menu switches state and draws a double white active border on the selected mode.
- ↩️ **Tap-to-menu navigation:** Tapping anywhere on an active status screen opens the menu (`drawMenuScreen()`).
- ⏱️ **Debounce & lockouts:** Ignores rapid re-triggers (`220 ms` touch debounce plus `250 ms` / `450 ms` transition lockouts) so a single tap doesn't bounce through screens.
- 🔌 **Separate touch SPI bus:** Runs `XPT2046_Touchscreen` on a dedicated `SPIClass(VSPI)` bus (`setRotation(0)`) alongside `TFT_eSPI`.

## 🖥️ Screens

| Menu | Available | Busy | In a Meeting |
| :---: | :---: | :---: | :---: |
| <img src="menu.png" height="213" alt="Menu screen" /> | <img src="available.png" height="213" alt="Available screen" /> | <img src="busy.png" height="213" alt="Busy screen" /> | <img src="meeting.png" height="213" alt="In a Meeting screen" /> |

## 🛠️ Setup & Flashing

1. Install **Arduino IDE 2.x** and the **ESP32 Arduino core `3.3.13`** (avoids SPI/host regressions seen in newer cores).
2. Install **TFT_eSPI** and **XPT2046_Touchscreen** via the Library Manager.
3. Configure `TFT_eSPI` for your CYD `240×320` panel and portrait rotation (`0`).
4. Open `cyd_status_display.ino`, select **ESP32 Dev Module**, choose your CH340 COM port, and click **Upload**.

## 📌 Pinout (`XPT2046` & Backlight)

| Signal | GPIO | Notes |
| :--- | :---: | :--- |
| `TFT_BL` | `21` | Backlight driven `HIGH` in `setup()` |
| `XPT2046_IRQ` | `36` | Touch interrupt pin |
| `XPT2046_MOSI` | `32` | Dedicated touch SPI bus |
| `XPT2046_MISO` | `39` | Dedicated touch SPI bus |
| `XPT2046_CLK` | `25` | Dedicated touch SPI bus |
| `XPT2046_CS` | `33` | Touch chip select |

## 🧪 Touch Calibration & Troubleshooting

- **Axes inverted or swapped:** Check `tft.setRotation(0)` and `ts.setRotation(0)` match, then adjust `TS_MIN_X`, `TS_MAX_X`, `TS_MIN_Y`, and `TS_MAX_Y` in `cyd_status_display.ino`.
- **Double-taps on transition:** Increase `screenLockUntil` offsets (`250` on menu entry, `450` on status return) if your resistive panel chatters.
- **Blank/dim screen:** Verify `TFT_BL` (`GPIO 21`) is held high and your `TFT_eSPI` `User_Setup.h` matches the panel driver on your board revision.

## 📁 Repository Layout

```text
cyd-availability-display/
├── cyd_status_display.ino
├── menu.png
├── available.png
├── busy.png
├── meeting.png
└── README.md
