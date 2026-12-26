# <img src="images/ijm5stack-icon-256.png" height="30" align="absmiddle" alt=""> MicJack コマンドリファレンス（`IJM5Stack` 対応状況付き）

元資料：[MicJack](https://github.com/micutil/MicJack) 同梱 `MJRefer.pdf` をベースに、**`IJM5Stack` 内蔵 MicJack での対応状況** を追記したリファレンスです。

- **✅ 対応**: `IJM5Stack`（[ij_micjack.cpp](ijm5stack/src/ij_micjack.cpp)）でそのまま動作します
- **❌ 対象外 / 未対応**: 外付け ESP-WROOM-02 モジュール専用や IchigonQuest 専用などのため、`IJM5Stack` では対象外です（代替機能がある場合は注記）
- **🆕 M5内蔵拡張**: `IJM5Stack` で追加・拡張したコマンドです

> **プログラム内での返答取得について**：  
> `MJ` コマンドの応答（`'` で始まるコメント行や HTTP 受信データ）は IJM5Stack のキーボード入力バッファに届きます。ダイレクト実行時はそのまま画面に表示されますが、`RUN` 中に結果を受け取る場合は `INKEY()` や `INPUT` で読み取ってください。

> [!NOTE]
> **🔧 フォーク・独自拡張コマンドを追加される開発者の方へ（プレフィックスのお願い）**  
> 本プロジェクトでは、今後の機能拡張でも **`MJ`・`GJ`・`BJ`・`TJ` のように、2文字目を `J` に固定した `○J` 系プレフィックス** を公式コマンドの予約領域として使用します。  
> フォークやカスタムビルドで独自の `?"..."` コマンドを追加される場合は、将来の公式アップデートや他の拡張との衝突を防ぐため、**2文字目に `J` を使わず、ご自身の識別文字（`J` 以外の 1文字）を 2文字目に固定した独自体系**（例：`○X` → `MX` / `GX`、あるいは `○K` → `MK` / `GK` のように 1文字に統一）をご利用いただけますと幸いです。

---

## 📋 コマンド一覧（`IJM5Stack` 対応状況）

### 1. 📶 Wi-Fi 接続・管理・本体情報
| コマンド | 概要 | `IJM5Stack` 対応 |
| :--- | :--- | :--- |
| [`MJ APC` / `TJ APC` / `FP APC`](#mj-apc--tj-apc--fp-apc) | Wi-Fi アクセスポイントに接続 | ✅ 対応（NVS 自動保存） |
| [`MJ APCHEX`](#mj-apchex) | 16進文字列で SSID/パスワードを指定接続 | 🆕✅ 対応 |
| [`MJ APD` / `TJ APD` / `FP APD`](#mj-apd--tj-apd--fp-apd) | Wi-Fi 接続を切断 | ✅ 対応 |
| [`MJ APL` / `TJ APL` / `FP APL`](#mj-apl--tj-apl--fp-apl) | Wi-Fi アクセスポイント一覧を表示 | ✅ 対応（0〜9番を保持） |
| [`MJ APS` / `TJ APS` / `FP APS`](#mj-aps--tj-aps--fp-aps) | Wi-Fi 接続状態（`1`/`0`）・`MJ APS S` で SSID 名を表示 | ✅ 対応 |
| [`MJ SSID`](#mj-ssid) | デフォルト SSID の表示・設定 | ✅ 対応 |
| [`MJ PWD`](#mj-pwd) | デフォルトパスワードの表示・設定 | ✅ 対応 |
| [`MJ SOFTAP`](#mj-softap) | SoftAP の SSID / パスワード設定・起動 | ✅ 対応 |
| [`MJ RGA` / `TJ RGA`](#mj-rga--tj-rga) | AP の SSID/パスワードを登録（0〜7番） | ✅ 対応 |
| [`MJ RGC` / `TJ RGC`](#mj-rgc--tj-rgc) | 登録番号で AP に接続 | ✅ 対応 |
| [`MJ RGL` / `TJ RGL`](#mj-rgl--tj-rgl) | 登録 AP 一覧を表示 | ✅ 対応 |
| [`MJ RGD` / `TJ RGD`](#mj-rgd--tj-rgd) | 登録 AP を削除 | ✅ 対応 |
| [`MJ LIP`](#mj-lip) | ローカル IP アドレスを表示 | ✅ 対応 |
| [`MJ MACADDR`](#mj-macaddr) | MAC アドレスを表示 | ✅ 対応 |
| [`MJ MAC`](#mj-mac) | MAC アドレスを表示（MixJuice 形式） | ✅ 対応 |
| [`MJ VER`](#mj-ver) | MixJuice 互換バージョンを表示 | 🆕✅ 対応 |
| [`MJ MJVER`](#mj-mjver) | MicJack バージョンを表示 | ✅ 対応 |
| [`MJ CONF`](#mj-conf) | 機種名・Wi-Fi・BLE・ピン設定を一覧表示 | 🆕✅ 対応 |
| [`MJ RESET`](#mj-reset) | 前回の起動・リセット原因を表示 | 🆕✅ 対応 |

### 2. 🌐 HTTP / HTTPS 通信
| コマンド | 概要 | `IJM5Stack` 対応 |
| :--- | :--- | :--- |
| [`MJ GET`](#mj-get) | HTTP で GET 通信 | ✅ 対応 |
| [`MJ GETS`](#mj-gets) | HTTPS（TLS）で GET 通信 | ✅ 対応（`setInsecure()`） |
| [`MJ GETHOME`](#mj-gethome) | デフォルトページを HTTP GET | ✅ 対応 |
| [`MJ GETSHOME`](#mj-getshome) | デフォルトページを HTTPS GET | ✅ 対応 |
| [`MJ GETLAST`](#mj-getlast) | 最後に通信した URL を HTTP GET | ✅ 対応 |
| [`MJ GETSLAST`](#mj-getslast) | 最後に通信した URL を HTTPS GET | ✅ 対応 |
| [`MJ PROXY`](#mj-proxy) | Proxy の設定・表示 | ✅ 対応 |
| [`MJ PORT`](#mj-port) | ポート番号の設定・表示 | ✅ 対応 |
| [`MJ POST ...`](#mj-post-) | HTTP で POST 送信 | ✅ 対応 |
| [`MJ POSTS ...`](#mj-posts-) | HTTPS で POST 送信 | ✅ 対応 |
| [`MJ PCT`](#mj-pct) | POST の Content-Type を指定 | ✅ 対応 |
| [`MJ GKP`](#mj-gkp) | kidspod.club からプログラムを GET | ✅ 対応（HTTPS） |
| [`MJ PKP`](#mj-pkp) | kidspod.club へプログラムを POST | ✅ 対応（HTTPS） |
| [`MJ GSP`](#mj-gsp) | GitHub 公式サンプルプログラムを取得 | 🆕✅ 対応（HTTPS） |
| [`MJ QGKP` / `MJ QPKP` / `MJ QSEND`](#mj-qgkp--mj-qpkp--mj-qsend) | IchigonQuest 用取得・送信 | ❌ 対象外 |
| [`MJ SPW`](#mj-spw) | GET 受信時の文字・改行送信遅延設定 | ✅ 対応 |

### 2-2. 📺 外付け液晶・タッチ・周辺機器拡張
| コマンド | 概要 | `IJM5Stack` 対応 |
| :--- | :--- | :--- |
| [`MJ EXTLCD`](#mj-extlcd) | 外付け SPI 液晶ドライバ切り替え（`0..5`: ILI9341/ST7796/ILI9488/ST7789/反転） | 🆕✅ 対応（外付け液晶版） |
| [`MJ EXTLCDPIN`](#mj-extlcdpin) | 外付け SPI 液晶ピン配置切替（`STD` / `OUT` / カスタム＋BL） | 🆕✅ 対応（外付け液晶版） |
| [`MJ TOUCH`](#mj-touch) | タッチパネル押下状態・座標取得（`ANA(10..14)` でも参照可） | 🆕✅ 対応（Core2/CoreS3/外付けXPT2046） |
| [`MJ TOUCHPIN`](#mj-touchpin) | 外付け SPI タッチ（XPT2046）ピン設定 | 🆕✅ 対応（外付け液晶版・NVS保存） |
| [`MJ TOUCHCAL`](#mj-touchcal) | 外付けタッチパネル 4 点キャリブレーション実行 / リセット | 🆕✅ 対応（外付け液晶版・NVS保存） |
| [`MJ FACES`](#mj-faces) | M5Stack FACES パネル切替（`KBD`/`GB`/`GBKEY`/`OFF`） | 🆕✅ 対応（M5Stack Core） |
| [`MJ IR`](#mj-ir) | 赤外線（NEC / AEHA / SONY / RAW）送受信・学習再生（`U002` 対応） | 🆕✅ 対応（PIN 変更は NVS 保存） |

### 3. 🖥️ サーバー・UDP・センサー／ピン設定
| コマンド | 概要 | `IJM5Stack` 対応 |
| :--- | :--- | :--- |
| [`MJ SVR` (`MJ SERVER`)](#mj-svr-mj-server) | 簡易 Web サーバーを起動（Port 80） | ✅ 対応 |
| [`MJ SVR STOP` (`MJ SERVER STOP`)](#mj-svr-stop-mj-server-stop) | 簡易 Web サーバーを停止 | 🆕✅ 対応 |
| [`MJ VOL`](#mj-vol) | サウンド音量の確認・設定（`0`〜`100`） | 🆕✅ 対応（NVS 保存） |
| [`MJ ROT`](#mj-rot) | 画面の向き（`0..3` / `90..270` / `RESET`）を変更 | 🆕✅ 対応（NVS 保存） |
| [`MJ DISP`](#mj-disp) | LCD 表示モード（`0..3` / `RESET`）を変更 | 🆕✅ 対応 |
| [`MJ SCREEN`](#mj-screen) | 画面の縦横文字数（例: `30 20`, `20 30` / `RESET`）を変更 | 🆕✅ 対応 |
| [`MJ PIN`](#mj-pin) | `OUT`/`IN`/`ANA`/`UART` の GPIO 割り当て変更・確認 | 🆕✅ 対応（NVS 保存） |
| [`MJ RGBPIN`](#mj-rgbpin) | `WS.LED` 出力 GPIO と LED 個数を設定・変更 | 🆕✅ 対応（NVS 保存） |
| [`MJ I2C`](#mj-i2c) | I2C スキャン（`SCAN`）と Grove I2C の有効/無効切替 | 🆕✅ 対応 |
| [`MJ ENV`](#mj-env) | ENV ユニット（DHT12/SHT30/BMP280）の温度・湿度・気圧を取得 | 🆕✅ 対応 |
| [`MJ TCP`](#mj-tcp) | TCP クライアント接続・終了（`MJ TCP CLOSE`） | ✅ 対応 |
| [`MJ UDP START`](#mj-udp-start) | UDP 受信を起動 | ✅ 対応 |
| [`MJ UDP STOP`](#mj-udp-stop) | UDP 受信を停止 | ✅ 対応 |
| [`MJ UDP MSG`](#mj-udp-msg) | 最後のリモート IP/Port に UDP 送信 | ✅ 対応 |
| [`MJ UDP`](#mj-udp) | 指定 IP/Port に UDP 送信 | ✅ 対応 |

### 4. 💾 SPIFFS / microSD 保存・ファイル操作
| コマンド | 概要 | `IJM5Stack` 対応 |
| :--- | :--- | :--- |
| [`MJ SAVE`](#mj-save) | SPIFFS (`/files/`) にプログラム保存 | ✅ 対応 |
| [`MJ LOAD`](#mj-load) | SPIFFS (`/files/`) からプログラム読込 | ✅ 対応 |
| [`MJ DELETE`](#mj-delete) | SPIFFS (`/files/`) のプログラム削除 | ✅ 対応 |
| [`MJ FILES`](#mj-files) | 保存済みプログラムをリスト表示 | ✅ 対応 |
| [`MJ DIR`](#mj-dir) | 保存済みファイル名一覧を表示 | ✅ 対応 |
| [`MJ SDINIT`](#mj-sdinit) | microSD カードを初期化・容量表示 | 🆕✅ 対応（Core/Core2/CoreS3/Cardputer） |
| [`MJ SDSAVE`](#mj-sdsave) | microSD にプログラム保存 | 🆕✅ 対応（Core/Core2/CoreS3/Cardputer） |
| [`MJ SDLOAD`](#mj-sdload) | microSD からプログラム読込 | 🆕✅ 対応（Core/Core2/CoreS3/Cardputer） |
| [`MJ SDDIR` (`MJ SDFILES`)](#mj-sddir-mj-sdfiles) | microSD のファイル一覧表示 | 🆕✅ 対応（Core/Core2/CoreS3/Cardputer） |
| [`MJ SDDEL` (`MJ SDDELETE`)](#mj-sddel-mj-sddelete) | microSD のファイルを削除 | 🆕✅ 対応（Core/Core2/CoreS3/Cardputer） |
| [`MJ SDWRITE`](#mj-sdwrite) | microSD へ 1 行テキスト追記 | 🆕✅ 対応（Core/Core2/CoreS3/Cardputer） |
| [`MJ SDREAD`](#mj-sdread) | microSD からテキスト読出 | 🆕✅ 対応（Core/Core2/CoreS3/Cardputer） |
| [`MJ ICNT` / `MJ INAME`](#mj-icnt--mj-iname) | 本体スロット (1〜19) の保存数・1行目タイトルを取得 | 🆕✅ 対応 |
| [`MJ SCNT` / `MJ SNAME` / `MJ SRUN`](#mj-scnt--mj-sname--mj-srun) | microSD (`/ij/`) のファイル数・タイトル取得・直接実行 | 🆕✅ 対応（Core/Core2/CoreS3/Cardputer） |

### 5. 🕒 RTC / NTP 時刻同期・その他
| コマンド | 概要 | `IJM5Stack` 対応 |
| :--- | :--- | :--- |
| [`MJ SETRTC`](#mj-setrtc) | タイムサーバーから時刻同期 | ✅ 対応 |
| [`MJ GETRTC` / `MJ NTP`](#mj-getrtc--mj-ntp) | 現在日時を取得（`MJ NTP` はエイリアス） | ✅ 対応（🆕 `MJ NTP` 追加） |
| [`MJ UART` / `MJ KBD` / `MJ IJKBD` / `MJ PSUB`](#mj-uart--mj-kbd--mj-ijkbd--mj-psub) | 外付け基板の UART/PS2/USB 切替 | ❌ 対象外（一体型のため不要） |
| [`MJ SLEEP`](#mj-sleep) | ディープスリープ（`0`: 無期限、`1〜4000` 秒でタイマー復帰） | ✅ 対応 |
| [`MJ PMODE` / `DWRT` / `DREAD` / `AWRT` / `AREAD`](#mj-pmode--dwrt--dread--awrt--aread) | ESP-WROOM-02 の GPIO 操作 | ❌ 対象外（本機 `OUT/IN/ANA/PWM` を使用） |

### 6. 🚁 Tello ドローン操作（`TJ` / `FP`）
| コマンド | 概要 | `IJM5Stack` 対応 |
| :--- | :--- | :--- |
| [`TJ INIT` / `TJ START` / `FP INIT` / `FP START`](#tj-init--tj-start--fp-init--fp-start) | Tello 操作を開始（`192.168.10.1:8889`） | ✅ 対応 |
| [`TJ CLOSE`](#tj-close) | Tello 操作を終了 | ✅ 対応 |
| [`TJ STATE`](#tj-state) | Tello の状態を取得（Port 8890） | ✅ 対応 |
| [`TJ RESON` / `TJ RESOFF`](#tj-reson--tj-resoff) | コマンド結果表示 ON / OFF | ✅ 対応 |
| [`TJ Qxxx`](#tj-qxxx) | FP 準拠の Queue コマンド登録・実行 | ✅ 対応 |
| [`TJ xxxx` / `TJ S xxxx` / `FP xxxx`](#tj-xxxx--tj-s-xxxx--fp-xxxx) | Tello コマンド / FP 短縮コマンド送信 | ✅ 対応 |

### 7. ⌨️ BLE キーボード連携（`BJ`）🆕
| コマンド | 概要 | `IJM5Stack` 対応 |
| :--- | :--- | :--- |
| [`BJ` / `BJ STAT` (`STATUS` / `L`)](#bj--bj-stat) | BLE キーボード接続状態・保存先を確認 | 🆕✅ 対応 |
| [`BJ SCAN` (`S`)](#bj-scan) | 周囲の BLE HID キーボードをスキャン | 🆕✅ 対応 |
| [`BJ CONN` (`C`)](#bj-conn) | スキャン番号・アドレス・保存先へ接続 | 🆕✅ 対応 |
| [`BJ DISC` (`D`)](#bj-disc) | 接続中の BLE キーボードを切断 | 🆕✅ 対応 |
| [`BJ FORGET` (`F` / `CLR`)](#bj-forget) | 保存済みペアリング情報を削除（`MJ BT*` エイリアスも可） | 🆕✅ 対応 |

### 8. 🎨 GraphicJack（`GJ` / `PC`）16色グラフィック＆スプライト 🆕
| コマンド | 概要 | `IJM5Stack` 対応 |
| :--- | :--- | :--- |
| [`GJ MODE` / `GJ OFF`](#gj-mode--gj-off) | 16色モード切替（`0`:OFF / `1`:文字重ね / `2`:GFXのみ） | 🆕✅ 対応（LCD搭載機） |
| [`GJ CLS` (`CLEAR`)](#gj-cls--clear) | 16色フレームバッファを指定色で塗りつぶし | 🆕✅ 対応（LCD搭載機） |
| [`GJ PSET` / `LINE` / `BOX` / `CIRCLE` / `TEXT`](#gj-pset--line--box--circle--text) | 256×192 16色基本図形・テキスト描画 | 🆕✅ 対応（LCD搭載機） |
| [`GJ IMAGE` (`IMG`)](#gj-image--img) | 内蔵オリジナル 16色背景 (`0..5`) を描画 | 🆕✅ 対応（LCD搭載機） |
| [`GJ PSPR` / `SPR` / `DEF` / `DSPR`](#gj-pspr--spr--def--dspr) | 16色スプライト（内蔵12種 / フォント / ユーザー定義） | 🆕✅ 対応（LCD搭載機） |
| [`GJ TCOL` (`TXTCOL`)](#gj-tcol--txtcol) | 通常テキスト（`PRINT`）の前景色・背景色を指定 | 🆕✅ 対応（LCD搭載機） |
| [`GJ BORDER` / `SKIN` / `BGIMG` / `TITLE`](#gj-border--skin--bgimg--title) | 外枠色・内蔵スキン(`0..9`)・SPIFFS背景画像・上部タイトル設定 | 🆕✅ 対応（LCD搭載機） |
| [`GJ SCRPOS` / `ZOOM` / `MARGIN` / `GAP`](#gj-scrpos--zoom--margin--gap) | 画面位置・整数倍率・上下左右マージン・パッド隙間(`GAP`)設定 | 🆕✅ 対応（LCD搭載機） |
| [`GJ VLED` / `PAD` / `PADKEY`](#gj-vled--pad--padkey) | 仮想 LED 表示・左右/下部仮想パッド（GB/KBD/CALC/PS）＆キー割当 | 🆕✅ 対応（LCD・タッチ搭載機） |
| [`GJ SAVE` / `RESET`](#gj-save--reset) | 画面テーマ・外枠・仮想パッド設定の NVS 保存／初期化 | 🆕✅ 対応（LCD搭載機） |

---

## 📖 各コマンド詳細

### MJ APC / TJ APC / FP APC
- **`IJM5Stack`**: ✅ 対応（接続成功時に SSID/パスワードを NVS に保存し、次回起動時に自動接続）
- **書式**:
  - `?"MJ APC [<ssid>] [<パスワード>]"`
  - `?"MJ APC [<APリスト番号>] [<パスワード>]"`
- **例**: `?"MJ APC micnet hoge123"` / `?"MJ APC 2 foo987"` / `?"MJ APC"`
- **解説**: 指定した Wi-Fi アクセスポイントに接続します。引数を省略した場合は最後に接続した AP に再接続します。

### MJ APCHEX
- **`IJM5Stack`**: 🆕✅ 対応
- **書式**: `?"MJ APCHEX <hex_ssid> [hex_pass]"`
- **解説**: SSID やパスワードに記号・スペース等が含まれる場合に、16進文字列（HEX）で正確に指定して Wi-Fi 接続します。

### MJ APD / TJ APD / FP APD
- **`IJM5Stack`**: ✅ 対応
- **書式**: `?"MJ APD"`
- **解説**: Wi-Fi 接続を切断します。

### MJ APL / TJ APL / FP APL
- **`IJM5Stack`**: ✅ 対応
- **書式**: `?"MJ APL"`
- **解説**: 周囲の Wi-Fi アクセスポイントをスキャンし、番号付き（0〜9）で一覧表示します。番号は `MJ APC` でそのまま使えます。

### MJ APS / TJ APS / FP APS
- **`IJM5Stack`**: ✅ 対応
- **書式**: `?"MJ APS"` / `?"MJ APS S"`
- **解説**: Wi-Fi 接続状態を確認し、接続中は `1 (<IP>)`、切断中は `0` を返します。`?"MJ APS S"` では接続中の SSID 名のみを返します。

### MJ SSID
- **`IJM5Stack`**: ✅ 対応
- **書式**: `?"MJ SSID [<ssid>]"`
- **解説**: デフォルトの接続先 SSID を設定または表示します。

### MJ PWD
- **`IJM5Stack`**: ✅ 対応
- **書式**: `?"MJ PWD [<パスワード>]"`
- **解説**: デフォルトの接続先パスワードを設定または表示します。

### MJ SOFTAP
- **`IJM5Stack`**: ✅ 対応
- **書式**: `?"MJ SOFTAP [<ssid> <pass>]"`
- **解説**: 本機を SoftAP（親機）モードにします。`pass` は 8文字以上が必要です。引数省略時は現在の SoftAP の SSID と IP を表示します。

### MJ RGA / TJ RGA
- **`IJM5Stack`**: ✅ 対応
- **書式**: `?"MJ RGA <n> <ssid> <pass>"`（`n` = `0`〜`7`）
- **解説**: 最大 8 個（0〜7）のアクセスポイント情報を登録します。

### MJ RGC / TJ RGC
- **`IJM5Stack`**: ✅ 対応
- **書式**: `?"MJ RGC <n>"`
- **解説**: `MJ RGA` で登録した番号 `n` のアクセスポイントに接続します。

### MJ RGL / TJ RGL
- **`IJM5Stack`**: ✅ 対応
- **書式**: `?"MJ RGL"`
- **解説**: `MJ RGA` で登録したアクセスポイント一覧を表示します。

### MJ RGD / TJ RGD
- **`IJM5Stack`**: ✅ 対応
- **書式**: `?"MJ RGD <n>"`
- **解説**: `MJ RGA` で登録した番号 `n` のアクセスポイントを削除します。

### MJ LIP
- **`IJM5Stack`**: ✅ 対応
- **書式**: `?"MJ LIP"`
- **解説**: 現在接続中のローカル IP アドレスを返します。

### MJ MACADDR
- **`IJM5Stack`**: ✅ 対応
- **書式**: `?"MJ MACADDR"`
- **解説**: MAC アドレスを返します。

### MJ MAC
- **`IJM5Stack`**: ✅ 対応
- **書式**: `?"MJ MAC"`
- **解説**: MixJuice 互換形式（`'MAC Address: XX:XX:...`）で MAC アドレスを返します。

### MJ VER
- **`IJM5Stack`**: 🆕✅ 対応
- **書式**: `?"MJ VER"`
- **解説**: バージョン文字列（`1.4.0`）を返します。

### MJ MJVER
- **`IJM5Stack`**: ✅ 対応
- **書式**: `?"MJ MJVER"`
- **解説**: MicJack のバージョン（`MicJack-M5 1.4`）を返します。

### MJ CONF
- **`IJM5Stack`**: 🆕✅ 対応
- **書式**: `?"MJ CONF"`
- **解説**: 機種名、Wi-Fi 接続状態・SSID・IP、BLE 状態、UART/I2C ピン設定、ヒープ残量、および `PINCFG` / `RGBCFG` / `IRCFG` カスタム状態を一覧で返します。

### MJ RESET
- **`IJM5Stack`**: 🆕✅ 対応
- **書式**: `?"MJ RESET"`
- **解説**: ESP32 の前回の起動・リセット原因（`POR (Power On)`, `BROWNOUT (Low Voltage)`, `WDT` 等）を返します。

---

### MJ GET
- **`IJM5Stack`**: ✅ 対応
- **書式**: `?"MJ GET <url>"`
- **例**: `?"MJ GET mj.micutil.com/index.txt"`
- **解説**: HTTP GET 通信を行い、受信したテキストを返します。

### MJ GETS
- **`IJM5Stack`**: ✅ 対応（`WiFiClientSecure::setInsecure()` により自己署名/各種 TLS サイトに対応）
- **書式**: `?"MJ GETS <url>"`
- **解説**: HTTPS GET 通信を行い、受信したテキストを返します。

### MJ GETHOME
- **`IJM5Stack`**: ✅ 対応
- **書式**: `?"MJ GETHOME [<url>]"`
- **解説**: デフォルトページ（初期値 `mj.micutil.com`）を HTTP GET します。引数に URL を渡すと設定を書き換えます。

### MJ GETSHOME
- **`IJM5Stack`**: ✅ 対応
- **書式**: `?"MJ GETSHOME [<url>]"`
- **解説**: `MJ GETHOME` の HTTPS 版です。

### MJ GETLAST
- **`IJM5Stack`**: ✅ 対応
- **書式**: `?"MJ GETLAST"`
- **解説**: 最後にアクセスした URL を再度 HTTP GET します。

### MJ GETSLAST
- **`IJM5Stack`**: ✅ 対応
- **書式**: `?"MJ GETSLAST"`
- **解説**: 最後にアクセスした URL を再度 HTTPS GET します。

### MJ PROXY
- **`IJM5Stack`**: ✅ 対応
- **書式**: `?"MJ PROXY [<プロキシ>[:<ポート番号>]]"`
- **解説**: HTTP/HTTPS 通信時のプロキシを設定・表示します。引数なしで設定をクリアします。

### MJ PORT
- **`IJM5Stack`**: ✅ 対応
- **書式**: `?"MJ PORT [<ポート番号>]"`
- **解説**: 接続ポート番号を設定・表示します。

### MJ POST ...
- **`IJM5Stack`**: ✅ 対応
- **書式**:
  - `?"MJ POST START <url>"`（開始）
  - （送信したい行を `?` や `LIST` で出力）
  - `?"MJ POST END"`（送信実行）
  - `?"MJ POST CANCEL"` / `STOP` / `ESC`（中止）

### MJ POSTS ...
- **`IJM5Stack`**: ✅ 対応
- **書式**: `?"MJ POSTS START <url>"` 〜 `?"MJ POSTS END"`（中止は `POSTS CANCEL/STOP/ESC` も可）
- **解説**: HTTPS で POST 送信を行います。

### MJ PCT
- **`IJM5Stack`**: ✅ 対応
- **書式**: `?"MJ PCT [<コンテントタイプ>]"`
- **例**: `?"MJ PCT application/json"`
- **解説**: POST 送信時の Content-Type を指定します。

### MJ GKP
- **`IJM5Stack`**: ✅ 対応（HTTPS 経由 `https://kidspod.club/mj/<ID>`）
- **書式**: `?"MJ GKP <ID>"`
- **例**: `?"MJ GKP 2249"`
- **解説**: [kidspod.club](https://kidspod.club/) から指定 ID のプログラムを取得します。

### MJ PKP
- **`IJM5Stack`**: ✅ 対応（HTTPS 経由 `https://kidspod.club/mj/<ID>`）
- **書式**: `?"MJ PKP <ID>"`
- **解説**: kidspod.club へプログラムを POST 送信します（内部で `LIST` を自動出力します）。

### MJ GSP
- **`IJM5Stack`**: 🆕✅ 対応（HTTPS 経由 `https://micutil.github.io/IJM5Stack/samples/`）
- **書式**: `?"MJ GSP [<サンプル名>]"`
- **例**: `?"MJ GSP"`（一覧表示）/ `?"MJ GSP lchika"`（サンプル読込）
- **解説**: GitHub 上の公式サンプル集から指定したサンプルプログラム（`.bas`）をダウンロードして読み込みます。引数を省略すると利用可能なサンプル一覧（`index.txt`）をコメント行として表示します。

### MJ EXTLCD
- **`IJM5Stack`**: 🆕✅ 対応（`*_ili9341` 外付け液晶対応版のみ）
- **書式**: `?"MJ EXTLCD [<0|1|2|3|4|5>]"`
- **解説**: 外付け SPI 液晶のドライバ（`0`: ILI9341 320×240 / `1`: ST7796 480×320 / `2`: ILI9488 480×320 18bit / `3`: ST7789 240×320 / `4`: ST7789 反転 240×320 / `5`: ST7796 反転 480×320）を切り替え、NVS に保存して再起動します。引数省略時は現在の設定番号を表示します。

### MJ EXTLCDPIN
- **`IJM5Stack`**: 🆕✅ 対応（`*_ili9341` 外付け液晶対応版のみ・NVS 自動保存）
- **書式**: `?"MJ EXTLCDPIN [STD|OUT|<sck> <mosi> <dc> <cs> <rst> [bl]]"`（`0`/`1` でも指定可）
- **解説**: 外付け SPI 液晶の配線ピンを標準構成（`STD`/`0`）、IchigoJam-T コネクタ **`OUT1..OUT5`**（`OUT`/`1`）、または **任意の GPIO＋バックライトピン（`bl`）** へ切り替え、NVS に保存して再起動します（例：`?"MJ EXTLCDPIN 18 23 2 15 4 32"`）。使用中の GPIO（`DC=GPIO2` や `BL` 等）は `LED` / `OUT` 等からの上書きから自動保護されます。引数省略時は現在のモードと GPIO 番号を表示します。

### MJ TOUCH
- **`IJM5Stack`**: 🆕✅ 対応（Core2 / CoreS3 内蔵タッチ、および `MJ TOUCHPIN` 有効化時の外付け XPT2046）
- **書式**: `?"MJ TOUCH"`
- **解説**: 現在のタッチ押下状態と画面ピクセル座標をコメント行 `'1,<x>,<y>`（未押下時は `'0,0,0`）として返します。BASIC からは **`ANA(10)`（押下 `0/1`）・`ANA(11)`（X px）・`ANA(12)`（Y px）・`ANA(13)`（文字桁 `0..31`）・`ANA(14)`（文字行 `0..23`）** でも高速に読み取れます（描画余白・拡大率・画面回転に自動追従）。

### MJ TOUCHPIN
- **`IJM5Stack`**: 🆕✅ 対応（`*_ili9341` 外付け液晶対応版のみ・NVS 自動保存）
- **書式**: `?"MJ TOUCHPIN [<cs> <irq> <miso> [sd_cs] | OFF]"`
- **解説**: 液晶と SPI（`SCK`/`MOSI`）を共有する外付け抵抗膜式タッチコントローラ **XPT2046** のピンを設定し、NVS に保存して再起動します。`T_IRQ` を繋がない場合は `-1` を指定でき、同一 SPI バス上に SD カード（`sd_cs`）がある場合は未使用時に HIGH 固定して干渉を防ぎます（例：`?"MJ TOUCHPIN 14 27 19 13"`、`OFF` で無効化）。

### MJ TOUCHCAL
- **`IJM5Stack`**: 🆕✅ 対応（`*_ili9341` 外付け液晶対応版・`MJ TOUCHPIN` 有効時・NVS 自動保存）
- **書式**: `?"MJ TOUCHCAL [RESET]"`
- **解説**: 画面の四隅に順に表示される矢印をタッチして、XPT2046 タッチパネルの 4 点キャリブレーションを実行し、補正データを NVS に保存します。`RESET` を指定すると保存済みキャリブレーションを消去して初期値に戻し再起動します。

### MJ IR
- **`IJM5Stack`**: 🆕✅ 対応（RMT 38kHz / 40kHz 変調：NEC / AEHA / SONY / RAW 送受信・学習再生、ピン設定は NVS 自動保存）
- **書式**:
  - `?"MJ IR"`：現在の IR TX/RX ピン・反転設定・最後に送受信したフレームを表示
  - `?"MJ IR <hex>"` / `?"MJ IR NEC <hex>"`：32bit NEC 送信（例：`?"MJ IR 20DF10EF"`）
  - `?"MJ IR NEC2 <addrHex> <cmdHex>"`：8bit アドレス・8bit コマンドから自動反転補完して NEC 送信（例：`?"MJ IR NEC2 00 45"`）
  - `?"MJ IR AEHA <hexBytes>"`：家電製品協会（AEHA）形式（1〜24バイト）を送信（例：`?"MJ IR AEHA 0220E00400000006"`）
  - `?"MJ IR SONY <hex> [<12|15|20>]"`：SONY SIRC（40kHz / 12・15・20bit）を送信（例：`?"MJ IR SONY A90 12"`）
  - `?"MJ IR RAW <m0> <s0> ..."`：マイクロ秒単位の Mark/Space パルス列（38kHz、最大 34 ペア）を直接送信
  - `?"MJ IR RX [<timeout_ms>]"`：赤外線を受信待機（初期値 `3000`ms、`100〜10000`ms）。受信時は自動判別して `'IR NEC <hex>` / `'IR AEHA <hex>` / `'IR SONY <hex> <bits>` / `'IR RAW <cnt> (<m0>,<s0>)`（未受信時は `'IR NONE`）を出力し、そのまま再送できるようフレームを記憶
  - `?"MJ IR REPLAY"`：直前に `MJ IR RX` または送信で記憶したフレーム（最大 196 パルス）をそのまま再送信（学習リモコン用途）
  - `?"MJ IR GROVE"`：Grove Port.A ピン（`TX=SDA(黄線) / RX=SCL(白線)`）を `Unit IR (U002)` 用に設定し NVS 保存（I2C 使用時は保護エラー → 先に `?"MJ I2C OFF"`）
  - `?"MJ IR PIN <tx> [<rx> [<inv>]]"`：任意の TX/RX ピンおよび論理反転（`0/1`、無効化 `-1`）を設定し NVS 保存
  - `?"MJ IR DEFAULT"`（`RESET`）：機種デフォルトの内蔵 IR ピンに戻し NVS カスタム設定を消去
- **解説**: 内蔵 IR 搭載機種（Atom Lite/Matrix `G12`, AtomS3 `G4`, StickC/Plus `G9(反転)`, StickC Plus2 `G19`, StickS3 `TX=G46/RX=G42`, Cardputer/Adv `G44`）では設定不要でそのまま送信でき、StickS3 内蔵受信や Grove `Unit IR (U002)` 等を使うと家電リモコンの受信学習・再送信も行えます。

### MJ QGKP / MJ QPKP / MJ QSEND
- **`IJM5Stack`**: ❌ 対象外（IchigonQuest 専用機能）

### MJ SPW
- **`IJM5Stack`**: ✅ 対応
- **書式**: `?"MJ SPW [<文字遅延ms>] [<改行遅延ms>]"`
- **解説**: GET 受信文字の転送遅延（デフォルト: 文字=20ms, 改行=30ms）を設定します。引数なしでデフォルトに戻します。

---

### MJ SVR (`MJ SERVER`)
- **`IJM5Stack`**: ✅ 対応
- **書式**: `?"MJ SVR"` / `?"MJ SERVER"`
- **解説**: ポート 80 で簡易 Web サーバーを起動します（`http://<IP>/?<コマンド>` でブラウザから操作可能）。

### MJ TCP
- **`IJM5Stack`**: ✅ 対応
- **書式**: `?"MJ TCP <host> <port>"` / `?"MJ TCP CLOSE"`
- **解説**: 指定したホスト・ポートへ TCP クライアント接続します。接続中に `?"..."` で送信するとそのまま TCP へ送られ、サーバーから受信したデータは入力バッファへ届きます（`MJ TCP CLOSE` で切断）。

### MJ UDP START
- **`IJM5Stack`**: ✅ 対応
- **書式**: `?"MJ UDP START [<localport>]"`（省略時は `20001`）
- **解説**: UDP 受信を開始します。

### MJ UDP STOP
- **`IJM5Stack`**: ✅ 対応
- **書式**: `?"MJ UDP STOP"`
- **解説**: UDP 受信を停止します。

### MJ UDP MSG
- **`IJM5Stack`**: ✅ 対応
- **書式**: `?"MJ UDP MSG <msg>"`
- **解説**: 最後に使ったリモート IP / ポートに UDP メッセージを送信します。

### MJ UDP
- **`IJM5Stack`**: ✅ 対応
- **書式**: `?"MJ UDP [<RemoteIP> <RemotePort>] <msg>"`
- **例**: `?"MJ UDP 192.168.10.1 8889 hoge"`
- **解説**: 指定した IP・ポートへ UDP 送信します。

---

### MJ SAVE
- **`IJM5Stack`**: ✅ 対応（内蔵 SPIFFS `/files/` に保存）
- **書式**: `?"MJ SAVE [<n|名前>]"`（省略時は `0`）
- **解説**: 現在のプログラムをテキスト形式で SPIFFS の `/files/` に保存します。

### MJ LOAD
- **`IJM5Stack`**: ✅ 対応（内蔵 SPIFFS `/files/` から読込）
- **書式**: `?"MJ LOAD [<n|名前>]"`（省略時は `0`）
- **解説**: 保存されたファイルを読み込みます。

### MJ DELETE
- **`IJM5Stack`**: ✅ 対応
- **書式**: `?"MJ DELETE [<n|名前>]"`
- **解説**: `/files/` 内の指定ファイルを削除します。

### MJ FILES
- **`IJM5Stack`**: ✅ 対応
- **書式**: `?"MJ FILES [[<A>,]<B>]"`
- **解説**: `/files/` 内の 0〜32 番（または指定範囲）に保存されたプログラムをリスト表示します。

### MJ DIR
- **`IJM5Stack`**: ✅ 対応
- **書式**: `?"MJ DIR [<path>]"`
- **解説**: SPIFFS 内のファイル名一覧を表示します。

---

### MJ SETRTC
- **`IJM5Stack`**: ✅ 対応
- **書式**: `?"MJ SETRTC [<time server>]"`
- **解説**: タイムサーバー（省略時 `ntp.jst.mfeed.ad.jp` / `pool.ntp.org`）と時刻同期します。

### MJ GETRTC / MJ NTP
- **`IJM5Stack`**: ✅ 対応（🆕 `MJ NTP` エイリアスを追加）
- **書式**: `?"MJ GETRTC [<n>]"` / `?"MJ NTP"`
- **引数 `<n>`**:
  - `0`（または省略）: 日時（例 `2026/12/01 08:30:00`）
  - `1`: 年 / `2`: 月 / `3`: 日 / `4`: 時 / `5`: 分 / `6`: 秒 / `7`: 曜日（0=日〜6=土） / `8`: 日付 / `9`: 時刻

### MJ UART / MJ KBD / MJ IJKBD / MJ PSUB
- **`IJM5Stack`**: ❌ 対象外
- **理由**: 外付け MicJack 基板と IchigoJam 間の通信方式（UART / PS/2 キーボード / USBシリアルブリッジ）を切り替えるコマンドのため、マイコンと Wi-Fi が 1 チップ化された `IJM5Stack` では不要です。

### MJ SLEEP
- **`IJM5Stack`**: ✅ 対応
- **書式**: `?"MJ SLEEP [<秒>]"`（`0`＝無期限、`1〜4000` 秒でタイマー復帰）
- **解説**: ESP32 のディープスリープ（`esp_deep_sleep_start()`）へ移行します（`SLEEP` 単独時は無期限スリープ、秒数指定時はタイマーで再起動復帰）。

### MJ PMODE / DWRT / DREAD / AWRT / AREAD
- **`IJM5Stack`**: ❌ 対象外
- **理由**: 外付け ESP-WROOM-02 の GPIO を操作するコマンドのため、`IJM5Stack` では IJM5Stack 標準の `OUT` / `IN` / `ANA` / `PWM` を使用してください。

---

### TJ INIT / TJ START / FP INIT / FP START
- **`IJM5Stack`**: ✅ 対応
- **書式**: `?"TJ INIT"` / `?"TJ START"` / `?"FP INIT"` / `?"FP START"`
- **解説**: Tello（`192.168.10.1:8889`）への UDP 接続を開始し、`command` を送信します。

### TJ CLOSE
- **`IJM5Stack`**: ✅ 対応
- **書式**: `?"TJ CLOSE"`
- **解説**: Tello 操作用 UDP を終了します。

### TJ STATE
- **`IJM5Stack`**: ✅ 対応
- **書式**: `?"TJ STATE"`
- **解説**: Tello からのステータス情報（Port 8890）を受信して表示します。

### TJ RESON / TJ RESOFF
- **`IJM5Stack`**: ✅ 対応
- **書式**: `?"TJ RESON"` / `?"TJ RESOFF"`
- **解説**: Tello からの応答メッセージを自動表示するか（ON/OFF）を切り替えます。

### TJ Qxxx
- **`IJM5Stack`**: ✅ 対応
- **書式**: `?"TJ Q<コマンド>"` / `?"TJ QRUN"` / `?"TJ QCLR"`
- **解説**: キューに Tello コマンドを蓄積し、`TJ QRUN` で一括送信、`TJ QCLR` でクリアします。

### TJ xxxx / TJ S xxxx / FP xxxx
- **`IJM5Stack`**: ✅ 対応
- **書式**: `?"TJ <cmd>"` / `?"TJ S <cmd>"`（応答待ちあり）/ `?"FP <cmd>"`
- **解説**: Tello SDK コマンド（`takeoff`, `land`, `left 50` 等）および FruitPunch 短縮記法（`TO`, `LD`, `EM`, `U/D/F/B/L/R`, `TR/TL`, `FL`）を送信します。

---

### MJ SVR STOP (`MJ SERVER STOP`)
- **`IJM5Stack`**: 🆕✅ 対応
- **書式**: `?"MJ SVR STOP"` / `?"MJ SERVER STOP"`
- **解説**: `MJ SVR` で起動した簡易 Web サーバー（および自動起動した SoftAP）を停止します。

### MJ VOL
- **`IJM5Stack`**: 🆕✅ 対応
- **書式**: `?"MJ VOL"` / `?"MJ VOL <0..100>"`
- **解説**: `BEEP` / `PLAY` の音量を `0`（消音）〜`100`（最大）で設定・取得します（初期値 `13`、NVS 保存）。

### MJ ROT
- **`IJM5Stack`**: 🆕✅ 対応（NVS 自動保存）
- **書式**: `?"MJ ROT"` / `?"MJ ROT <0..3|90|180|270>"` / `?"MJ ROT RESET"`
- **解説**: LCD の表示向きを変更し、NVS に保存します（`RESET` / `DEFAULT` で機種デフォルトへ復帰）。

### MJ DISP
- **`IJM5Stack`**: 🆕✅ 対応
- **書式**: `?"MJ DISP"` / `?"MJ DISP <0..3> [<rot>]"` / `?"MJ DISP RESET"`
- **解説**: LCD のフォントと表示モード（`0`: Font0 全体フィット、`1`: 8×8 全体フィット、`2`: 8×8 1倍〜整数追従、`3`: 8×8 2倍以上整数追従）を切り替えます。第2引数で回転 `<rot>` も同時指定できます。

### MJ SCREEN
- **`IJM5Stack`**: 🆕✅ 対応
- **書式**: `?"MJ SCREEN"` / `?"MJ SCREEN <幅 4..64> <高さ 4..48>"` / `?"MJ SCREEN RESET"`
- **解説**: VRAM（768 バイト）の範囲内（`幅 × 高さ <= 768`）で、IchigoJam 画面の縦横文字数を変更します（例：480×320 横画面向けの `?"MJ SCREEN 30 20"`、320×480 縦画面向けの `?"MJ SCREEN 20 30"`）。`RESET` / `0` で標準 `32×24` に戻ります。

### MJ PIN
- **`IJM5Stack`**: 🆕✅ 対応（NVS 自動保存）
- **書式**:
  - `?"MJ PIN"`：現在の `OUT1..6`, `IN1..4`, `ANA0..5`, `UART` の GPIO 割り当てを表示
  - `?"MJ PIN OUT1 25 IN1 32 ANA0 33 UART 22 19"`：任意のキーと GPIO 番号を組み合わせて割り当て変更（`OUT1..6`, `IN1..4`, `ANA0..5`, `UART <tx> <rx>`）
  - `?"MJ PIN RESET"`（`DEFAULT`）：機種デフォルトのピン割り当てに戻し NVS 設定を消去
- **解説**: 使用できないピン（SPI Flash / USB-CDC / 入力専用ピンへの出力 / ADC 非対応ピンへの `ANA` 指定）や `EXTLCD` / `IR` / `RGBPIN` 等との衝突は自動チェックされ、エラーで保護されます。

### MJ RGBPIN
- **`IJM5Stack`**: 🆕✅ 対応（NVS 自動保存）
- **書式**: `?"MJ RGBPIN"` / `?"MJ RGBPIN <gpio> <count> [<gpio2> <count2>]"` / `?"MJ RGBPIN RESET"`
- **解説**: `WS.LED` の出力先 GPIO と LED 個数（最大 2 系統・計 300 個まで）を設定し NVS に保存します（`RESET` / `DEFAULT` / `OFF` / `0` で標準へ復帰）。

### MJ I2C
- **`IJM5Stack`**: 🆕✅ 対応
- **書式**: `?"MJ I2C"` / `?"MJ I2C SCAN"` / `?"MJ I2C OFF"` / `?"MJ I2C ON"`
- **解説**: `SDA` / `SCL` 上の I2C デバイスをスキャン（`0x03〜0x77`）します。CardKB 等を使わず Grove ポートを `MJ IR GROVE` や `OUT`/`IN` に使いたい場合は `?"MJ I2C OFF"` で解放し、復帰する際は `?"MJ I2C ON"` を実行します。

### MJ ENV
- **`IJM5Stack`**: 🆕✅ 対応（DHT12 `0x5C` / SHT30 `0x44` / BMP280 `0x76` 自動判定）
- **書式**: `?"MJ ENV"` / `?"MJ ENV [T|H|P|T10|H10|P1]"`（`1`〜`6` も可）
- **解説**: Grove I2C に接続された M5Stack ENV ユニット（初代 `DHT12+BMP280` 等）から温度（℃）・湿度（%）・気圧（hPa）を読み取ります。引数なしでは `'ENV T=24.5C H=48.2% P=1013.2hPa` を出力し、`T`/`H`/`P`（個別値）または `T10`/`H10`/`P1`（0.1 倍等の整数表記）で単一項目を取得できます。

### MJ FACES
- **`IJM5Stack`**: 🆕✅ 対応（M5Stack Core・NVS 自動保存）
- **書式**: `?"MJ FACES [KBD|GB|GBKEY|OFF|STAT]"`
- **解説**: M5Stack Core に装着した FACES パネル（I2C `0x08` + 割込み `GPIO 5`）の動作モードを切り替えます。
  - `KBD`（初期値、`QWERTY`/`CALC`/`1`）：FACES QWERTY / Calculator のキー入力を受信（`Alt+0` / `0xAF` 等も `ESC` として認識）
  - `GB`（`GAMEBOY`/`2`）：GameBoy パネルの上下左右を `!IN(1..4)`、A・START を `BTN()` に割り当て
  - `GBKEY`（`GBK`/`3`）：`GB` のボタン反映に加え、カーソルキー・`Space`(A)・`B`(B)・`Z`(SELECT)・`Enter`(START) のキー入力も送信
  - `OFF`（`0`）：`0x08` パネルを無効化し、`GPIO 5`（`OUT2` 等）を解放
  - `STAT`（または引数なし）：現在のモードと `0x08` / `0x5E` 認識状態を表示
  - ※ FACES Joystick（`0x5E`）はモードに関係なく接続時に自動認識され、`ANA(0)`=X、`ANA(1)`=Y、`!IN(2)`/`BTN()`=押込ボタンへ割り当てられます。

### BJ / BJ STAT（`MJ BTL`）
- **`IJM5Stack`**: 🆕✅ 対応
- **書式**: `?"BJ"` / `?"BJ STAT"` / `?"BJ STATUS"` / `?"BJ L"`
- **解説**: BLE キーボードの現在の接続状態（`CONNECTED` / `DISCONNECTED`）と NVS 保存済みアドレスを表示します。

### BJ SCAN
- **`IJM5Stack`**: 🆕✅ 対応
- **書式**: `?"BJ SCAN"` / `?"BJ S"`
- **解説**: 周囲の BLE デバイス（HID サービス `0x1812` 等）を 4 秒間スキャンし、番号付き（`0:`, `1:`...）で一覧表示します。

### BJ CONN
- **`IJM5Stack`**: 🆕✅ 対応
- **書式**: `?"BJ CONN [<番号|MACアドレス>]"` / `?"BJ C [<番号|MACアドレス>]"`
- **例**: `?"BJ CONN 0"` / `?"BJ CONN"`
- **解説**: スキャン番号または MAC アドレスを指定して BLE キーボードに接続し、アドレスを NVS に保存します（以降は起動時に自動再接続）。引数省略時は保存済みアドレスへ再接続します。

### BJ DISC
- **`IJM5Stack`**: 🆕✅ 対応
- **書式**: `?"BJ DISC"` / `?"BJ D"`
- **解説**: 接続中の BLE キーボードを切断し、自動再接続を一時停止します。

### BJ FORGET
- **`IJM5Stack`**: 🆕✅ 対応
- **書式**: `?"BJ FORGET"` / `?"BJ F"` / `?"BJ CLR"`
- **解説**: BLE キーボードを切断し、NVS に保存されたペアリングアドレスを消去します（※`MJ BTS` / `MJ BTC` / `MJ BTD` / `MJ BTF` / `MJ BTL` エイリアスもそれぞれ `BJ SCAN` / `CONN` / `DISC` / `FORGET` / `STAT` として利用できます）。

> **Bluetooth Classic 専用製品について**: Bluetooth 5.0 / 5.1 表記のキーボードであっても、**Bluetooth Classic（BR/EDR HID）側のみ** を使用し **BLE（HOGP）アドバタイズを出していない製品**（例：`iClever IC-BK08` など）は、`BJ SCAN` に表示されず接続できません。
> **実機での BLE キーボード接続確認例**（相性により接続できない製品もあります）:
> - ✅ **接続確認済み**: [BLE キーボード（Amazon `B0DJLS8SZC`）](https://www.amazon.co.jp/dp/B0DJLS8SZC)、Buffalo `BSKBB345BK`
> - ❌ **接続不可を確認**: `AlldGuo KYC-030`（[Amazon `B0HQ5QLR3W`](https://www.amazon.co.jp/dp/B0HQ5QLR3W) — `err=13` 接続タイムアウト）

---

### MJ SDINIT
- **`IJM5Stack`**: 🆕✅ 対応（M5Stack Core / Core2 / CoreS3 / M5Cardputer / M5Cardputer-Adv）
- **書式**: `?"MJ SDINIT"`
- **解説**: microSD カードを初期化（または再マウント）し、カード容量を `'SD OK (<MB>MB)` として返します。

### MJ SDSAVE
- **`IJM5Stack`**: 🆕✅ 対応（M5Stack Core / Core2 / CoreS3 / M5Cardputer / M5Cardputer-Adv）
- **書式**: `?"MJ SDSAVE [<番号|ファイル名>]"`（省略時は `0` → `/0.txt`）
- **例**: `?"MJ SDSAVE game"`（`/game.txt` へ保存）/ `?"MJ SDSAVE /bas/test.bas"`
- **解説**: 現在の BASIC プログラムを microSD カードにテキスト形式で保存します（拡張子省略時は `.txt`）。

### MJ SDLOAD
- **`IJM5Stack`**: 🆕✅ 対応（M5Stack Core / Core2 / CoreS3 / M5Cardputer / M5Cardputer-Adv）
- **書式**: `?"MJ SDLOAD [<番号|ファイル名>]"`（省略時は `0`）
- **解説**: microSD カードからプログラムを読み込み、`NEW` してから展開します。

### MJ SDDIR (`MJ SDFILES`)
- **`IJM5Stack`**: 🆕✅ 対応（M5Stack Core / Core2 / CoreS3 / M5Cardputer / M5Cardputer-Adv）
- **書式**: `?"MJ SDDIR [<パス>]"` / `?"MJ SDFILES [<パス>]"`（省略時は `/`）
- **解説**: microSD カード内のファイル・ディレクトリ一覧とサイズを表示します。

### MJ SDDEL (`MJ SDDELETE`)
- **`IJM5Stack`**: 🆕✅ 対応（M5Stack Core / Core2 / CoreS3 / M5Cardputer / M5Cardputer-Adv）
- **書式**: `?"MJ SDDEL [<番号|ファイル名>]"` / `?"MJ SDDELETE [<番号|ファイル名>]"`
- **解説**: microSD カード上の指定ファイルを削除します。

### MJ SDWRITE
- **`IJM5Stack`**: 🆕✅ 対応（M5Stack Core / Core2 / CoreS3 / M5Cardputer / M5Cardputer-Adv）
- **書式**: `?"MJ SDWRITE <ファイル名> <テキスト>"`
- **例**: `?"MJ SDWRITE log.csv ";A;",";B`
- **解説**: microSD カードの指定ファイル末尾に 1 行テキストを追記します（データロガー用途に最適）。

### MJ SDREAD
- **`IJM5Stack`**: 🆕✅ 対応（M5Stack Core / Core2 / CoreS3 / M5Cardputer / M5Cardputer-Adv）
- **書式**: `?"MJ SDREAD <ファイル名>"`
- **解説**: microSD カードの指定ファイル内容を `'` コメント行として 1 行ずつ返します（`NEW` せずにプログラムから `INPUT` / `INKEY()` で読み取れます）。

### MJ ICNT / MJ INAME
- **`IJM5Stack`**: 🆕✅ 対応
- **書式**: `?"MJ ICNT"` / `?"MJ INAME <インデックス>"`
- **解説**: 本体内蔵スロット（`1〜19`、NVS/SPIFFS）の保存済みプログラム数を `64 + 件数` の文字として `INKEY()` で返します。`MJ INAME <idx>` は `idx` 番目の保存済みプログラムのスロット番号（`64 + スロット`）と 1 行目タイトル（`'タイトル`）を返します（自動ランチャー連携用）。

### MJ SCNT / MJ SNAME / MJ SRUN
- **`IJM5Stack`**: 🆕✅ 対応（M5Stack Core / Core2 / CoreS3 / M5Cardputer / M5Cardputer-Adv）
- **書式**: `?"MJ SCNT"` / `?"MJ SNAME <インデックス>"` / `?"MJ SRUN <番号またはファイル名>"`（`MJ SDRUN` も可）
- **解説**: microSD の `/ij/` フォルダ（存在しない場合は `/files/`）内の `.bas` / `.txt` ファイル（`.` で始まる隠しファイルは除外）の件数・タイトル（1 行目 `'タイトル` またはファイル名）を取得します。`MJ SRUN` は指定ファイルを `NEW` して読み込み、そのまま自動 `RUN` します。

---

## 🎨 GraphicJack（`GJ` / `PC`）16色グラフィック＆スプライト 🆕

`?"GJ ..."`（PanCake 互換エイリアス `?"PC ..."` も可）で、256×192 ピクセル・16色パレットのグラフィック描画とチラつかないスプライト（最大 16 個）が使えます。普段はメモリを一切消費せず、最初に `GJ` を呼んだときのみオンデマンドで 24KB のフレームバッファを確保します。

> **16色パレット番号**（`0..15` または `00..0F` / `A..F`）:  
> `0`:黒(`#000000`) / `1`:白(`#FFFFFF`) / `2`:赤(`#E31B29`) / `3`:桃(`#FF688B`) / `4`:橙(`#F27E30`) / `5`:黄(`#FFCB3D`) / `6`:薄茶(`#FFDEA9`) / `7`:茶(`#6B4A2B`) / `8`:黄緑(`#91CA18`) / `9`:緑(`#1C4D37`) / `A(10)`:水(`#43AFD7`) / `B(11)`:青(`#264AD0`) / `C(12)`:濃紺(`#1A2466`) / `D(13)`:青紫(`#6337BB`) / `E(14)`:赤紫(`#B23FAB`) / `F(15)`:灰(`#CCCCCC`)  
> パレットファイル: [GIMP / Aseprite 用 (.gpl)](docs/palettes/ij_gj_16colors.gpl) / [JASC-PAL (.pal)](docs/palettes/ij_gj_16colors.pal)
>
> ![GraphicJack 16色パレット](images/gj_palette.png)

### GJ MODE / GJ OFF
- **書式**: `?"GJ MODE <0|1|2>"` / `?"GJ OFF"`
- **解説**: `MODE 0` は 24KB のメモリを保持したまま通常のモノクロテキスト表示に戻します（スプライトも非表示になります。Wi-Fi/BLE 併用時にランチャーへ戻る場合など、再確保せずにカラー表示へ戻したいときに推奨）。`OFF` は 24KB のメモリを完全に解放して通常表示に戻ります。`1` は 16色グラフィックの上に IchigoJam の文字を透過重ね合わせ（デフォルト）、`2` はグラフィックのみ表示します。

### GJ CLS / CLEAR
- **書式**: `?"GJ CLS [<色>]"` / `?"GJ CLEAR [<色>]"`
- **解説**: 256×192 画面全体を指定色（省略時は `0` 黒）で塗りつぶします。

### GJ PSET / LINE / BOX / CIRCLE / TEXT
- **書式**:
  - `?"GJ PSET <x> <y> [<色>]"`（`DOT` も可）
  - `?"GJ LINE <x1> <y1> <x2> <y2> [<色>]"`
  - `?"GJ BOX <x1> <y1> <x2> <y2> [<色>] [<塗りつぶし 0|1>]"`（`RECT` も可）
  - `?"GJ CIRCLE <x> <y> <r> [<色>] [<塗りつぶし 0|1>]"`
  - `?"GJ TEXT <x> <y> <色> <文字列...>"`
- **解説**: 各種 16色図形と文字を描画します。

### GJ IMAGE / IMG
- **書式**: `?"GJ IMAGE <0..5>"`（`IMG` も可）
- **解説**: IJM5Stack オリジナルの 16色背景イラスト（`0`:イチゴ夜空 / `1`:青空と富士山 / `2`:サーキット / `3`:夕焼けビーチ / `4`:宇宙空間 / `5`:深海とサンゴ）を描画します。
- **オリジナル背景を描く際の注意（サイズ・色・仕様）**:
  - **解像度・色数**: **256×192 ピクセル**・**16色固定パレット**（`0..15` / `0..F`、任意の RGB 色変更や半透明は不可）。
  - **外部画像ファイル**: 現バージョンでは SD / SPIFFS からのゲーム背景画像読み込みには未対応です（次回バージョンで対応予定）。独自の背景を描きたい場合は、`?"GJ CLS <色>"` のあと `PSET` / `LINE` / `BOX` / `CIRCLE` / `TEXT` を組み合わせて描画してください。

### GJ PSPR / SPR / DEF / DSPR
- **書式**:
  - `?"GJ PSPR <id 0..15> <x> <y> <番号 0..11> [<拡大 1..4>]"`（`ISPR` も可、番号 `-1` で非表示）
  - `?"GJ SPR <id 0..15> <x> <y> [<文字コード>] [<色>] [<拡大 1..4>]"`
  - `?"GJ DEF <slot 0..7> <64桁16進数>"` ＋ `?"GJ DSPR <id 0..15> <x> <y> <slot> [<拡大 1..4>]"`
- **解説**: 背景の上に最大 16 個のスプライトを重ねて表示します。`PSPR` は内蔵 16色ドット絵 12種（0:イチゴちゃん, 1:ロボット, 2:ロケット, 3:車, 4:UFO, 5:コイン, 6:ダイヤ, 7:ハート, 8:モンスター, 9:爆発, 10:熱帯魚, 11:スター）、`SPR` は IchigoJam フォント/PCG を単色指定、`DEF`+`DSPR` は独自の 8×8 16色ドット絵を定義して表示できます。

![GJ PSPR 内蔵16色スプライト一覧](images/gj_pspr_list.png)

- **オリジナルスプライト（`DEF` / `DSPR`）の作り方と注意**:
  - **サイズ**: **8×8 ピクセル固定**です。表示時に `DSPR` の `<拡大>` で **`1`〜`4` 倍（`8×8`〜`32×32`）** まで整数倍に拡大できます（16×16 の専用データ等は不可）。
  - **色数と透明色**: 上記 16色固定パレット（`0..9`, `A..F` / `a..f`）を使用します。**色番号 `0` は常に「透明」として扱われる**ため、不透明な黒を使いたい場合は濃紺（`C`）などで代用してください。
  - **データ形式（64桁の16進数）**: 左上から右へ 1行 8文字 × 8行 ＝ **64文字の16進数**を空白なしで指定します（`slot` は `0..7` の 8個まで、64文字未満の場合は残りが `0`=透明になります）。
  - **作り方例（8×8 のハートを作る場合）**:
    1. 8×8 のマス目に色番号（`0`=透明、`2`=赤、`3`=桃、`1`=白）を並べます：
       ```text
       02200220  ← 1行目
       23322322  ← 2行目
       23122222  ← 3行目
       22222222  ← 4行目
       02222220  ← 5行目
       00222200  ← 6行目
       00022000  ← 7行目
       00000000  ← 8行目
       ```
    2. 8行を1列につなげて 64文字にし、`GJ DEF` で登録して `GJ DSPR` で表示します（文字数制限を避けるため、2行に分けて文字列連結しても OK です）：
       ```basic
       10 ?"GJ DEF 0 0220022023322322231222222222222202222220002222000002200000000000"
       20 ?"GJ DSPR 0 120 88 0 3"
       ```
  - **同時表示数・重なり順**: `PSPR` / `SPR` / `DSPR` 合計で **最大 16個（`id 0..15`）**、番号の大きい `id` が手前に表示されます。

### GJ TCOL / TXTCOL
- **書式**: `?"GJ TCOL <前景色 0..15|-1> [<背景色 0..15|-1>]"`（`TXTCOL` も可）
- **解説**: 通常の IchigoJam テキスト表示（`PRINT` / `?"..."`）の前景色と背景色を 16色パレットで指定します（24KB フレームバッファ不要）。`?"GJ TCOL -1"` または引数なしで標準の白／黒に戻ります。

### GJ BORDER / SKIN / BGIMG / TITLE
- **書式**:
  - `?"GJ BORDER <色 0..15|#RRGGBB|0xRRGGBB|-1>"`（`FRAME` も可）
  - `?"GJ SKIN <0..9|キーワード>"`
  - `?"GJ BGIMG <SPIFFSパス|OFF>"`
  - `?"GJ TITLE <タイトル文字列|OFF>"`
- **解説**: IchigoJam 画面の周囲に余白がある LCD で外枠を装飾します（24KB フレームバッファ不要）。
  - `BORDER`: 外枠の背景色を指定します（`-1` / `OFF` で標準またはスキンの初期色）。
  - `SKIN`: 内蔵フレームを表示します（キーワード指定も可）：
    - `0` (`OFF`): なし
    - `1` (`POCKET`): ポケットゲーム機風（濃紺）
    - `2` (`MONITOR` / `CRT`): レトロモニター風
    - `3` (`GW`): クラシック赤×ゴールド携帯機風
    - `4` (`WIDE`): ワイドゴールド×ワインレッド風
    - `5` (`GG`): チャコールグレー・ワイド携帯機風
    - `6` (`GB`): オフホワイト縦型レトロ携帯機風
    - `7` (`GBC`): クリアパープル風
    - `8` (`GBA`): バイオレット横型携帯機風
    - `9` (`SW`): シアン×オレンジレッド ツートン風
  - `BGIMG`: SPIFFS 上の画像ファイル（`.png` / `.jpg` / `.bmp`）を外枠背景として描画します（例：`?"GJ BGIMG /frame.png"`、`OFF` で解除）。
    - **色数・フォーマット**: **フルカラー対応**（16色パレットの制限はなく、通常の PNG / JPG / BMP が使えます。非プログレッシブ JPEG・透過なし PNG 推奨）。
    - **画像サイズ**: 自動リサイズされないため、**使用する機種の LCD 解像度**（例：Core / Core2 / CoreS3 は **`320×240`**、外付け ST7796 横画面は **`480×320`**）に合わせて作成してください。中央の IchigoJam 画面領域の周囲が見える部分になります。
    - **SPIFFS への入れ方**: 現バージョンでは Web やコマンドからの画像アップロード機能がないため、Arduino IDE の Sketch Data Upload（`data/` フォルダ転送）等で事前に SPIFFS へ書き込む上級者向け機能です。
  - `TITLE`: IchigoJam 画面の上部余白の中央にプログラム名などのタイトル文字列を表示します（`OFF` で消去）。

### GJ SCRPOS / ZOOM / MARGIN / GAP / SCRBM
- **書式**:
  - `?"GJ SCRPOS [<CENTER|TOP|BOTTOM|LEFT|RIGHT...>] [<dx> [<dy>]]"`（`VIEWPOS` も可）
  - `?"GJ ZOOM <1..4|AUTO|0>"`
  - `?"GJ MARGIN [<t> <r> <b> <l> | <tb> <lr> | <all> | <TOP|RIGHT|BOTTOM|LEFT> <px> | OFF]"`
  - `?"GJ GAP [<t> <r> <b> <l> | <tb> <lr> | <all> | <TOP|RIGHT|BOTTOM|LEFT> <px> | RESET]"`（`PADGAP` も可）
  - `?"GJ SCRBM [<px 0..64>]"`
- **解説**:
  - `SCRPOS`: 画面の表示位置をキーワード基準（`CENTER` / `TOP` / `BOTTOM` / `LEFT` / `RIGHT`）とそこからの相対ピクセルオフセット `(dx, dy)` で指定します（例：`?"GJ SCRPOS TOP 5"`、`?"GJ SCRPOS LEFT 10"`、`?"GJ SCRPOS -1 -1"`、`?"GJ SCRPOS CENTER"`）。方向キーワード 1 つ＋数値 1 つの場合はその軸方向（`TOP`/`BOTTOM` なら Y、`LEFT`/`RIGHT` なら X）にオフセットします。
  - `ZOOM`: 表示倍率を整数 `1..4` 倍で固定します（`AUTO` / `0` で `MJ DISP` の自動判定に戻ります）。画面からはみ出す場合はカーソル位置に合わせて自動スクロールします。
  - `MARGIN`: LCD 外周から画面エリアを狭める余白（`AREA` のサイズ）を設定します（例：`?"GJ MARGIN BOTTOM 200"`、`?"GJ MARGIN 0 60"`、`?"GJ MARGIN 0"`）。確保された内側エリアの中で `MJ DISP` / `ZOOM` / `SCRPOS` が計算されます。
  - `GAP`: **IchigoJam 画面の端 〜 仮想パッドまでの隙間**（ピクセル、初期値 `6`）を指定します（例：`?"GJ GAP BOTTOM 10"`、`?"GJ GAP 20"`、`?"GJ GAP RESET"`）。画面の位置（`SCRPOS`）を下にずらすと、パッドの位置も画面端＋`GAP` 分だけ連動して下に移動します。
  - `SCRBM`: IchigoJam 画面のすぐ外周を文字背景色（`TCOL`）で塗り広げる余白（ピクセル、初期値 `2`）を指定します。ベゼルや枠線に文字が直接接するのを防ぎます。

### GJ VLED / PAD / PADKEY
- **書式**:
  - `?"GJ VLED <0|1|2>"`
  - `?"GJ PAD <0..8|OFF|KBD|CALC|GB|PS|SIMPLE|JOYCON>"`
  - `?"GJ PADKEY <idx 0..7> <キーコード|文字> [<ラベル>]"`
- **解説**:
  - `VLED`: 画面右上の仮想 `LED 1` / `LED 0` インジケータ表示を切り替えます（`0`:OFF / `1`:余白あり・仮想LED機で自動表示[初期値] / `2`:強制ON）。
  - `PAD`: タッチパネル対応機で仮想パッド・下部キーボードを表示します（詳細は [GJPadGuide.md](GJPadGuide.md) / [GJPadGuide.html](GJPadGuide.html) を参照）。押したボタンは IchigoJam のキー入力・`BTN()` に直結します。
    - `0` (`OFF`): OFF（初期値）
    - `1`: サイド 4+2（横置き: 左右余白中央に `^ v < >` ＋ `A` `B` / 縦置き: 下半分に上4＋下2）
    - `2`: サイド 3+3（横置き: 左右余白中央に `^ v <` ＋ `A B >` / 縦置き: 下半分に上3＋下3）
    - `3` (`KBD`): ソフトウェアキーボード（`SH` で英字/記号切替、`KN` で カナ1/カナ2/IchigoJam絵記号/ABC を循環切替）
    - `4` (`CALC`): 電卓／テンキー（数字・四則演算・`BS`/`ESC`/`SPC`/`ENT`）
    - `5` (`GB`): 2ボタンゲームパッド（十字キー＋`A`/`B`＋`ESC`/`ENT`）
    - `6` (`PS` / `4BTN`): 4ボタンコントローラ風（十字キー＋ひし形 `△ ○ × □`＋`ESC`/`ENT`）
    - `7` (`SIMPLE` / `2BTN`): シンプル2ボタン（大丸ボタン `<` / `>` ＋ `SELECT` / `START`）
    - `8` (`JOYCON` / `SWITCH`): Joy-Con風（左: `-` / `SPC`大ボタン / 十字4ボタン、右: `+` / `XYAB` / `Z`大ボタン）
  - `PADKEY`: 各ボタン（`0:UP, 1:DOWN, 2:LEFT, 3:RIGHT, 4:A/○, 5:B/×, 6:X/□, 7:Y/△`）の送信キーコード（`0` で `BTN()` 専用）と表示ラベルをプログラムから変更できます（例：`?"GJ PADKEY 5 90 Z"`）。

### GJ SAVE / RESET
- **書式**: `?"GJ SAVE"` / `?"GJ RESET"`
- **解説**: `SAVE` は現在の `TCOL` / `BORDER` / `SKIN` / `BGIMG` / `TITLE` / `SCRPOS` / `ZOOM` / `MARGIN` / `GAP` / `SCRBM` / `VLED` / `PAD` / `PADKEY` 設定を NVS に保存し、次回起動時に自動復元します。`RESET` は初期状態に戻して保存設定を消去します。
