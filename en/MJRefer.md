# <img src="../images/ijm5stack-icon-256.png" height="30" align="absmiddle" alt=""> MicJack Command Reference (`IJM5Stack` Support Matrix)

🌐 [日本語 (../MJRefer.md)](../MJRefer.md) | [日本語 HTML](../MJRefer.html) | **English**

Based on the [MicJack](https://github.com/micutil/MicJack) `MJRefer.pdf` specification, annotated with **built-in `IJM5Stack` support status** ([ij_micjack.cpp](../ijm5stack/src/ij_micjack.cpp)).

- **✅ Supported**: Works out of the box in `IJM5Stack`
- **❌ N/A / Unsupported**: Specific to external ESP-WROOM-02 or IchigonQuest hardware
- **🆕 M5 Extension**: Added or extended specifically for `IJM5Stack`

> **Reading responses inside BASIC programs**:  
> Responses from `MJ` commands (comment lines starting with `'` or HTTP body data) are pushed into the keyboard input buffer. In direct mode they print directly; inside `RUN`, read them using `INKEY()` or `INPUT`.

> [!NOTE]
> **🔧 Note for Forks & Custom Extensions (Command Prefix Convention)**  
> In this project, 2-letter prefixes ending with **`J`** (such as `MJ`, `GJ`, `BJ`, `TJ`, and future `?J` commands) are reserved for official extensions.  
> When adding custom `?"..."` commands in a fork or custom build, please avoid using `J` as the second letter. Instead, choose **one dedicated identifier letter other than `J`** for the second character and use it consistently across your extensions (e.g., `?X` such as `MX` / `GX`, or `?K` such as `MK` / `GK`) rather than mixing arbitrary letters per feature.

---

## 📋 Command Overview

### 1. 📶 Wi-Fi Connection, Management & Device Info
| Command | Description | `IJM5Stack` |
|---|---|---|
| `MJ APC` / `TJ APC` / `FP APC` | Connect to Wi-Fi AP (`<SSID|idx> <PASS>`, saves to NVS) | ✅ Supported |
| `MJ APCHEX` | Connect using hex-encoded SSID/password | 🆕✅ Supported |
| `MJ APD` / `MJ APL` / `MJ APS` | Disconnect / Scan APs (0–9) / Check status (`1`/`0`, `S`=SSID) | ✅ Supported |
| `MJ SSID` / `MJ PWD` / `MJ SOFTAP` | Get/set default SSID/password / Start SoftAP | ✅ Supported |
| `MJ RGA` / `RGC` / `RGL` / `RGD` | Register (0–7) / Connect / List / Delete saved APs | ✅ Supported |
| `MJ LIP` / `MJ MAC` / `MJ MACADDR` | Get local IP / MAC address | ✅ Supported |
| `MJ VER` / `MJ MJVER` / `MJ CONF` / `MJ RESET` | Version / Pin & status info / Reset reason | ✅ Supported |

### 2. 🌐 HTTP / HTTPS & Kidspod;
| Command | Description | `IJM5Stack` |
|---|---|---|
| `MJ GET <url>` / `MJ GETS <url>` | HTTP / HTTPS GET | ✅ Supported |
| `MJ POST START <url>` .. `END` / `MJ POSTS ...` | HTTP / HTTPS POST (`CANCEL`/`STOP`/`ESC` to abort) | ✅ Supported |
| `MJ GETHOME` / `GETSHOME` / `GETLAST` / `GETSLAST` | Home / last URL GET | ✅ Supported |
| `MJ PROXY` / `MJ PORT` / `MJ PCT` | Proxy host/port / Comment output mode (`0|1`) | ✅ Supported |
| `MJ SPW` / `MJ GKP <id>` / `MJ PKP <title>` | Kidspod; token / Download / Upload program | ✅ Supported |
| `MJ GSP <name>` | Download built-in sample (`docs/samples/<name>.bas`) | 🆕✅ Supported |

### 2-2. 📺 External LCD, Touch & Peripherals
| Command | Description | `IJM5Stack` |
|---|---|---|
| `MJ EXTLCD [0..5]` | Select external SPI LCD driver (`0`:ILI9341, `1`:ST7796, `2`:ILI9488, `3/4`:ST7789, `5`:ST7796 Inv) | 🆕✅ Supported |
| `MJ EXTLCDPIN [STD\|OUT\|<pins>]` | Select SPI pins (`STD`, `OUT`=`OUT1..5`, or custom) | 🆕✅ Supported |
| `MJ TOUCH` / `MJ TOUCHPIN` / `MJ TOUCHCAL` | Read touch / XPT2046 pin config / 4-point calibration | 🆕✅ Supported |
| `MJ IR [...]` | Infrared TX/RX (NEC / AEHA / SONY / RAW) | 🆕✅ Supported |

### 3. 🖥️ Server, UDP, Sensors & Pin Config
| Command | Description | `IJM5Stack` |
|---|---|---|
| `MJ SVR` / `MJ SVR STOP` | Start/stop Web Keyboard & mirroring server (Port 80) | 🆕✅ Supported |
| `MJ TCP <host> <port>` .. `CLOSE` | TCP client bidirectional messaging | ✅ Supported |
| `MJ UDP START [port]` / `STOP` / `<host> <port> <msg>` / `MSG <msg>` | UDP send/receive/broadcast | ✅ Supported |
| `MJ VOL [0..100]` | Get/set sound volume (default `13`, NVS) | 🆕✅ Supported |
| `MJ ROT [0..3\|90\|180\|270\|RESET]` | Rotate LCD orientation (NVS) | 🆕✅ Supported |
| `MJ DISP [0..3] [<rot>]` / `RESET` | Switch LCD font & zoom (`0`:Font0 fit, `1`:8x8 fit, `2`:8x8 integer [default], `3`:8x8 2x) | 🆕✅ Supported |
| `MJ SCREEN [<w> <h>\|RESET]` | Set virtual text screen columns/rows | 🆕✅ Supported |
| `MJ PIN` / `MJ RGBPIN` / `MJ I2C` / `MJ ENV` / `MJ FACES` | GPIO/RGB pin remap, I2C scan/toggle, ENV sensor, FACES panel | 🆕✅ Supported |

### 4. 💾 SPIFFS / microSD Storage
| Command | Description | `IJM5Stack` |
|---|---|---|
| `MJ SAVE` / `LOAD` / `DELETE` / `FILES` (`DIR`) | Manage files in internal SPIFFS | ✅ Supported |
| `MJ SDINIT` / `SDSAVE` / `SDLOAD` / `SDDIR` / `SDDEL` / `SDWRITE` / `SDREAD` | microSD storage (Core/Core2/CoreS3/Cardputer/Adv) | 🆕✅ Supported |
| `MJ ICNT` / `INAME` / `SCNT` / `SNAME` / `SRUN` | File count / name / slot helpers | 🆕✅ Supported |

### 5. 🕒 RTC / NTP & Power
| Command | Description | `IJM5Stack` |
|---|---|---|
| `MJ NTP` / `MJ GETRTC` / `MJ SETRTC` | Sync JST time via NTP / get or set RTC | ✅ Supported |
| `MJ SLEEP <sec>` | Deep sleep (`0` = indefinite, `1–4000`s timer) | ✅ Supported |

### 6. 🚁 Tello Drone (`TJ` / `FP`) & 7. ⌨️ BLE Keyboard (`BJ`)
- **Tello**: `TJ INIT` / `CLOSE` / `STATE` / `RESON` / `RESOFF` / `TJ <cmd>` / `FP <cmd>` / `TJ Q<cmd>` / `QRUN` / `QCLR` (✅ Supported)
- **BLE Keyboard**: `BJ SCAN` (`MJ BTS`), `BJ CONN <idx|mac>` (`MJ BTC`), `BJ STAT` (`MJ BTL`), `BJ DISC` (`MJ BTD`), `BJ FORGET` (`MJ BTF`), `BJ JIS` / `BJ US` (🆕✅ Supported)

---

## 🎨 8. GraphicJack (`GJ` / `PC`) 16-Color Graphics, Sprites & UI 🆕

Prefix `?"GJ ..."` (or PanCake-compatible `?"PC ..."`) enables 256×192 16-color graphics and up to 16 flicker-free sprites (24KB buffer allocated on demand).

- **Screen & Drawing**: `GJ MODE <0|1|2>`, `GJ OFF`, `GJ CLS [col]`, `GJ PSET`, `GJ LINE`, `GJ BOX`, `GJ CIRCLE`, `GJ TEXT`, `GJ IMAGE <0..5>`
- **Sprites**: `GJ PSPR <id> <x> <y> <0..11> [scale]`, `GJ SPR`, `GJ DEF <0..7> <64-hex>`, `GJ DSPR`
- **Text Color & Outer Frame**:
  - `?"GJ TCOL <fg 0..15|-1> [<bg 0..15|-1>]"`
  - `?"GJ BORDER <col 0..15|#RRGGBB|-1>"`
  - `?"GJ SKIN <0..9|keyword>"` (`0`:OFF, `1`:POCKET, `2`:MONITOR, `3`:GW, `4`:WIDE, `5`:GG, `6`:GB, `7`:GBC, `8`:GBA, `9`:SW)
  - `?"GJ BGIMG <SPIFFS_path|OFF>"` (full-color PNG/JPG/BMP matching LCD resolution)
  - `?"GJ TITLE <text|OFF>"`
- **Position, Margins & Virtual Pad** (see **[GJPadGuide.md](GJPadGuide.md)** / **[GJPadGuide.html](GJPadGuide.html)** for full diagrams):
  - `?"GJ SCRPOS [<CENTER|TOP|BOTTOM|LEFT|RIGHT...>] [<dx> [<dy>]]"`
  - `?"GJ ZOOM <1..4|AUTO|0>"`
  - `?"GJ MARGIN [<t> <r> <b> <l> | <tb> <lr> | <all> | <TOP|RIGHT|BOTTOM|LEFT> <px> | OFF]"`
  - `?"GJ GAP [<t> <r> <b> <l> | <tb> <lr> | <all> | <TOP|RIGHT|BOTTOM|LEFT> <px> | RESET]"` (default `6`)
  - `?"GJ SCRBM [<px 0..64>]"` (default `2`)
  - `?"GJ VLED <0|1|2>"`
  - `?"GJ PAD <0..8|OFF|KBD|CALC|GB|PS|SIMPLE|JOYCON>"`
  - `?"GJ PADKEY <idx 0..7> <keycode|char> [<label>]"`
  - `?"GJ SAVE"` / `?"GJ RESET"`
