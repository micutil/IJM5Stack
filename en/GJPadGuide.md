# IJM5Stack Virtual Pad (`GJ PAD`) & Screen Layout Guide

🌐 [日本語 (../GJPadGuide.md)](../GJPadGuide.md) | **English**

With IJM5Stack, you can display virtual gamepads and touch keyboards on touchscreen LCDs using `?"GJ PAD <number>"`.  
The IchigoJam screen and pad area are automatically laid out depending on screen orientation (landscape/portrait) and resolution (`320×240` / `480×320`).

---

## 1. PAD Modes (`GJ PAD`)

| No. | Alias | Type | Main Features & Button Layout |
|---:|---|---|---|
| **0** | `OFF` | Off | Virtual pad disabled |
| **1** | — | Side 4+2 | Landscape: 4+2 centered in left/right margins / Portrait: 4 top + 2 bottom in lower half |
| **2** | — | Side 3+3 | Landscape: 3+3 centered in left/right margins / Portrait: 3 top + 3 bottom in lower half |
| **3** | `KBD` | Keyboard | 5-row touch keyboard (switchable: ABC / SYM / KANA1 / KANA2 / IJ Symbols) |
| **4** | `CALC` | Calculator / Numpad | Digits `0–9`, arithmetic operators, `BS` / `ESC` / `SPC` / `ENT` |
| **5** | `GB` | 2-Button Gamepad | D-pad + `A` / `B` + `ESC` / `ENT` |
| **6** | `PS`, `4BTN` | 4-Button Gamepad | D-pad + `○` / `×` / `□` / `△` (`A`/`B`/`X`/`Y`) + `ESC` / `ENT` |
| **7** | `SIMPLE`, `2BTN` | Simple 2-Button | 2 large round buttons (`<` / `>`) + `SELECT` / `START` |
| **8** | `JOYCON`, `SWITCH` | Joy-Con Style | Left: `-` / `SPC` stick button / 4-way D-pad, Right: `+` / `XYAB` / `Z` stick button |

### Example Commands

```basic
?"GJ PAD 8"          : ' Show Joy-Con style pad
?"GJ PAD JOYCON"     : ' Alias is also supported
?"GJ SKIN 9"         : ' Apply Joy-Con style skin
?"GJ SAVE"           : ' Save settings to Flash (NVS)
```

---

## 2. Layout Structure & Default Values (`SCRPOS` / `SCRBM` / `GAP` / `MARGIN`)

### Landscape Layout Structure

![Landscape Layout Diagram](../images/pad_guide/layout_diagram_landscape.svg)

### Portrait Layout Structure

![Portrait Layout Diagram](../images/pad_guide/layout_diagram_portrait.svg)

### Parameters & Defaults

| Command | Meaning | Default | Notes |
|---|---|---|---|
| `GJ SCRPOS` | IJ screen alignment and pixel offset | Center (`0, 0`) | Auto-adjusted per orientation/size for `PAD 3–8` to avoid overlap |
| `GJ SCRBM` | Background margin (`TCOL`) around IJ screen | **`2`** px | Prevents characters from touching the bezel or frame |
| `GJ GAP` | Safe distance from IJ screen edge to PAD | **`6`** px | `TOP`/`RIGHT`/`BOTTOM`/`LEFT` configurable (`22px` / starts at `h/2` on `320×480` portrait) |
| `GJ MARGIN` | Reserved area from LCD outer edges for PAD | **`0`** (Auto) | When `0`: `320×480` portrait reserves bottom **`50%` (240px)**; landscape `KBD/CALC` **`40%`**; `GB/PS/7` `44px` (**`33%`** on `320×240`) |

---

## 3. 320×240 (4:3) Previews (M5Stack Core2 / Core, etc.)

> Each preview pairs a `PAD` with a matching `SKIN` (`PAD 6` uses `SKIN 6`, `PAD 8` uses `SKIN 9`).

### Landscape (`320×240`)

![320x240 Landscape PAD 1-8](../images/pad_guide/pad_320x240_landscape.svg)

### Portrait (`240×320`)

![240x320 Portrait PAD 1-8](../images/pad_guide/pad_320x240_portrait.svg)

---

## 4. 480×320 (3:2) Previews (CYD / 480×320 LCD, etc.)

### Landscape (`480×320`)

![480x320 Landscape PAD 1-8](../images/pad_guide/pad_480x320_landscape.svg)

### Portrait (`320×480`)

![320x480 Portrait PAD 1-8](../images/pad_guide/pad_480x320_portrait.svg)

---

## 5. PAD 3 (Keyboard) 5-Page Switching

`PAD 3` (`KBD`) supports **5 switchable keyboard pages** so you can touch-type alphanumeric characters, symbols, Japanese Katakana, and IchigoJam graphic/emoji characters.

| Page | Name | Keys Included | How to Switch |
|---:|---|---|---|
| **0** | `ABC` | Digits `1–0`, uppercase `A–Z`, `"` `(` `)` `:` `?` | `SH` → Page 1, `KN` → Page 2 |
| **1** | `SYM` | Symbols `! @ # $ % & ' = - + * / < > [ ] ; , . _ ^ ~ \ | { } `` ` `` ` | `sh` → Page 0, `KN` → Page 2 |
| **2** | `KANA1` | Katakana (`ｱ–ﾉ`, `ﾏ–ﾛ`), `ﾞ` `ﾟ` `ｰ` `･` | `KN2` → Page 3 |
| **3** | `KANA2` | Katakana (`ﾊ–ﾎ`, `ﾜｦﾝ`, small kana), punctuation, some graphic chars | `IJS` → Page 4 |
| **4** | `IJ_SYM` | IchigoJam emoji & semi-graphic chars (`0x80–0x9F`, `0xF1–0xFA`) | `ABC` → Page 0 |

### 480×320 Portrait (`320×480`) 5-Page Preview

![PAD 3 Keyboard 5-Page Preview](../images/pad_guide/pad3_kbd_pages_480x320_portrait.svg)
