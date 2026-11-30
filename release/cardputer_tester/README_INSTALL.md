# IchigoJam BASIC 1.4 for M5Cardputer / M5Cardputer-Adv テスト版インストール手順

このフォルダには、テスト用の **1ファイル結合バイナリ（`*_merged.bin`）** が入っています。  
機種に合わせて以下のどちらかのファイルをご使用ください。

- **初代 M5Cardputer（V1.0 / V1.1）用**:
  `M5Cardputer/ichigojam_m5cardputer_merged.bin`
- **M5Cardputer-Adv 用**:
  `M5Cardputer-Adv/ichigojam_m5cardputer_adv_merged.bin`

---

## 1. 本体を書き込みモード（ダウンロードモード）にする
1. Cardputer 本体の電源を OFF にします（USB-C も外した状態）。
2. 本体の **`G0` ボタン（BOOT ボタン）を押したまま**、PC と USB-C ケーブルで接続します。
3. 接続できたらボタンを離します。

---

## 2. ファームウェアを書き込む（いずれかの方法）

### 方法 A：Web ブラウザから書き込む（アプリインストール不要・おすすめ）
Google Chrome または Microsoft Edge で以下の公式 Web ツールを開きます：  
https://espressif.github.io/esptool-js/

1. **Program** セクションの上にある **Connect** をクリックし、表示されたシリアルポート（例: `USB JTAG/serial debug unit` や `cu.usbmodem...` / `COMx`）を選択します（Baudrate は `921600` または `115200`）。
2. 接続後、**Flash Address** に **`0x0`** と入力します。
3. **ファイル選択** でお使いの機種用の `*_merged.bin` を選びます。
4. **Program** をクリックし、100% 完了するまで待ちます。
5. 完了したら USB-C ケーブルを一度抜いて、何もボタンを押さずに挿し直す（またはリセットする）と起動します。

### 方法 B：`esptool` コマンドで書き込む
環境がある場合は、以下のコマンドで `0x0` 番地に直接書き込めます（`<ポート名>` は環境に合わせて変更してください）。

- **初代 M5Cardputer**:
  ```bash
  esptool.py --chip esp32s3 --port <ポート名> --baud 921600 write_flash 0x0 M5Cardputer/ichigojam_m5cardputer_merged.bin
  ```
- **M5Cardputer-Adv**:
  ```bash
  esptool.py --chip esp32s3 --port <ポート名> --baud 921600 write_flash 0x0 M5Cardputer-Adv/ichigojam_m5cardputer_adv_merged.bin
  ```

書き込み後、USB-C ケーブルを一度抜いて挿し直すと起動します。

---

## 3. キー操作・画面切替コマンド

### キーボード操作（PC シリアル `115200bps` とも併用可）
- **文字・Enter・Backspace・Space**: そのまま入力可能
- **矢印キー**:
  - `Fn` + `;` : **↑**
  - `Fn` + `.` : **↓**
  - `Fn` + `,` : **←**
  - `Fn` + `/` : **→**
- **`ESC`（プログラム停止）**: `Fn` + `` ` ``（左上キー）または `Ctrl` + `C`

### 画面表示モード切替（`M5.DISP n`）
`240×135` の液晶を見やすく切り替える専用コマンドを追加しています（`?M5.DISP` で現在値確認）。
- `M5.DISP 0` : 従来フォント（`Font0`）＋ 全体縮小表示
- `M5.DISP 1` : IchigoJam 本家 8×8 フォント ＋ 全体縮小表示
- `M5.DISP 2` : **本家 8×8 フォント ＋ 等倍（1:1）カーソル追従**（初期値）
- `M5.DISP 3` : **本家 8×8 フォント ＋ 2倍拡大（15列×8行）カーソル追従**

---

## 4. テストで確認いただきたい項目
1. **起動・画面表示**: 電源投入後に液晶へ `IchigoJam BASIC 1.4` / `OK` が表示されるか
2. **キーボード入力**: `?123` や `10 ?"HELLO":RUN`、Backspace、矢印（`Fn+;/./,/`）、`ESC` が反応するか
3. **表示切替**: `M5.DISP 3` や `M5.DISP 1` で画面表示が切り替わるか
4. **スピーカー出力**: `BEEP` や `PLAY "CDE"` で内蔵スピーカーから音が鳴るか（音量は控えめに設定しています）
5. **保存・読込**: `SAVE 0` → `NEW` → `LOAD 0` → `RUN` で保存・復元できるか
6. **内蔵 Wi-Fi（MicJack）**: `?"MJ APL"` で周辺の Wi-Fi 一覧が表示されるか
