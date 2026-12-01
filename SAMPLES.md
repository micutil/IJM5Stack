# ichigojam-m5stack サンプルプログラム集

`ichigojam-m5stack` でそのまま動かせる IchigoJam BASIC 1.4 のサンプル集です。  
全機種で動く基本サンプルから、各機種の特徴（3ボタン・`M5.DISP 2`・5×5 LED マトリックス・スピーカー）を活かしたゲーム、内蔵 MicJack（Wi-Fi）連携サンプルまでまとめています。

---

## 1. 全機種共通で使えるサンプル

### 1-1. ボタンで L チカ（動作確認用）
ボタンを押している間 `LED 1` が点灯し、離すと消えます。
```basic
10 LED BTN()
20 WAIT 1
30 GOTO 10
```

### 1-2. LED タイミングルーレット（本体単体でも遊べる！）
LED が順番に色を変えながら点滅します。**緑（`LED 2`）になった瞬間にボタン（`BTN()`）を押す** と成功！成功するたびにスピードが上がります。
```basic
10 CLS:S=0:W=18
20 @START
30 LOCATE 0,0:?"SCORE:";S;"  SPEED:";19-W;"  "
40 LOCATE 0,2:?"PRESS BTN AT GREEN!"
50 @LOOP
60 C=C%6+1:LED C
70 FOR I=0 TO W
80 IF BTN() GOTO @HIT
90 WAIT 1
100 NEXT
110 GOTO @LOOP
120 @HIT
130 IF C=2 GOTO @OK
140 LED 1:LOCATE 0,4:?"MISS! SCORE:";S
150 WAIT 60:LED 0:GOTO 10
160 @OK
170 S=S+1:IF W>3 W=W-2
180 LOCATE 0,4:?"GREAT!          "
190 FOR I=0 TO 4:LED 2:WAIT 4:LED 0:WAIT 4:NEXT
200 WAIT 20:GOTO 30
```

### 1-3. 1ボタン・ジャンプロード（恐竜ゲーム風）
シリアル画面・LCD のどちらでも遊べます。右から迫る `*` を **本体ボタン（または Space キー）でジャンプして飛び越える** ゲームです。
```basic
10 CLS:S=0:Y=10:V=0:E=25
20 @LOOP
30 LOCATE 0,0:?"SCORE:";S;"  BTN/SPACE:JUMP"
40 LOCATE 0,11:FOR I=0 TO 28:?"=";:NEXT
50 LOCATE 3,Y:?" "
60 IF Y=10 IF BTN() OR INKEY()=32 V=-3:LED 4
70 Y=Y+V:IF Y<10 V=V+1 ELSE Y=10:V=0:LED 2
80 IF Y<6 Y=6
90 LOCATE 3,Y:?"O"
100 LOCATE E,10:?" "
110 E=E-1:IF E<1 E=27:S=S+1
120 IF E=3 IF Y=10 GOTO @OVER
130 LOCATE E,10:?"*"
140 WAIT 4:GOTO @LOOP
150 @OVER
160 LED 1:LOCATE 8,5:?"GAME OVER!"
170 LOCATE 8,7:?"SCORE: ";S
180 LOCATE 5,9:?"PRESS BTN TO RETRY"
190 IF BTN()=0 IF INKEY()=0 WAIT 1:GOTO 190
200 WAIT 20:LED 0:GOTO 10
```

### 1-4. 数当てハイ＆ロー（LED ヒント付き）
1〜99 の秘密の数を当てる推理ゲームです。外れると **小さすぎ＝赤 LED、大きすぎ＝青 LED**、正解で緑 LED が点滅します。
```basic
10 CLS:LED 4:N=RND(99)+1:T=0
20 ?"=== NUMBER GUESS (1-99) ==="
30 @ASK
40 T=T+1
50 INPUT "YOUR GUESS? ",G
60 IF G=N GOTO @WIN
70 IF G<N LED 1:?"MORE BIG!":GOTO @ASK
80 LED 4:?"MORE SMALL!":GOTO @ASK
90 @WIN
100 ?"BINGO! TRIES: ";T
110 FOR I=0 TO 5:LED 2:WAIT 5:LED 0:WAIT 5:NEXT
120 INPUT "RETRY? (1=YES) ",G
130 IF G=1 GOTO 10
140 LED 0:END
```

---

## 2. 機種の特徴を活かしたサンプル

### 2-1. M5Stack Core（3ボタン）用：川下りゲーム
**左ボタン (`BTN()`)＝左移動、右ボタン (`!IN(2)`)＝右移動、中央ボタン (`!IN(1)`)＝スタート／ポーズ／リトライ**（キーボードの `←` `→` も併用可）で遊べる 32×24 ゲームです。
```basic
10 CLS:VIDEO 1:M5.DISP 2
20 L=8:W=15:X=15:S=0
30 LOCATE 10,10:?"KAWA KUDARI"
40 LOCATE 7,12:?"BTN(B) TO START"
50 IF IN(1) WAIT 1:GOTO 50
60 CLS:WAIT 15
70 @LOOP
80 IF !IN(1) LOCATE 25,0:?"PAUSE":WAIT 15:GSB @PAUSE
90 O=X
100 X=X-BTN()-BTN(LEFT)+!IN(2)+BTN(RIGHT)
110 IF X<0 X=0
120 IF X>30 X=30
130 LOCATE O,4:?" "
140 IF SCR(X,5)<>0 GOTO @OVER
150 LOCATE X,5:?"V"
160 IF RND(3)=0 L=L+RND(3)-1
170 IF L<1 L=1
180 IF L+W>29 L=29-W
190 IF S%50=0 IF W>6 W=W-1
200 LOCATE 0,23:FOR I=0 TO L-1:?"#";:NEXT
210 LOCATE L+W,23:FOR I=L+W TO 30:?"#";:NEXT
220 IF RND(4)=0 LOCATE L+RND(W),23:?"*"
230 S=S+1
240 SCROLL UP
250 LOCATE 0,0:?"SCORE:";S;"   "
260 WAIT 4:GOTO @LOOP
270 @PAUSE
280 IF IN(1) WAIT 1:GOTO @PAUSE
290 LOCATE 25,0:?"     ":WAIT 15:RTN
300 @OVER
310 BEEP 30,20
320 LOCATE 10,11:?"GAME OVER"
330 LOCATE 8,13:?"SCORE: ";S
340 LOCATE 6,15:?"BTN(B) TO RETRY"
350 IF IN(1) WAIT 1:GOTO 350
360 WAIT 15:GOTO 20
```

### 2-2. M5Cardputer / M5StickC Plus（`M5.DISP 2` 30×16）向け：タイピング早打ちゲーム（Kidspod `2249`）
```basic
10 CLS:VIDEO 1:M5.DISP 2:CLT
20 S=0:T=600
30 LOCATE 8,5:?"TYPING GAME"
40 LOCATE 6,8:?"PRESS ANY KEY"
50 IF INKEY()=0 WAIT 1:GOTO 50
60 CLS
70 @NEXT
80 C=65+RND(26)
90 X=2+RND(24):Y=3+RND(11)
100 LOCATE X,Y:?CHR$(C)
110 @WAIT
120 K=INKEY()
130 IF K>=97 IF K<=122 K=K-32
140 T=T-1:LOCATE 0,0:?"SCORE:";S;"  TIME:";T/30;"  "
150 IF T<=0 GOTO @END
160 IF K=0 WAIT 2:GOTO @WAIT
170 IF K=C BEEP 10,3:S=S+1:LOCATE X,Y:?" ":GOTO @NEXT
180 BEEP 40,5:GOTO @WAIT
190 @END
200 CLS:BEEP 20,15
210 LOCATE 8,6:?"TIME UP!"
220 LOCATE 8,8:?"SCORE: ";S
230 LOCATE 5,11:?"SPACE TO RETRY"
240 IF INKEY()<>32 WAIT 1:GOTO 240
250 GOTO 20
```

### 2-3. M5Cardputer / M5StickC Plus（`M5.DISP 2` 30×16）向け：落下文字タイピング防衛（Kidspod `2250`）
```basic
10 CLS:VIDEO 1:M5.DISP 2
20 S=0:L=3
30 LOCATE 7,5:?"DROP TYPING"
40 LOCATE 5,8:?"PRESS SPACE KEY"
50 IF INKEY()<>32 WAIT 1:GOTO 50
60 CLS
70 @SPAWN
80 C=65+RND(26):X=1+RND(27):Y=2
90 @LOOP
100 LOCATE 0,0:?"SCORE:";S;"  LIFE:";L;"  "
110 LOCATE 0,14:FOR I=0 TO 28:?"=";:NEXT
120 LOCATE X,Y:?CHR$(C)
130 FOR I=0 TO 8
140 K=INKEY()
150 IF K>=97 IF K<=122 K=K-32
160 IF K=C BEEP 12,3:LOCATE X,Y:?"*":WAIT 3:LOCATE X,Y:?" ":S=S+1:GOTO @SPAWN
170 WAIT 2
180 NEXT
190 LOCATE X,Y:?" "
200 Y=Y+1
210 IF Y<14 GOTO @LOOP
220 BEEP 35,10:L=L-1
230 IF L>0 GOTO @SPAWN
240 CLS:LOCATE 9,6:?"GAME OVER"
250 LOCATE 9,8:?"SCORE: ";S
260 LOCATE 5,11:?"SPACE TO RETRY"
270 IF INKEY()<>32 WAIT 1:GOTO 270
280 GOTO 20
```

### 2-4. M5Cardputer / M5StickC Plus（`M5.DISP 2` 30×16）向け：暗算スピードチャレンジ（Kidspod `2251`）
```basic
10 CLS:VIDEO 1:M5.DISP 2
20 S=0:T=600
30 LOCATE 8,5:?"FLASH MATH"
40 LOCATE 5,8:?"PRESS ANY KEY"
50 IF INKEY()=0 WAIT 1:GOTO 50
60 CLS
70 @Q
80 A=RND(6):B=RND(5):C=A+B
90 LOCATE 8,7:?A;" + ";B;" = ?  "
100 @WAIT
110 K=INKEY()
120 T=T-1:LOCATE 0,0:?"SCORE:";S;"  TIME:";T/30;"  "
130 IF T<=0 GOTO @END
140 IF K=0 WAIT 2:GOTO @WAIT
150 IF K=48+C BEEP 10,3:S=S+1:GOTO @Q
160 BEEP 40,5:GOTO @WAIT
170 @END
180 CLS:BEEP 20,15
190 LOCATE 8,6:?"TIME UP!"
200 LOCATE 8,8:?"SCORE: ";S
210 LOCATE 5,11:?"SPACE TO RETRY"
220 IF INKEY()<>32 WAIT 1:GOTO 220
230 GOTO 20
```

### 2-5. M5Atom Matrix（5×5 RGB LED）用：フルカラーランナー
1〜25番目の LED を順番に走らせ、ボタンを押すたびに色（緑→赤→青）が変わります。
```basic
10 FOR I=0 TO 74:[I]=0:NEXT:P=0:C=0
20 @LOOP
30 FOR I=0 TO 74:[I]=0:NEXT
40 IF BTN() C=(C+1)%3:WAIT 15
50 [P*3+C]=25:WS.LED 25
60 P=(P+1)%25:WAIT 4:GOTO @LOOP
```

### 2-6. M5Atom Lite / Stamp S3 / C3U 用：1ボタン反射神経テスト
LED が消えて待ったあと、**緑（`LED 2`）に光った瞬間にボタンを押す** ゲームです。
```basic
10 CLS:LED 0
20 ?"WAIT GREEN..."
30 WAIT 60+RND(180)
40 IF BTN() LED 1:?"FLYING!":WAIT 60:GOTO 10
50 LED 2:CLT
60 IF BTN()=0 WAIT 1:GOTO 60
70 T=TICK()
80 LED 4:?"TIME: ";T;"/60 sec"
90 WAIT 90:GOTO 10
```

### 2-7. サウンドテスト（MML 演奏：有名曲サンプル）
内蔵スピーカーまたは外付けサウンダで演奏できます（音量は `?"MJ VOL 50"` などで変更できます）。

**① かえるのうた**
```basic
10 TEMPO 120
20 PLAY "CDEFEDCR EFGAGFER CRCRCRCR CCDDEEDD CR"
```

**② きらきら星**
```basic
10 TEMPO 120
20 PLAY "CCGGAAG2FFEEDDC2GGFFEED2GGFFEED2CCGGAAG2FFEEDDC2"
```

**③ メリーさんのひつじ**
```basic
10 TEMPO 130
20 PLAY "EDCDEEE2DDD2EGG2EDCDEEEEDDEDC2"
```

**④ よろこびのうた（ベートーヴェン交響曲第9番）**
```basic
10 TEMPO 120
20 PLAY "EEFGGFEDCCDEED4.E8E2EEFGGFEDCCDED4.C8C2"
```

**⑤ ちょうちょ**
```basic
10 TEMPO 120
20 PLAY "GEE2FDD2CDEFGGG2GEE2FDD2CEGGC2"
```

**⑥ トルコ行進曲（モーツァルト）**
```basic
10 TEMPO 140
20 PLAY "O4L16BAG+A>C8R8DC<B>CE8R8FED+EBAG+ABAG+A>C8<A8"
```

**⑦ エリーゼのために（ベートーヴェン）**
```basic
10 TEMPO 120
20 PLAY "O5L16ED+ED+E<B>DC<A8R8CEAB8R8EG+B>C8"
```

**⑧ 聖者の行進（洋楽スタンダード）**
```basic
10 TEMPO 160
20 PLAY "O4L4CEFG2R4CEFG2R4CEFG2E2C2E2D2."
```

### 2-8. M5AtomS3 用（16×16・1ボタン）：ジャンプ避けゲーム
M5AtomS3 の `128×128` 画面（`M5.DISP 2` = `16×16` 文字）と正面ボタン（`BTN()`）、右上仮想 LED に合わせたミニゲームです。ボタンを押して障害物 `#` を飛び越えましょう！
```basic
10 M5.DISP 2:CLS:S=0:Y=13:V=0:X=15:H=1
20 LOCATE 0,0:?"SCORE:";S;"  "
30 LOCATE 0,14:?"================"
40 IF BTN() && Y=13 V=-3:LED 1 ELSE LED 0
50 LOCATE 3,Y:?" "
60 Y=Y+V:V=V+1:IF Y>=13 Y=13:V=0
70 IF Y<2 Y=2
80 LOCATE 3,Y:?"@"
90 LOCATE X,13:?" ":IF H=2 LOCATE X,12:?" "
100 X=X-1:IF X<0 X=15:S=S+1:H=RND(2)+1
110 LOCATE X,13:?"#":IF H=2 LOCATE X,12:?"#"
120 IF X=3 && Y>13-H GOTO 200
130 WAIT 5:GOTO 20
200 LED 1:LOCATE 2,6:?"GAME OVER!"
210 LOCATE 2,8:?"BTN:RETRY"
220 IF BTN()=0 WAIT 1:GOTO 220
230 WAIT 20:GOTO 10
```

### 2-9. M5AtomS3 用（8×8 大文字）：10秒ジャスト止めゲーム
`M5.DISP 3`（2倍拡大・`8×8` 文字）で見やすく表示するタイミングゲームです。ボタンを押してスタートし、ちょうど `10.0` 秒を狙って再度ボタンを押してください。
```basic
10 M5.DISP 3:CLS:LED 0
20 LOCATE 0,0:?"10 SEC!"
30 LOCATE 0,2:?"PUSH BTN"
40 IF BTN()=0 WAIT 1:GOTO 40
50 WAIT 15:CLT:LED 2
60 T=TICK()/6
70 LOCATE 0,4:?"TIME"
80 LOCATE 0,5:?T/10;".";T%10;"  "
90 IF BTN()=0 WAIT 1:GOTO 60
100 LED 0:LOCATE 0,6:?"STOP!"
110 WAIT 60:GOTO 40
```

---

## 3. 内蔵 MicJack（Wi-Fi / HTTP / HTTPS / UDP / NTP）を使ったサンプル

※ 事前にダイレクトコマンドで `?"MJ APL"` → `?"MJ APC <番号またはSSID> <パスワード>"` により Wi-Fi 接続しておきます（NVS に自動保存されます）。

### 3-1. ボタンで NTP 現在時刻を取得して表示
MicJack の返答はキーボード入力バッファに届くため、プログラム内では `INKEY()` で読み取って表示します。
```basic
10 LED 4:?"PRESS BTN FOR NTP"
20 IF BTN()=0 WAIT 1:GOTO 20
30 LED 6:?"MJ NTP"
40 FOR I=0 TO 60
50 K=INKEY():IF K ?CHR$(K);:IF K=10 I=60
60 IF K=0 WAIT 5
70 NEXT
80 LED 2:WAIT 30:GOTO 10
```

### 3-2. HTTPS GET でテストテキストを取得して表示
`?"MJ GETS mj.micutil.com/index.txt"` を送り、受信したテキストを画面に表示します。
```basic
10 CLS:?"FETCHING..."
20 ?"MJ GETS mj.micutil.com/index.txt"
30 T=0
40 @LOOP
50 K=INKEY()
60 IF K ?CHR$(K);:T=0:GOTO @LOOP
70 T=T+1:IF T<80 WAIT 2:GOTO @LOOP
80 ?"":?"--- DONE ---"
```

### 3-3. Kidspod; からサンプルをダウンロードして遊ぶ（ダイレクトコマンド）
```basic
?"MJ GKP 2249"
```
読み込みが終わったら `RUN` でスタートします（`2249`: タイピング、`2250`: 落下タイピング、`2251`: 暗算）。

### 3-4. UDP で別端末へメッセージ送信
同一 Wi-Fi 内の PC や別の M5Stack へ UDP パケットを送ります。
```basic
10 ?"MJ UDP 192.168.1.100 20001 HELLO FROM M5"
```

### 3-5. 周囲の BLE デバイスをスキャンして表示（Bluetooth 機能テスト）
`?"BJ SCAN"` をプログラムから実行し、見つかった周囲の BLE デバイス一覧を `INKEY()` で読み取って画面に表示します（ビーコン発見や機器探索のベースになります）。
```basic
10 CLS:?"SCANNING BLE..."
20 ?"BJ SCAN"
30 T=0
40 @LOOP
50 K=INKEY()
60 IF K ?CHR$(K);:T=0:GOTO @LOOP
70 T=T+1:IF T<250 WAIT 2:GOTO @LOOP
80 ?"":?"--- SCAN END ---"
```
