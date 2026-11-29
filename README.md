# IchigoJam_M5Stack

M5Stack 社の RISC-V / ESP32 マイコン（初期ターゲット: **M5Stamp C3U Mate / ESP32-C3**）向け **IchigoJam BASIC 1.4** ファームウェアと、関連ターゲット（`ijutilities_app` 等）をまとめたリポジトリです。

## ディレクトリ構成
- `IchigoJam_BASIC/`: IchigoJam BASIC 1.4 C99 コア（[IchigoJam/ichigojam-firm](https://github.com/IchigoJam/ichigojam-firm) 由来）
- `console/`: コンソール向け共通ヘッダ
- `ichigojam_m5/`: M5Stamp C3U Mate (ESP32-C3) 向け Arduino / PlatformIO ファームウェア
- `ijutilities_app/`: IJUtilities 連携用アプリ版ターゲット（macOS / Windows）
- `release/m5stamp_c3u/`: ビルド済みバイナリ一式（`esptool` ですぐ書き込み可能）

## M5Stamp C3U Mate ピン対応表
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
  --fqbn m5stack:esp32:stamp_c3:CDCOnBoot=cdc,FlashMode=dio,FlashFreq=40 \
  --output-dir build/m5stamp_c3u \
  --build-property "compiler.c.extra_flags=-DC99 -I$(pwd)/src -I$(cd ../IchigoJam_BASIC && pwd) -I$(cd ../console/src && pwd)" \
  --build-property "compiler.cpp.extra_flags=-DC99 -I$(pwd)/src -I$(cd ../IchigoJam_BASIC && pwd) -I$(cd ../console/src && pwd)" \
  .
```
