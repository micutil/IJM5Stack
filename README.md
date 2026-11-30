# ichigojam-m5stack

M5Stack 社の ESP32 / RISC-V マイコンシリーズ向け **IchigoJam BASIC 1.4** ファームウェアです。

IchigoJam BASIC 本体の機能に加え、**[MixJuice](http://mixjuice.shizentai.jp/) 互換のネットワーク機能である [MicJack](https://github.com/micutil/MicJack) を内蔵** しています。外付けの Wi-Fi モジュールなしで、M5Stack 単体で Wi-Fi 接続、HTTP / HTTPS 通信、UDP、NTP 時刻同期、SPIFFS プログラム保存などが利用できます。

## ディレクトリ構成
- `IchigoJam_BASIC/`: IchigoJam BASIC 1.4 C99 コア（[IchigoJam/ichigojam-firm](https://github.com/IchigoJam/ichigojam-firm) 由来）
- `console/`: コンソール向け共通ヘッダ
- `ichigojam_m5/`: M5Stack シリーズ共通 Arduino / PlatformIO ファームウェア（`src/board_config.h` で各機種に対応）
- `ijutilities_app/`: IJUtilities 連携用アプリ版ターゲット（macOS / Windows）
- `release/`: 各ボード向けビルド済みバイナリ一式

## 対応ボード＆ピン対応表

### 1. M5Stack Core / Basic (`m5stack:esp32:core`)
- **LCD**: 内蔵 2.0" 320×240 に本家 8×8 フォントで 1:1（256×192）中央表示（右上に仮想 `LED` インジケータ表示）
- **`BTN()`**: BtnA (GPIO 39) / **`BEEP`/`PLAY`**: 内蔵スピーカー (GPIO 25, `M5.Speaker` 音量抑制済み)
- **`I2C` (Port A)**: SDA=G21, SCL=G22 / **`OUT1〜6`**: G2, G5, G13, G26, G16, G17 / **`IN1〜4`**: G38(BtnB), G37(BtnC), G35, G36

### 2. M5StickC Plus (`m5stack:esp32:stickc_plus`)
- **LCD**: 内蔵 1.14" 240×135（横向き）に `M5.DISP` 切替表示（初期値 `2`: 本家 8×8 等倍・カーソル追従）
- **`LED n`**: 内蔵赤色 LED (GPIO 10) / **`BTN()`**: BtnA (GPIO 37) / **`BEEP`/`PLAY`**: 内蔵ブザー (GPIO 2)
- **`I2C` (Grove)**: SDA=G32, SCL=G33 / **`OUT1〜6`**: G0, G26, G25, G32, G33, G36 / **`IN1〜4`**: G39(BtnB), G36, G32, G33

### 3. M5Atom Lite / M5Atom Matrix (`m5stack:esp32:atom`)
| IchigoJam 機能 | M5Atom ピン | 仕様・備考 |
| :--- | :--- | :--- |
| コンソール入出力 | **USB-C** (`115200bps`) | そのまま接続可（`IJUtilities` の `Echo back` は OFF 推奨） |
| `LED n` | **GPIO 27** (SK6812) | Lite=1個、Matrix=5×5（25個）を7色点灯/消灯 |
| `WS.LED n, [m]` | **GPIO 27** (SK6812) | `[0]`=G, `[1]`=R, `[2]`=B … 最大25個個別制御可（Matrix対応） |
| `BTN()` | **GPIO 39** | 本体ボタン（押下=`1`、離す=`0`） |
| `OUT1` 〜 `OUT6` / `PWM` | **G22, G19, G23, G33, G21, G25** | `OUT 1,1` / `OUT n` / `OUT 7,n` / `PWM` |
| `IN1` 〜 `IN4` | **G26, G32, G33, G25** | G26/G32 は Grove 端子 |
| `ANA(n)` | **G33, G32, G25** | `ANA(0)`/`ANA()`=G33, `ANA(1)`=G32, `ANA(5)`=G25 |
| `I2CR` / `I2CW` | **SDA=G26, SCL=G32** | Grove 端子 I2C |
| 外部 `UART` / `BPS` | **TX=G22, RX=G19** | `Serial1` |
| `BEEP` / `PLAY` | **GPIO 23** (`OUT3` 兼用) | `ledcWriteTone` 出力 |

### 4. M5AtomS3 (`m5stack:esp32:atoms3:CDCOnBoot=cdc`)
- **LCD**: 内蔵 0.85" 128×128 に 32×24 テキストを自動縮小表示（右上に仮想 `LED` インジケータ表示）
- **`BTN()`**: GPIO 41 / **`I2C` (Grove)**: SDA=G2, SCL=G1 / **`OUT1〜6`**: G5, G6, G7, G8, G38, G39 / **`BEEP`**: G7

### 5. M5Stamp Pico (`m5stack:esp32:stamp_pico`)
- **`LED n` / `WS.LED`**: SK6812 RGB LED (GPIO 27) / **`BTN()`**: GPIO 39 / **`BEEP`/`PLAY`**: GPIO 25
- **`I2C`**: SDA=G32, SCL=G33 / **`OUT1〜6`**: G18, G19, G25, G26, G21, G22 / **`IN1〜4`**: G32, G33, G26, G36 / 外部 **`UART`**: TX=G22, RX=G21

### 6. M5Stamp C3U Mate (`m5stack:esp32:stamp_c3`)
| IchigoJam 機能 | M5Stamp C3U ピン | 仕様・備考 |
| :--- | :--- | :--- |
| コンソール入出力 | **USB-C** (GPIO18/19) | `115200bps` USB-CDC（`IJUtilities` の `Echo back` は OFF 推奨） |
| `LED n` | **GPIO 2** (RGB LED) | `0`:消灯, `1`:赤, `2`:緑, `3`:黄, `4`:青, `5`:紫, `6`:水色, `7`:白 |
| `WS.LED 1` | **GPIO 2** (RGB LED) | `[0]`=G, `[1]`=R, `[2]`=B のフルカラー指定 |
| `BTN()` | **GPIO 9** | オンボード中央ボタン（押下=`1`、離す=`0`） |
| `OUT1` 〜 `OUT6` / `PWM` | **G0, G1, G3, G4, G5, G6** | `OUT 1,1` / `OUT n` / `OUT 7,n`（LED連動）/ `PWM` |
| `IN1` 〜 `IN4` | **G7, G10, G4, G5** | 内部プルアップ入力 |
| `ANA(n)` | **G0, G1, G3, G4, G5** | 10bit (`0..1023`) にスケーリング |
| `I2CR` / `I2CW` | **SDA=G8, SCL=G10** | `Wire` 経由 |
| 外部 `UART` / `BPS` | **TX=G21, RX=G20** | `Serial1`（`UART 1,1` 等で有効化） |
| `BEEP` / `PLAY` | **GPIO 3** (`OUT3` 兼用) | `ledcWriteTone` 出力 |

### 7. M5Stamp S3 / S3A (`m5stack:esp32:stamp_s3:PartitionScheme=huge_app`)
- **`LED n` / `WS.LED`**: SK6812 RGB LED (GPIO 21) / **`BTN()`**: GPIO 0 / **`BEEP`/`PLAY`**: GPIO 5
- **`I2C`**: SDA=G13, SCL=G15 / **`OUT1〜6`**: G1, G3, G5, G7, G9, G11 / **`IN1〜4`**: G13, G15, G7, G9 / 外部 **`UART`**: TX=G43, RX=G44

### 8. M5Cardputer（初代 / `-DIJ_BOARD_CARDPUTER`）
- **LCD**: 内蔵 1.14" 240×135（横向き） / **キーボード**: 内蔵 GPIO マトリックス（`Fn + ; / . / , / /` で上下左右矢印、`Fn + ` ` または `Ctrl + C` で `ESC`）
- **`BTN()`**: G0 / **`BEEP`/`PLAY`**: 内蔵スピーカー (`M5.Speaker`) / **Grove**: G1, G2

### 9. M5Cardputer-Adv（`-DIJ_BOARD_CARDPUTER_ADV`）
- **LCD**: 内蔵 1.14" 240×135（横向き） / **キーボード**: 内蔵 I2C (TCA8418)（キー配列は初代と共通）
- **`BTN()`**: G0 / **`BEEP`/`PLAY`**: 内蔵オーディオ (ES8311 + NS4150B, `M5.Speaker`)
- **`OUT1〜6`**: G1〜G6 / **`IN1〜4`**: G13, G15, G1, G2（14P 拡張端子 + Grove）

## LCD 表示切替コマンド（`M5.DISP`）
LCD 搭載機種では `M5.DISP n` でフォントと表示倍率を切り替えられます（`?M5.DISP` で現在値取得可）。
- `M5.DISP 0`: 従来フォント (`Font0`) ＋ 全体フィット表示
- `M5.DISP 1`: IchigoJam 本家 8×8 フォント ＋ 全体フィット表示
- `M5.DISP 2`（初期値）: 本家 8×8 フォント ＋ 1倍（余裕があれば最大整数倍）カーソル追従表示
- `M5.DISP 3`: 本家 8×8 フォント ＋ 2倍（16×16px）カーソル追従表示（`240×135` では 15列×8行）

## ビルド済みバイナリの書き込み（`esptool`）
1. M5Stamp C3U の中央ボタン（GPIO9）を押したまま USB-C を接続し、ダウンロードモードに入れます。
2. 以下を実行します（ポート名は環境に合わせて変更してください）。

```bash
esptool.py --chip esp32c3 --port /dev/cu.usbmodem1101 --baud 921600 \
  --before default_reset --after hard_reset write_flash -z \
  --flash_mode dio --flash_freq 40m --flash_size 4MB \
  0x0000 release/m5stamp_c3u/ichigojam_m5.ino.bootloader.bin \
  0x8000 release/m5stamp_c3u/ichigojam_m5.ino.partitions.bin \
  0xe000 release/m5stamp_c3u/boot_app0.bin \
  0x10000 release/m5stamp_c3u/ichigojam_m5.ino.bin
```

3. 書き込み後、ボタンを何も押さずに USB-C を一度抜いて差し直すと通常起動します。

## ソースからのビルド（`arduino-cli`）
```bash
cd ichigojam_m5
arduino-cli compile \
  --fqbn m5stack:esp32:stamp_c3:CDCOnBoot=cdc,FlashMode=dio,FlashFreq=40,PartitionScheme=huge_app \
  --output-dir build/m5stamp_c3u \
  --build-property "compiler.c.extra_flags=-DC99 -I$(pwd)/src -I$(cd ../IchigoJam_BASIC && pwd) -I$(cd ../console/src && pwd)" \
  --build-property "compiler.cpp.extra_flags=-DC99 -I$(pwd)/src -I$(cd ../IchigoJam_BASIC && pwd) -I$(cd ../console/src && pwd)" \
  .
```

## 内蔵 MicJack（Wi-Fi / HTTP / HTTPS / UDP / NTP）コマンド
IchigoJam BASIC から `?"MJ ..."` を出力するだけで内蔵 Wi-Fi が動作します（NVS に SSID/パスワードを自動保存し、次回起動時に自動接続）。
- `?"MJ APL"`: 周囲の Wi-Fi AP 一覧を表示
- `?"MJ APC <SSID> <PASSWORD>"`: Wi-Fi 接続＆NVS 保存
- `?"MJ APD"` / `?"MJ PCT"` / `?"MJ LIP"` / `?"MJ MAC"`: 切断 / 接続状態 / IP / MAC 取得
- `?"MJ GET <url>"` / `?"MJ GETS <url>"`: HTTP / HTTPS GET（レスポンスを `INPUT` / `INKEY()` 等で受信可）
- `?"MJ POST START <url>"` 〜 `?"MJ POST END"`（HTTPS は `POSTS`）: HTTP / HTTPS POST
- `?"MJ UDP <host> <port> <msg>"`: UDP 送信
- `?"MJ NTP"`: NTP（JST）時刻同期＆現在時刻取得
