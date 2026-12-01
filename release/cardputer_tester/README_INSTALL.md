# IchigoJam BASIC 1.4 for M5Cardputer / M5Cardputer-Adv テスト版インストール手順

このフォルダには、テスト用の **1ファイル結合バイナリ（`*_merged.bin`）** が入っています。  
機種・用途に合わせて以下のいずれかのファイルをご使用ください。

- **初代 M5Cardputer（V1.0 / V1.1）用（通常版・内蔵 LCD）**:
  `M5Cardputer/ichigojam_m5cardputer_merged.bin`
- **M5Cardputer-Adv 用（通常版・内蔵 LCD）**:
  `M5Cardputer-Adv/ichigojam_m5cardputer_adv_merged.bin`
- **M5Cardputer-Adv 用（外付け ILI9341 320×240 対応版）**:
  `M5Cardputer-Adv_ILI9341/ichigojam_m5cardputer_adv_ili9341_merged.bin`
  （※ 初代 M5Cardputer は外部ピンが Grove 2本のみのため外付け ILI9341 非対応）

### 同梱ドキュメント（HTML）
ブラウザで開いてそのまま参照できるドキュメントを `docs/` フォルダに同梱しています：
- [全体説明書（ピン配置・各種接続方法）](docs/README.html)
- [サンプルプログラム集](docs/SAMPLES.html)
- [MicJack コマンドリファレンス](docs/MJRefer.html)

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
- **M5Cardputer-Adv（通常版）**:
  ```bash
  esptool.py --chip esp32s3 --port <ポート名> --baud 921600 write_flash 0x0 M5Cardputer-Adv/ichigojam_m5cardputer_adv_merged.bin
  ```
- **M5Cardputer-Adv（外付け ILI9341 対応版）**:
  ```bash
  esptool.py --chip esp32s3 --port <ポート名> --baud 921600 write_flash 0x0 M5Cardputer-Adv_ILI9341/ichigojam_m5cardputer_adv_ili9341_merged.bin
  ```

書き込み後、USB-C ケーブルを一度抜いて挿し直すと起動します。

### 方法 C：Antigravity を使ってインストールする（環境準備も自動）
もし **Antigravity** をお使いの場合は、この `cardputer_tester` フォルダを開いた状態で、以下のプロンプトをそのまま入力して実行できます：

```text
このフォルダにある README_INSTALL.md を読んで、私の M5Cardputer（または M5Cardputer-Adv）にテスト用ファームウェアを書き込んでください。
最初に本体を書き込みモードにする手順もわかりやすく案内して、私が USB-C を繋いだらシリアルポートを自動検出し、esptool で書き込みまで進めてください。
```

（※別のフォルダを開いている場合は、「`このフォルダにある`」の部分を `cardputer_tester` フォルダのパスに置き換えてください）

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
- 画面の向きを変えたい場合：`M5.DISP 2, 90`（`0 / 90 / 180 / 270`）または `?"MJ ROT 90"` でも回転できます。

### 外付け ILI9341（SPI 320×240 カラー液晶）の配線（M5Cardputer-Adv 専用）
`M5Cardputer-Adv_ILI9341/ichigojam_m5cardputer_adv_ili9341_merged.bin` を書き込んだ場合、上部 14P 拡張端子へ以下のように接続します（本体キーボードと併用でき、32×24 本家フォントがフルサイズで表示されます）：

| ILI9341 ピン | Cardputer-Adv ピン |
| :--- | :--- |
| `VCC` / `LED` | **`3.3V`** |
| `GND` | **`GND`** |
| `SCK` | **`G4`** |
| `MOSI (SDI)` | **`G6`** |
| `DC (RS)` | **`G5`** |
| `CS` | **`G13`** |
| `RST` | **`G15`** |

---

## 4. テストで確認いただきたい項目
1. **起動・画面表示（横向き修正済み）**: 電源投入後に横向きで液晶へ `IchigoJam BASIC 1.4` / `OK` が表示されるか
2. **キーボード入力**: `?123` や `10 ?"HELLO":RUN`、Backspace、矢印（`Fn+;/./,/`）、`ESC` が反応するか
3. **表示切替**: `M5.DISP 3` や `M5.DISP 1`、`M5.DISP 2, 90` / `?"MJ ROT 90"` で表示・回転が切り替わるか
4. **スピーカー出力**: `BEEP` や `PLAY "CDE"` で内蔵スピーカーから音が鳴るか（音量は控えめに設定しています）
5. **保存・読込**: `SAVE 0` → `NEW` → `LOAD 0` → `RUN` で保存・復元できるか
6. **内蔵 Wi-Fi（MicJack）**: `?"MJ APL"` で周辺の Wi-Fi 一覧が表示されるか
7. **（任意）外付け ILI9341 / Bluetooth キーボード**:
   - Adv 用 ILI9341 版で外付け 320×240 液晶に表示されるか
   - BLE キーボードをお持ちの場合、`?"BJ SCAN"` → `?"BJ CONN 0"` で接続・入力できるか

### M5StickC Plus / Cardputer の M5.DISP 2（30×16）用サンプルプログラムをダウンロードして動かす方法
`M5StickC Plus` / `Cardputer` / `Cardputer-Adv`（`240×135` 液晶）の **`M5.DISP 2`（30列×16行表示）** に合わせて作ったサンプルゲーム（`2249`〜`2251`）を、Wi-Fi 経由で実機から直接ダウンロードして遊べます（同内容の `.bas` ファイルは `samples/` フォルダにも入っています）。

1. 周囲の Wi-Fi 一覧を表示して番号（`#`）を確認します：
   ```basic
   ?"MJ APL"
   ```
2. 一覧の番号 `#` と Wi-Fi パスワード `pswd` を指定して接続します（次回から自動接続されます）：
   ```basic
   ?"MJ APC # pswd"
   ```
   （※例：3番の Wi-Fi なら `?"MJ APC 3 mypassword"`、または SSID 直接指定も可）
3. Kidspod; からサンプルゲームをダウンロードして `RUN` します：
   ```basic
   ?"MJ GKP 2249"
   ```
   読込が終わったら `RUN` でスタートします！

| Kidspod ID | ゲーム名 | 内容 |
| :--- | :--- | :--- |
| **`2249`** | タイピング早打ちゲーム | 表示された文字を制限時間内に素早くタイプ |
| **`2250`** | 落下文字タイピング防衛 | 落ちてくる文字を地面に着く前にタイプして撃墜 |
| **`2251`** | 暗算スピードチャレンジ | 1桁の足し算の答えを数字キーで即答 |

---

## 5. オリジナルのファームウェアに戻す方法

テスト終了後に工場出荷時のオリジナルファームウェアへ戻す場合は、M5Stack 公式ツール **M5Burner** を使用します（`M5Cardputer` / `M5Cardputer-Adv` どちらの純正ファームも M5Burner 内からダウンロードして書き戻せます）。

### 公式ツール・公式ガイドのリンク
- **M5Burner ダウンロードページ**: https://docs.m5stack.com/en/download
- **Cardputer 工場出荷ファーム復旧公式ガイド**: https://docs.m5stack.com/en/related_documents/restore_factory_firmware/cardputer

### 戻し方の手順（M5Burner）
1. 上記ページから **M5Burner**（Windows / macOS / Linux 版）をダウンロードして起動します。
2. 左側のカテゴリから **Cardputer**（または **Cardputer-Adv** 向けのカテゴリ / UserDemo・UIFlow2）を選択し、戻したい公式ファームウェア（**Factory / UserDemo** または **UIFlow2**）を **Download** します。
3. 本体の電源スイッチを **OFF** にし、**`G0` ボタンを押したまま** USB-C ケーブルを PC に接続してダウンロードモードに入れます（接続後にボタンを離します）。
4. M5Burner で **Burn** をクリックし、表示されたシリアルポートを選んで書き込みを実行します。
5. 完了したら USB-C を抜いて電源を入れ直すと、元の公式ファームウェアで起動します。

### （任意）テスト前に現在の環境を丸ごとバックアップしたい場合
`esptool` が使える環境であれば、書き込む前に以下を実行して 8MB フラッシュ全体をバックアップしておくこともできます：
```bash
esptool.py --chip esp32s3 --port <ポート名> --baud 921600 read_flash 0x0 0x800000 cardputer_backup_8MB.bin
```
戻すときは以下でそのまま完全復元できます：
```bash
esptool.py --chip esp32s3 --port <ポート名> --baud 921600 write_flash 0x0 cardputer_backup_8MB.bin
```

