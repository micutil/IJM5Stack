# <picture><source media="(prefers-color-scheme: dark)" srcset="../images/ijm5stack-logo-white-512.png"><img alt="IJM5Stack" src="../images/ijm5stack-logo-512.png" height="60"></picture>

🌐 [日本語 (../README.md)](../README.md) / [日本語 HTML](../README.html) | **English**

An unofficial community port and extended **IchigoJam BASIC 1.4 (MIT License edition) compatible firmware** for M5Stack ESP32 / RISC-V devices and generic ESP32 boards.

> [!TIP]
> **🚀 Web Installer (Flash directly from your browser)**: [https://micutil.github.io/IJM5Stack/?lang=en](https://micutil.github.io/IJM5Stack/?lang=en)  
> (Use Google Chrome or Microsoft Edge to flash your USB-connected M5Stack / ESP32 directly without installing any tools.)

In addition to the standard IchigoJam BASIC command set, this firmware includes **[MicJack](https://github.com/micutil/MicJack)** — an enhanced evolution of [MixJuice](http://mixjuice.shizentai.jp/). Without any external Wi-Fi module, you can use Wi-Fi, HTTP / HTTPS, UDP, NTP clock sync, SPIFFS / microSD program storage, a smartphone Web Keyboard, BLE keyboard pairing, Tello drone control, and the **16-color graphics & sprite extension `GraphicJack (GJ)`** right out of the box.

<img src="../images/IJM5Atom.jpg" alt="IJM5Stack demo (M5Atom Lite + external 2.4-inch SPI LCD + CardKB)" width="380">

## 📚 Documentation (Markdown / HTML)
- **Sample Programs**: [SAMPLES.md](SAMPLES.md) / [SAMPLES.html](SAMPLES.html)
- **MicJack Command Reference (`IJM5Stack` Support Matrix)**: [MJRefer.md](MJRefer.md) / [MJRefer.html](MJRefer.html) ([日本語版](../MJRefer.md))
- **Virtual Pad (`GJ PAD`) & Screen Layout Guide**: [GJPadGuide.md](GJPadGuide.md) / [GJPadGuide.html](GJPadGuide.html) ([日本語版](../GJPadGuide.md))
- **Web Keyboard & Wi-Fi Setup Guide (QR / `APL` / `APC` / `SVR`)**: [WEBKBD_GUIDE.md](WEBKBD_GUIDE.md) / [HTML](../docs/webkbd-guide-en.html) ([日本語版](../WEBKBD_GUIDE.md))
- **IchigoJam-T Adapter PCBs (Gerbers & Schematics — 12 Boards)**: [docs/pcb/index.html](../docs/pcb/index.html)
  - M5Stamp / M5Atom: [Stamp C3U](../docs/pcb/stamp_c3u/index.html) / [Stamp S3](../docs/pcb/stamp_s3/index.html) / [Stamp Pico](../docs/pcb/stamp_pico/index.html) / [Atom Lite/Matrix](../docs/pcb/atom_lite/index.html) / [AtomS3](../docs/pcb/atoms3/index.html)
  - M5Stack / M5Stick: [M5Stack Core](../docs/pcb/m5stack_core/index.html) / [M5StickC Plus/Plus2](../docs/pcb/stickc_plus/index.html) / [M5StickS3](../docs/pcb/stick_s3/index.html)
  - Generic ESP32 Modules: [ESP32-C3 SuperMini](../docs/pcb/esp32c3_supermini/index.html) / [Seeed XIAO ESP32C3](../docs/pcb/xiao_esp32c3/index.html) / [ESP32 DevKitC (30P)](../docs/pcb/esp32_devkitc_30p/index.html) / [ESP32-S3-DevKitC-1 (44P)](../docs/pcb/esp32s3_devkitc_44p/index.html)
- **External SPI LCD Adapter PCBs (2 Boards)**: [28P DIP Universal Base (`ext_lcd_base`)](../docs/pcb/ext_lcd_base/index.html) / [M5Atom Dedicated (`atom_ext_lcd`)](../docs/pcb/atom_ext_lcd/index.html)
- **HTML Version of this README**: [README.html](README.html)

## 📁 Directory Structure
- `IchigoJam_BASIC/`: IchigoJam BASIC 1.4 C99 core (from [IchigoJam/ichigojam-firm](https://github.com/IchigoJam/ichigojam-firm))
- `console/`: Shared console headers
- `ijm5stack/`: Unified Arduino / PlatformIO firmware (`src/board_config.h` handles per-board pinouts)
- `docs/`: Web Installer (`index.html`), merged firmware binaries (`firmware/`), sample programs (`samples/`), and adapter PCBs (`pcb/`)

> [!CAUTION]
> **⚠️ IMPORTANT (Hardware Safety): All GPIOs and external connections are 3.3V ONLY (NO 5V INPUT!)**  
> Unlike some pins on the original IchigoJam (LPC1114), **ESP32 / ESP32-S3 / ESP32-C3 GPIOs are NOT 5V-tolerant**. Applying more than **3.6V (such as 5V)** to `OUT` / `IN` / `ANA` / `I2C` / `UART` / `SPI` will permanently damage the IC.
> 1. **Grove port power (5V) vs signal (3.3V)**: M5Stack Grove red wire (VCC) is **5V**, while signal wires (white/yellow) are **3.3V**. Official M5Stack Units are safe, but connecting **5V-only third-party sensors** directly will feed 5V into signal pins and damage the board.
> 2. **Never connect 5V devices directly**: Do not connect Arduino Uno (5V), 5V USB-UART adapters, 5V relays, or 5V PS/2 keyboards directly to `IN` / `RX` (use **3.3V** or a logic level shifter / voltage divider).
> 3. **Analog Input (`ANA()`)**: Max **3.3V**.
> 4. **External ILI9341 LCD / I2C EEPROM**: Connect `VCC` / `LED` / signal lines to **`3.3V`** (unless using an onboard 5V regulator via `J1`).

## 📌 Supported Boards & Pin Mapping

"Original IchigoJam-T Pin" refers to the LPC1114FN28 / CN4, CN3, CN5 headers.

### <img src="../images/core-color-128.png" height="24" align="absmiddle" alt=""> 1. M5Stack Core / Core2 / CoreS3 — [Adapter PCB (Core)](../docs/pcb/m5stack_core/index.html)
| Function | Original IchigoJam-T | M5Stack Core (`core`) | M5Stack Core2 (`core2`) | M5Stack CoreS3 (`cores3`) |
| :--- | :--- | :--- | :--- | :--- |
| Console / LCD | `VIDEO1/2`, `TXD,RXD` | **USB-UART** / **2.0" LCD (320×240)** | **USB-UART** / **2.0" LCD (320×240)** | **USB-C (CDC)** / **2.0" LCD (320×240)** |
| `LED n` / `WS.LED` | `LED` (Pin 14) | **Virtual LED** (top-right LCD) | **Virtual LED** (top-right LCD) | **Virtual LED** (top-right LCD) |
| `BTN()` | `BTN` (Pin 13) | **GPIO 39** (BtnA) | **Touch BtnA** (`M5.BtnA`) | **Touch BtnA** (`M5.BtnA`) |
| `OUT1`–`OUT6` / `PWM` | `OUT1..4`, `OUT5..6` | **G2, G5, G13, G26, G16, G17** | **G26, G25, G27, G19, G13, G14** | **G2, G1, G8, G9, G17, G18** |
| `IN1`–`IN4` | `IN1..4` | **G38(BtnB), G37(BtnC), G35, G36** | **Touch BtnB, BtnC, G35, G36** | **Touch BtnB, BtnC, G8, G9** |
| `ANA(n)` | `IN2, IN3, BTN`, etc. | **G35, G36, G35, G36, G26, G2** | **G35, G36, G35, G36, G26, G25** | **G1, G2, G8, G9, G5, G6** |
| `I2CR` / `I2CW` | `SDA`, `SCL` | **SDA=G21, SCL=G22** (Port A) | **SDA=G32, SCL=G33** (Port A) | **SDA=G2, SCL=G1** (Port A) |
| External `UART` | `TXD`, `RXD` | **TX=G17, RX=G16** | **TX=G14, RX=G13** (Port C) | **TX=G17, RX=G18** (Port C) |
| `BEEP` / `PLAY` | `SND` (Pin 25) | **GPIO 25** (`M5.Speaker` / PWM) | **NS4168 I2S** (`M5.Speaker`) | **AW88298 I2S** (`M5.Speaker`) |

### <img src="../images/stick-color-128.png" height="24" align="absmiddle" alt=""> 2. M5StickC Plus / Plus2 / M5StickS3 — PCBs: [Plus/Plus2](../docs/pcb/stickc_plus/index.html) / [StickS3](../docs/pcb/stick_s3/index.html)
| Function | Original IchigoJam-T | M5StickC Plus | M5StickC Plus2 | M5StickS3 |
| :--- | :--- | :--- | :--- | :--- |
| Console / LCD | `VIDEO1/2`, `TXD/RXD` | **USB-UART** / **1.14" LCD (240×135)** | **USB-UART** / **1.14" LCD (240×135)** | **USB-C (CDC)** / **1.14" IPS (240×135)** |
| `LED n` | `LED` | **GPIO 10** (Red LED, Active LOW) | **Virtual LED** (top-right LCD) | **Virtual LED** (top-right LCD) |
| `BTN()` | `BTN` | **GPIO 37** (BtnA) | **GPIO 37** (BtnA) | **GPIO 11** (KEY1) |
| `OUT1`–`OUT6` | `OUT1..6` | **G0, G26, G25, G32, G33, G36** | **G0, G26, G25, G32, G33, G36** | **G1, G2, G3, G4, G5, G6** |
| `IN1`–`IN4` | `IN1..4` | **G39(BtnB), G36, G32, G33** | **G39(BtnB), G36, G32, G33** | **G7, G8, G9, G10** |
| `I2CR` / `I2CW` | `SDA`, `SCL` | **SDA=G32, SCL=G33** (Grove) | **SDA=G32, SCL=G33** (Grove) | **SDA=G9, SCL=G10** (Grove) |
| `BEEP` / `PLAY` | `SND` | **GPIO 2** (Built-in buzzer) | **GPIO 2** (Built-in buzzer) | **ES8311 + AW8737** (`M5.Speaker`) |

### <img src="../images/atom-color-128.png" height="24" align="absmiddle" alt=""> 3. M5Atom Lite / Matrix / Echo & 4. M5AtomS3 — PCBs: [Atom Lite](../docs/pcb/atom_lite/index.html) / [AtomS3](../docs/pcb/atoms3/index.html)
- **M5Atom Lite / Matrix**: USB-C (`115200bps`), `LED`=GPIO 27 (SK6812), `BTN()`=GPIO 39, `OUT1..6`=G22, G19, G23, G33, G21, G25, `IN1..4`=G26, G32, G33, G25, `I2C`=G26/G32, `SND`=G23.
- **M5Atom Echo**: `OUT1..6`=G26, G32, G21, G25, G21, G25 (I2S protected), `SND`=Built-in I2S Speaker.
- **M5AtomS3**: USB-C (CDC) / **0.85" LCD (128×128)**, Virtual LED, `BTN()`=GPIO 41, `OUT1..6`=G5, G6, G7, G8, G38, G39, `IN1..4`=G1, G2, G8, G38, `I2C`=G2/G1, `SND`=G7.

### <img src="../images/stamp-color-128.png" height="24" align="absmiddle" alt=""> 5–7. M5Stamp Pico / C3U / S3 & <img src="../images/cardputer-color-128.png" height="24" align="absmiddle" alt=""> 8–9. M5Cardputer / Adv & 10. Generic ESP32 / C3 / S3
- Full pinout tables for M5Stamp (`Pico`, `C3U`, `S3/S3A`), `M5Cardputer` / `Adv`, and Generic `ESP32` / `ESP32-C3` / `ESP32-S3` are available in the Japanese [README.md](../README.md) and per-board PCB pages under [docs/pcb/index.html](../docs/pcb/index.html).

## 🖥️ LCD Display Mode (`?"MJ DISP ..."`)
On LCD-equipped boards, switch font and zoom with `?"MJ DISP n"` (`?"MJ DISP"` returns current mode):
- `?"MJ DISP 0"`: Built-in `Font0` + fit-to-screen
- `?"MJ DISP 1"`: 8×8 dot font + fit-to-screen
- `?"MJ DISP 2"` (Default): 8×8 dot font + integer zoom (1x / max integer fit) with cursor tracking
- `?"MJ DISP 3"`: 8×8 dot font + 2x (16×16px) cursor-tracking zoom

## 🔊 Sound & Volume (`BEEP` / `PLAY` / `TEMPO` / `?"MJ VOL"`)
- Built-in speaker/buzzer boards (`Core`, `Core2`, `CoreS3`, `StickC Plus/Plus2`, `StickS3`, `Atom Echo`, `Cardputer/Adv`) work without extra wiring.
- For other boards, connect a passive piezo buzzer between the `SND` pin and `GND` (use a 100–220Ω resistor or amp for 8Ω speakers).
- Adjust volume (`0–100`, default `13`, saved to NVS) with `?"MJ VOL <0..100>"`.

## 💾 Program Storage (`SAVE` / `LOAD` / SPIFFS / microSD)
- **Internal NVS (`SAVE 0–19` / `LOAD 0–19`)**: Stores up to **20 slots (0–19)** persistently (`FILES` to list). In `4K` mode (`-DIJ_4K_MODE=1`), slots 0–19 are stored in SPIFFS (`/slots/slot0.bin`–).
- **SPIFFS (`?"MJ SAVE <name>"` / `?"MJ LOAD <name>"`)**: Store hundreds of programs in internal Flash (~896 KB under `huge_app`). List with `?"MJ FILES"`, delete with `?"MJ DELETE <name>"`.
- **microSD (`?"MJ SDSAVE"` / `?"MJ SDLOAD"`)**: Supported on `M5Stack Core / Core2 / CoreS3 / M5Cardputer / M5Cardputer-Adv` (FAT32). Initialize with `?"MJ SDINIT"`, list with `?"MJ SDDIR"`.

## 📺 External SPI Color LCD (`ILI9341` / `ST7796` / `ILI9488`) & Touch (`XPT2046`)
Use the `*_ili9341` firmware variants (`-DIJ_EXT_ILI9341=1`) to drive external 4-wire SPI LCDs (`ILI9341` 320×240, `ST7796` 480×320, `ILI9488` 480×320, `ST7789` 240×320):
```basic
?"MJ EXTLCD 1"                ' Switch driver (0:ILI9341, 1:ST7796, 2:ILI9488, 3:ST7789, 4:ST7789 Inv, 5:ST7796 Inv)
?"MJ EXTLCDPIN OUT"           ' Use OUT1..OUT5 for 28P DIP Universal Base PCB (STD for board default)
?"MJ TOUCHPIN 14 27 19 13"    ' Configure XPT2046 touch pins (<cs> <irq> <miso> [sd_cs] | OFF)
?"MJ TOUCHCAL"                ' Run 4-point touch calibration (saved to NVS)
?"MJ ROT 1"                   ' Rotate LCD (0..3 in 90-degree steps)
```
Touch coordinates are readable directly from BASIC via `ANA(10)` (pressed 0/1), `ANA(11)` (X px), `ANA(12)` (Y px), `ANA(13)` (col 0..31), and `ANA(14)` (row 0..23).

## ⌨️ Keyboards & Text Input
1. **Built-in Keyboard**: `M5Cardputer` / `M5Cardputer-Adv`.
2. **USB Serial (`115200 bps`)**: Use IJUtilities or any serial terminal.
3. **Bluetooth (BLE) Keyboard (`?"BJ SCAN"` / `?"BJ CONN 0"` / `?"BJ JIS"` / `?"BJ US"`)**: Supports BLE HOGP keyboards (Bluetooth 4.0+ BLE; Classic-only BT 3.0 is not supported). Auto-reconnects on boot.
4. **M5Stack CardKB (I2C `0x5F`) & FACES / JoyC**: Plug into Grove Port.A / HAT; auto-detected on boot.
5. **Smartphone / PC Web Keyboard (`BtnA` 1.5s long-press or `?"MJ SVR"`)**: Starts a SoftAP (`IJM5Stack`) + QR code for full-dot screen mirroring and virtual keyboard (`/ijkbl.html`) in any browser (`http://micjack.local/` or `192.168.4.1`).
6. **Power-On Auto-Run (`@ARUN` / Button Boot)**: Hold `BtnA` on boot to run `SAVE 0` (`LRUN 0`), or start line 10 with `10 @ARUN` (or `10 'ARUN`).

## 📡 Built-in MicJack (`MJ` / `GJ` / `BJ` / `TJ` / `FP`) Commands
See **[MJRefer.md](MJRefer.md)** / **[MJRefer.html](MJRefer.html)** for the complete command reference and support matrix, and **[GJPadGuide.md](GJPadGuide.md)** / **[GJPadGuide.html](GJPadGuide.html)** for virtual pads (`GJ PAD 1–8`), skins (`GJ SKIN 1–9`), and layout parameters (`SCRPOS` / `SCRBM` / `GAP` / `MARGIN`).

> [!NOTE]
> **🔧 Note for Forks & Custom Extensions (Command Prefix Convention)**  
> In this project, 2-letter prefixes ending with **`J`** (such as `MJ`, `GJ`, `BJ`, `TJ`, and future `?J` commands) are reserved for official extensions.  
> When adding custom `?"..."` commands in a fork or custom build, please avoid using `J` as the second letter. Instead, choose **one dedicated identifier letter other than `J`** for the second character and use it consistently across your extensions (e.g., `?X` such as `MX` / `GX`, or `?K` such as `MK` / `GK`) rather than mixing arbitrary letters per feature. This prevents conflicts with future official releases and other community forks.

## 📄 License, Trademarks & Disclaimer
- **License**: **MIT License** (see [LICENSE](../LICENSE)), inheriting [IchigoJam/ichigojam-firm](https://github.com/IchigoJam/ichigojam-firm). Bundled libraries (`MicJack`, `M5Unified`, `M5GFX`, `NimBLE-Arduino`, `Arduino-ESP32`) follow their respective licenses.
- **Trademarks**: "IchigoJam" is a registered trademark of jig.jp Co., Ltd. "M5Stack", "M5Stick", "M5Atom", "M5Stamp", and "M5Cardputer" are trademarks of M5Stack Technology Co., Ltd. This project is an unofficial community firmware and is not affiliated with or endorsed by jig.jp Co., Ltd., B Inc., or M5Stack Technology Co., Ltd.
- **Disclaimer**: Provided **AS-IS** without warranty of any kind. Always verify voltage levels (**3.3V only, no 5V input**) and Gerber data (`docs/pcb/`) before manufacturing or connecting hardware. Generative AI was used in parts of code, documentation, samples, and PCB data creation.
