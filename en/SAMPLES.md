# <img src="../images/ijm5stack-icon-256.png" height="32" align="absmiddle" alt=""> IJM5Stack Sample Programs

🌐 [日本語 (../SAMPLES.md)](../SAMPLES.md) / [日本語 HTML](../SAMPLES.html) | **English**

A collection of BASIC programs (compatible with IchigoJam BASIC 1.4 MIT edition) ready to run on **IJM5Stack**.  
Includes universal starter samples, hardware-specific games (3-button, `?"MJ DISP 2"`, 5×5 LED matrix, speaker, touch, OLED), MicJack (Wi-Fi / BLE) examples, and GraphicJack (`GJ`) demos.

### 🌐 Quick Download via Wi-Fi (`MJ GSP`)

Once connected to Wi-Fi, run **`?"MJ GSP <name>"`** to download and load any sample directly from GitHub Pages (`micutil/IJM5Stack`), then type **`RUN`**. 

```basic
?"MJ GSP"          ' ダウンロードできるサンプル一覧を表示
?"MJ GSP lchika"   ' 例: lchika を読み込む
RUN                ' 実行する
```

---

## 1. ✨ Universal Samples (All Boards)

### 1-1. Button LED Blink (Test)
- **Name**: Button LED Blink (Test)
- **Description**: Simplest test program: LED turns on while holding the board button and off when released.
- **Controls**: `RUN`, then press/release the main button (`BtnA`). Press `ESC` to stop.
- **Download**: `?"MJ GSP lchika"`

```basic
10 LED BTN()
20 WAIT 1
30 GOTO 10
```

### 1-2. LED Timing Roulette
- **Name**: LED Timing Roulette
- **Description**: LED cycles colors; press the button right when it turns green (`LED 2`) to score and speed up.
- **Controls**: `RUN` to start; press `BtnA` when green (`LED 2`) lights up.
- **Download**: `?"MJ GSP roulette"`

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

### 1-3. 1-Button Jump Road
- **Name**: 1-Button Jump Road
- **Description**: Side-scrolling action game: jump over incoming obstacles (`*`).
- **Controls**: `RUN` to start; press `BtnA` or `Space` to jump. Any key/button to retry.
- **Download**: `?"MJ GSP jumproad"`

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

### 1-4. High & Low Number Guessing (with LED Hints)
- **Name**: High & Low Number Guessing (with LED Hints)
- **Description**: Guess the secret number (1–99). Red LED = too low, Blue = too high, Green = correct!
- **Controls**: `RUN`, enter 1–99 + `Enter`. Enter `1` to retry.
- **Download**: `?"MJ GSP highlow"`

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

## 2. 🕹️ Board-Specific & Arcade Samples

### <img src="../images/core-color-128.png" height="24" align="absmiddle" alt=""> 2-1. M5Stack Core River Rafting (Kawakudari)
- **Name**: M5Stack Core River Rafting
- **Description**: Classic IchigoJam river-rafting game using the 3 buttons and 32×24 screen on Core / Core2 / CoreS3.
- **Controls**: `BtnB` to start/pause/retry; `BtnA`/Left and `BtnC`/Right to steer.
- **Download**: `?"MJ GSP kawakudari"`

```basic
10 CLS:VIDEO 1:?"MJ DISP 2"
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

### 2-2. Speed Typing Game (Kidspod 2249)
- **Name**: Speed Typing Game (Kidspod 2249)
- **Description**: Type displayed letters (`A–Z`) as fast as possible within the time limit (30×16 screen).
- **Controls**: `RUN`, press any key to start, type `A–Z`, `Space` to retry.
- **Download**: `?"MJ GSP typing"`

```basic
10 CLS:VIDEO 1:?"MJ DISP 2":CLT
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

### 2-3. Falling-Letter Typing Defense (Kidspod 2250)
- **Name**: Falling-Letter Typing Defense (Kidspod 2250)
- **Description**: Type falling letters before they hit the ground (`===`).
- **Controls**: `RUN`, `Space` to start, type falling letters.
- **Download**: `?"MJ GSP droptyping"`

```basic
10 CLS:VIDEO 1:?"MJ DISP 2"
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

### 2-4. Mental Math Speed Challenge (Kidspod 2251)
- **Name**: Mental Math Speed Challenge (Kidspod 2251)
- **Description**: Fast single-digit addition quiz (answers 0–9).
- **Controls**: `RUN`, press any key to start, press `0–9`, `Space` to retry.
- **Download**: `?"MJ GSP math"`

```basic
10 CLS:VIDEO 1:?"MJ DISP 2"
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

### <img src="../images/atom-color-128.png" height="24" align="absmiddle" alt=""> 2-5. M5Atom Matrix Full-Color Runner
- **Name**: M5Atom Matrix Full-Color Runner
- **Description**: Runs a glowing pixel across the M5Atom Matrix 5×5 RGB LED grid.
- **Controls**: `RUN`; press `BtnA` to cycle Green → Red → Blue.
- **Download**: `?"MJ GSP matrix_run"`

```basic
10 FOR I=0 TO 74:[I]=0:NEXT:P=0:C=0
20 @LOOP
30 FOR I=0 TO 74:[I]=0:NEXT
40 IF BTN() C=(C+1)%3:WAIT 15
50 [P*3+C]=25:WS.LED 25
60 P=(P+1)%25:WAIT 4:GOTO @LOOP
```

### 2-6. 1-Button Reflex Test
- **Name**: 1-Button Reflex Test
- **Description**: Measures reaction time (in 1/60s ticks) when the LED turns green (`LED 2`).
- **Controls**: `RUN`, wait for green, then press `BtnA` immediately.
- **Download**: `?"MJ GSP reflex"`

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

### 2-7-1. MML Music: Song of the Frog
- **Name**: MML Music: Song of the Frog
- **Description**: 内蔵スピーカーまたは外付けサウンダで「Song of the Frog」を MML 演奏します。
- **Controls**: RUN で演奏が始まります。音量を変えたい場合は事前に ?"MJ VOL 50" などで設定してください。
- **Download**: `?"MJ GSP kaeru"`

```basic
10 TEMPO 120
20 PLAY "CDEFEDCR EFGAGFER CRCRCRCR CCDDEEDD CR"
```

### 2-7-2. MML Music: Twinkle Twinkle Little Star
- **Name**: MML Music: Twinkle Twinkle Little Star
- **Description**: 内蔵スピーカーまたは外付けサウンダで「Twinkle Twinkle Little Star」を MML 演奏します。
- **Controls**: RUN で演奏が始まります。
- **Download**: `?"MJ GSP kirakira"`

```basic
10 TEMPO 120
20 PLAY "CCGGAAG2FFEEDDC2GGFFEED2GGFFEED2CCGGAAG2FFEEDDC2"
```

### 2-7-3. MML Music: Mary Had a Little Lamb
- **Name**: MML Music: Mary Had a Little Lamb
- **Description**: 内蔵スピーカーまたは外付けサウンダで「Mary Had a Little Lamb」を MML 演奏します。
- **Controls**: RUN で演奏が始まります。
- **Download**: `?"MJ GSP merry"`

```basic
10 TEMPO 130
20 PLAY "EDCDEEE2DDD2EGG2EDCDEEEEDDEDC2"
```

### 2-7-4. MML Music: Ode to Joy
- **Name**: MML Music: Ode to Joy
- **Description**: ベートーヴェン交響曲第9番「Ode to Joy」を MML 演奏します。
- **Controls**: RUN で演奏が始まります。
- **Download**: `?"MJ GSP joy"`

```basic
10 TEMPO 120
20 PLAY "EEFGGFEDCCDEED4.E8E2EEFGGFEDCCDED4.C8C2"
```

### 2-7-5. MML Music: Butterfly (Chocho)
- **Name**: MML Music: Butterfly (Chocho)
- **Description**: 童謡「Butterfly (Chocho)」を MML 演奏します。
- **Controls**: RUN で演奏が始まります。
- **Download**: `?"MJ GSP chocho"`

```basic
10 TEMPO 120
20 PLAY "GEE2FDD2CDEFGGG2GEE2FDD2CEGGC2"
```

### 2-7-6. MML Music: Turkish March
- **Name**: MML Music: Turkish March
- **Description**: モーツァルト「Turkish March」の冒頭フレーズを MML 演奏します。
- **Controls**: RUN で演奏が始まります。
- **Download**: `?"MJ GSP turkish"`

```basic
10 TEMPO 140
20 PLAY "O4L16BAG+A<C8R8DC>B<CE8R8FED+EBAG+ABAG+A<C8>A8"
```

### 2-7-7. MML Music: Für Elise
- **Name**: MML Music: Für Elise
- **Description**: ベートーヴェン「Für Elise」の冒頭フレーズを MML 演奏します。
- **Controls**: RUN で演奏が始まります。
- **Download**: `?"MJ GSP elise"`

```basic
10 TEMPO 120
20 PLAY "O5L16ED+ED+E>B<DC>A8R8CEAB8R8EG+B<C8"
```

### 2-7-8. MML Music: When the Saints Go Marching In
- **Name**: MML Music: When the Saints Go Marching In
- **Description**: スタンダード曲「When the Saints Go Marching In」を MML 演奏します。
- **Controls**: RUN で演奏が始まります。
- **Download**: `?"MJ GSP saints"`

```basic
10 TEMPO 160
20 PLAY "O4L4CEFG2R4CEFG2R4CEFG2E2C2E2D2."
```

### 2-7-9. MML Music: Minuet in G (Long)
- **Name**: MML Music: Minuet in G (Long)
- **Description**: バッハ「メヌエット ト長調」を連続 PLAY 待機サブルーチン付きでロング演奏します。
- **Controls**: RUN で演奏が始まります。ESC キーで途中停止できます。
- **Download**: `?"MJ GSP minuet"`

```basic
10 TEMPO 130
20 PLAY "O5L4D8G8A8B8<C8>D4G4G4E8C8D8E8F+8G4>G4G4":GSB 100
30 PLAY "O5L4C8D8C8>B8A4B8<C8>B8A8G4F+8G8A8B8G4A2.":GSB 100
40 PLAY "O5L4D8G8A8B8<C8>D4G4G4E8C8D8E8F+8G4>G4G4":GSB 100
50 PLAY "O5L4C8D8C8>B8A4B8<C8>B8A8G4A8B8A8F+8G2.":GSB 100
60 END
100 IF SOUND() WAIT 1:GOTO 100
110 RETURN
```

### 2-7-10. MML Music: Twinkle Twinkle Little Star＆Ode to Joyメドレー
- **Name**: MML Music: Twinkle Twinkle Little Star＆Ode to Joyメドレー
- **Description**: 「Twinkle Twinkle Little Star」と「Ode to Joy」を連続演奏するロングメドレーです。
- **Controls**: RUN で演奏が始まります。ESC キーで途中停止できます。
- **Download**: `?"MJ GSP medley"`

```basic
10 TEMPO 130
20 PLAY "O4L4CCGGAAG2FFEEDDC2":GSB 100
30 PLAY "O4L4GGFFEED2GGFFEED2":GSB 100
40 PLAY "O4L4CCGGAAG2FFEEDDC2":GSB 100
50 PLAY "O4L4EEFGGFEDCCDEED4.E8E2":GSB 100
60 PLAY "O4L4EEFGGFEDCCDED4.C8C2":GSB 100
70 END
100 IF SOUND() WAIT 1:GOTO 100
110 RETURN
```

### <img src="../images/atom-color-128.png" height="24" align="absmiddle" alt=""> 2-8. M5AtomS3 Jump Dodge Game (16×16)
- **Name**: M5AtomS3 Jump Dodge Game (16×16)
- **Description**: M5AtomS3 の 128×128 画面（?"MJ DISP 2" = 16×16 文字）と正面ボタンに合わせた 1 ボタン障害物避けゲームです。
- **Controls**: RUN で開始します。正面ボタン（BtnA）を押して障害物 # をジャンプで飛び越えてください。ゲームオーバー時はボタンを押すとリトライします。
- **Download**: `?"MJ GSP atoms3_jump"`

```basic
10 ?"MJ DISP 2":CLS:S=0:Y=13:V=0:X=15:H=1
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

### <img src="../images/atom-color-128.png" height="24" align="absmiddle" alt=""> 2-9. M5AtomS3 10-Second Stop Challenge (8×8 Big Text)
- **Name**: M5AtomS3 10-Second Stop Challenge (8×8 Big Text)
- **Description**: ?"MJ DISP 3"（2倍拡大）の大きな文字で見やすく表示する 10.0 秒ぴったり止めチャレンジです。
- **Controls**: RUN 実行後、正面ボタン（BtnA）を押して計測スタートし、10.0 秒だと思ったタイミングで再度ボタンを押してストップします。
- **Download**: `?"MJ GSP atoms3_10sec"`

```basic
10 ?"MJ DISP 3":CLS:LED 0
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

## 3. 🌐 Built-in MicJack Samples (Wi-Fi / HTTP / HTTPS / UDP / NTP / BLE)

### 3-1. Fetch NTP Time via Button
- **Name**: Fetch NTP Time via Button
- **Description**: Runs `MJ NTP` when `BtnA` is pressed while connected to Wi-Fi.
- **Controls**: Connect to Wi-Fi (`MJ APL`/`MJ APC`), `RUN`, then press `BtnA`.
- **Download**: `?"MJ GSP ntp"`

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

### 3-2. HTTPS GET Test
- **Name**: HTTPS GET Test
- **Description**: Performs HTTPS GET to `mj.micutil.com/index.txt` and prints the response via `INKEY()`.
- **Controls**: Connect to Wi-Fi and `RUN`.
- **Download**: `?"MJ GSP https"`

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

### 3-3. Download Programs from Kidspod;
- **Name**: Kidspod; Download (Direct Command)
- **Description**: Downloads programs published on `kidspod.club` by ID.
- **Controls**: After Wi-Fi connect, run the command below and type `RUN` (`2249`: typing, `2250`: droptyping, `2251`: mental math).
- **Download**: `?"MJ GKP 2249"` or `?"MJ GSP typing"`

```basic
?"MJ GKP 2249"
```

### 3-4. UDP Packet Send Test
- **Name**: UDP Packet Send Test
- **Description**: Minimal example sending a UDP message to `192.168.1.100:20001`.
- **Controls**: Edit IP/port if needed, then `RUN`.
- **Download**: `?"MJ GSP udp"`

```basic
10 ?"MJ UDP 192.168.1.100 20001 HELLO FROM M5"
```

### 3-5. Nearby BLE Device Scan
- **Name**: Nearby BLE Device Scan
- **Description**: Runs `BJ SCAN` to discover nearby BLE keyboards and beacons.
- **Controls**: `RUN` to scan for ~4 seconds and list detected devices.
- **Download**: `?"MJ GSP blescan"`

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

---

## 4. 🔧 Hardware-Specific & GraphicJack (`GJ`) Samples

### <img src="../images/atom-color-128.png" height="24" align="absmiddle" alt=""> 4-1. M5Atom Matrix 5×5 Rainbow Color
- **Name**: M5Atom Matrix 5×5 Rainbow Color
- **Description**: M5Atom Matrix の前面 25 個のフルカラー LED をレインボー風にローテーション点灯させるデモです。
- **Controls**: RUN でアニメーションが開始します。前面ボタン（BtnA）を押すと全消灯して停止します。
- **Download**: `?"MJ GSP matrix_rain"`

```basic
10 'M5Atom Matrix 5x5 Rainbow
20 CLS:?"ATOM MATRIX 5x5 LED"
30 FOR I=0 TO 24
40 LET [I*3],(I*10)%64,(63-I*2)%64,(I*7)%64
50 NEXT
60 WS.LED 25
70 WAIT 10
80 'Rotate pattern
90 A=[0]:B=[1]:C=[2]
100 FOR I=0 TO 71:[I]=[I+3]:NEXT
110 [72]=A:[73]=B:[74]=C
120 IF BTN()=0 GOTO 60
130 FOR I=0 TO 74:[I]=0:NEXT:WS.LED 25
```

### <img src="../images/core-color-128.png" height="24" align="absmiddle" alt=""> 4-2. M5Stack Core / Core2 / CoreS3 Hardware Demo
- **Name**: M5Stack Core / Core2 / CoreS3 Hardware Demo
- **Description**: 320×240 液晶表示（?"MJ DISP 2"）と本体ボタン、仮想 LED、スピーカーを組み合わせた基本動作確認デモです。
- **Controls**: RUN で実行し、左ボタン（BtnA）を押している間ビープ音が鳴り、仮想 LED（赤）が点灯します。ESC キーで終了します。
- **Download**: `?"MJ GSP core_demo"`

```basic
10 'Core/Core2/CoreS3 Demo
20 ?"MJ DISP 2":CLS:?"M5STACK CORE DEMO"
30 ?"PRESS BTNA TO BEEP & LED"
40 @LOOP
50 IF BTN() LED 1:BEEP 10,5 ELSE LED 0
60 LOCATE 0,5:?"TICK:";TICK();"  "
70 WAIT 5:GOTO @LOOP
```

### <img src="../images/stick-color-128.png" height="24" align="absmiddle" alt=""> 4-3. M5StickC / Plus / StickS3 Mini Monitor
- **Name**: M5StickC / Plus / StickS3 Mini Monitor
- **Description**: 小型液晶（135×240）で見やすい ?"MJ DISP 2" 表示を使い、ボタン状態とアナログ入力値（ANA(0)）をリアルタイム表示します。
- **Controls**: RUN でモニター表示を開始します。本体正面の「M5」ボタン（BtnA）を押すと数値変化と LED 点灯が確認できます。
- **Download**: `?"MJ GSP stick_mon"`

```basic
10 'StickC / StickS3 Mini Monitor
20 ?"MJ DISP 2"
30 @LOOP
40 CLS:?"STICK MONITOR"
50 ?"BTN:";BTN();" ANA:";ANA(0)
60 LED BTN()
70 WAIT 10:GOTO @LOOP
```

### <img src="../images/atom-color-128.png" height="24" align="absmiddle" alt=""> 4-4. M5AtomS3 / AtomS3R Big Counter
- **Name**: M5AtomS3 / AtomS3R Big Counter
- **Description**: 0.85 インチ超小型液晶でもくっきり読める 2 倍拡大表示（?"MJ DISP 3"）のデジタルカウンターです。
- **Controls**: RUN で起動し、液晶表面のボタン（BtnA）を押すたびにカウントが +1 されます。
- **Download**: `?"MJ GSP atoms3_cnt"`

```basic
10 'AtomS3 Big Counter
20 ?"MJ DISP 3":N=0
30 @LOOP
40 CLS:?"CNT:";N
50 IF BTN() N=N+1:WAIT 15
60 WAIT 3:GOTO @LOOP
```

### <img src="../images/cardputer-color-128.png" height="24" align="absmiddle" alt=""> 4-5. M5Cardputer / Adv Mini Piano
- **Name**: M5Cardputer / Adv Mini Piano
- **Description**: 本体キーボードの数字キー 1〜8 でドレミファソラシドを演奏できるミニ電子ピアノです。
- **Controls**: RUN で起動後、キーボードの 1〜8 キーを押すと音階が鳴ります。ESC キーで終了します。
- **Download**: `?"MJ GSP piano"`

```basic
10 'Cardputer Mini Piano
20 CLS:?"KEYS 1-8: PLAY, ESC: END"
30 @LOOP
40 K=INKEY()
50 IF K=27 END
60 IF K=49 PLAY "O4C"
70 IF K=50 PLAY "O4D"
80 IF K=51 PLAY "O4E"
90 IF K=52 PLAY "O4F"
100 IF K=53 PLAY "O4G"
110 IF K=54 PLAY "O4A"
120 IF K=55 PLAY "O4B"
130 IF K=56 PLAY "O5C"
140 GOTO @LOOP
```

### <img src="../images/stick-color-128.png" height="24" align="absmiddle" alt=""> 4-6. M5StickC 系＋JoyC Visual Monitor
- **Name**: M5StickC 系＋JoyC Visual Monitor
- **Description**: M5StickC / Plus / Plus2 に JoyC HAT を装着した状態で、左右アナログスティックの動き（3×3 マップ＆0〜200 換算値＆方向テキスト）と押し込みボタン・M5 ボタンの状態をリアルタイム表示します。縦向き（9文字幅）でも画面ズレせずに表示できます。
- **Controls**: RUN で自動縦向き（MJ ROT 0）に切り替わって開始します。JoyC の左右スティックを倒す／押し込む、or M5 ボタンを押して各値の反応を確認できます。ESC キーで終了します。
- **Download**: `?"MJ GSP joyc_mon"`

```basic
10 'JoyC Visual Monitor
20 ?"MJ ROT 0":?"MJ DISP 2":WAIT 10
25 FOR I=0 TO 15:K=INKEY():NEXT:CLS
30 LOCATE 0,1:?"+---+---+";
40 LOCATE 0,5:?"+---+---+";
50 @LOOP
60 X=ANA(0):Y=ANA(1):S=ANA(2):T=ANA(3)
70 J=!IN(2):K=!IN(3):L=BTN()
80 P=1+(X<340)-(X>680):Q=1+(Y<340)-(Y>680)
90 U=1+(S<340)-(S>680):V=1+(T<340)-(T>680)
100 LED J+K+L
110 LOCATE 0,0:?"L";J;" R";K;" M5";L;
120 FOR I=2 TO 4:LOCATE 0,I:?"|   |   |";:NEXT
130 LOCATE 2,3:?"+";:LOCATE 6,3:?"+";
140 LOCATE 1+P,2+Q:?CHR$(79-15*J);
150 LOCATE 5+U,2+V:?CHR$(79-15*K);
160 LOCATE 0,6:?"L:";DEC$(X*20/102,3);",";DEC$(Y*20/102,3);
170 LOCATE 0,7:?"R:";DEC$(S*20/102,3);",";DEC$(T*20/102,3);
180 LOCATE 0,8:?"L:";:GSB @DIR
190 P=U:Q=V:LOCATE 0,9:?"R:";:GSB @DIR
200 LOCATE 8,9:WAIT 2:GOTO @LOOP
300 @DIR
310 IF P=1 && Q=1 ?"CENTER";:RTN
320 IF Q=0 ?"UP ";
330 IF Q=2 ?"DN ";
340 IF Q=1 ?"-- ";
350 IF P=0 ?"LT ";
360 IF P=2 ?"RT ";
370 IF P=1 ?"-- ";
380 RTN
```

### <img src="../images/stick-color-128.png" height="24" align="absmiddle" alt=""> 4-7. M5StickC 系＋JoyC Space Shooter (JOYC SHOT)
- **Name**: M5StickC 系＋JoyC Space Shooter (JOYC SHOT)
- **Description**: JoyC の左右スティックとボタンを使って遊ぶ、M5StickC 縦画面（1K モード完全対応）向けの本格シューティングゲームです。隕石 # を撃ち落とすと +2 点（かわすと +1 点）、ボーナス星 $ を取ると +5 点になります。
- **Controls**: RUN で自動縦向き（MJ ROT 0）で起動し、スティック押し込みor M5 ボタンでスタートします。左スティックで自機 A を移動し、右スティックを倒すかボタンを押してレーザー | を発射します（10 @ARUN にして SAVE 0 すると電源オン自動起動で遊べます）。
- **Download**: `?"MJ GSP joyc_shot"`

```basic
10 'JoyC Shot
15 ?"MJ ROT 0":?"MJ DISP 2":WAIT 10
20 IF INKEY() GOTO 20
30 CLS:LED 0:LC 0,5:?"JOYC SHOT":LC 0,9:?"PUSH BTN"
40 LC 8,1:WAIT 15
45 IF BTN()=0&&IN(2)&&IN(3) WAIT 2:GOTO 45
50 CLS:D=0:S=0:X=4:Y=15:B=0:T=0:LC 0,1:?"--------";:LET [0],RND(9),RND(9),RND(9),2,9,5
60 T=(T+1)%12:LC X,Y:?" ";:IF B LC A,B:?" ";
70 X=X+(ANA(0)<340)-(ANA(0)>680):X=X+(X<0)-(X>8):Y=Y+(ANA(1)<340)-(ANA(1)>680):Y=Y+(Y<4)-(Y>16)
80 IF B B=B-1:IF B<2 B=0
90 J=BTN()+!IN(2)+!IN(3)+(ABS(ANA(2)-511)+ABS(ANA(3)-511)>200):IF B=0&&J A=X:B=Y-1:LED 1
100 K=4-(S>19)-(S>49)
110 FOR I=0 TO 2:E=[I]:F=[I+3]
120 IF I<2&&B&&A=E&&ABS(B-F)<2 LC E,F:?" ";:S=S+2:B=0:E=RND(9):F=2
130 IF T%K=0 LC E,F:?" ";:F=F+1:IF F>16 F=2:E=RND(9):S=S+(I<2)
140 D=D+(X=E&&Y=F&&I<2):IF X=E&&Y=F&&I=2 S=S+5:E=RND(9):F=2
150 [I]=E:[I+3]=F:LC E,F:?CHR$(35+(I=2));:NEXT:IF D GOTO 180
160 IF B LC A,B:?"|"; ELSE LED 0
170 LC X,Y:?"A";:LC 0,0:?"SCORE:";DEC$(S,3);:LC 8,1:WAIT 2:GOTO 60
180 LC X,Y:?"*";:LED 1:LC 0,6:?"GAME OVER":LC 0,9:?"PUSH BTN":WAIT 15:LED 0:GOTO 45
```

### 4-8. External SPI LCD Driver Switch（`ILI9341` / `ST7796` / `ILI9488` / `ST7789`）
- **Name**: 外付け SPI 液晶ドライバ切り替え（ダイレクトコマンド）
- **Description**: 外付け液晶対応版（`*_ili9341` 系ファームウェア）において、接続した外部 SPI 液晶モジュールに合わせてドライバ（解像度・色形式・反転）を切り替えます。
- **Controls**: 使用する液晶に合わせて下記いずれかのコマンドを実行します。設定は NVS に保存され、自動で再起動して画面が表示されます（設定後は `?"MJ DISP 2"` で全画面表示できます）。
- **Download**: Direct command (no download needed)

```basic
?"MJ EXTLCD 0   ' ILI9341 (320x240)
?"MJ EXTLCD 1   ' ST7796  (480x320)
?"MJ EXTLCD 2   ' ILI9488 (480x320, 18bit)
?"MJ EXTLCD 3   ' ST7789  (240x320)
?"MJ EXTLCD 4   ' ST7789  (240x320, 色反転パネル用)
?"MJ EXTLCD 5   ' ST7796  (480x320, 色反転パネル用)
```

### 4-9. Infrared (IR) TX/RX & Learning（`MJ IR` / NEC・AEHA・SONY・学習再生）
- **Name**: 赤外線リモコン（内蔵 IR / M5Stack Unit IR `U002`）送受信
- **Description**: 内蔵 IR LED（Atom Lite / Matrix / StickC 系 / StickS3 / AtomS3 / Cardputer 等）および Grove 赤外線ユニット（`Unit IR U002`）を使い、NEC / AEHA（家電製品協会）/ SONY SIRC / RAW 形式の赤外線信号を送受信・学習再生（`REPLAY`）します。Grove ポートが `I2C`（CardKB 等）と共用している機種では、`?"MJ I2C OFF"` で I2C を解放するか、空いている GPIO に `?"MJ IR PIN <tx> <rx>"` で割り当てます（ピン設定は NVS に自動保存）。
- **Controls**: 直接コマンドを実行するか、`?"MJ GSP ir_demo"` でサンプルを読み込み、`RUN` して本体ボタンを押すと NEC 送信をテストできます。
- **Download**: `?"MJ GSP ir_demo"`

```basic
' --- 送信テスト（内蔵IR搭載機: Atom Lite / StickC / Cardputer 等） ---
?"MJ IR                      ' 現在の TX/RX ピン設定と最終フレームを確認
?"MJ IR 20DF10EF             ' NEC 32bit をそのまま送信
?"MJ IR NEC2 00 45           ' Addr=0x00, Cmd=0x45 (自動反転付き標準NEC)
?"MJ IR AEHA 0220E00400000006 ' 家電協(AEHA) 形式を送信
?"MJ IR SONY A90 12          ' SONY SIRC (12bit / 40kHz) を送信

' --- Grove IR ユニット (U002) 等を使う場合の受信学習・再送例 ---
?"MJ I2C OFF                 ' Grove (SDA/SCL) を使うため I2C を解放
?"MJ IR GROVE                ' 機種標準の Grove TX/RX ピンへ切替
?"MJ IR RX 5000              ' 5秒待機してリモコン信号を受信・自動判別
?"MJ IR REPLAY               ' 直前に受信・学習した信号をそのまま再送信
```

### 4-9-2. TV Channel Control (Built-in IR / `tv_ch_in`）
- **Name**: テレビ チャンネル変更（内蔵 IR 送信）
- **Target Boards**: M5Atom Lite / Matrix / AtomS3 / M5StickC / Plus / Plus2 / M5StickS3 / M5Cardputer 系
- **Description**: 内蔵 IR を使い、本体ボタン（`BTN`）を押すたびに **CH+** / **CH-** を交互に送信します（初期設定 `M=0` は SONY / Panasonic / 東芝REGZA の 3 社を連続送信するためそのまま試せます。キーボードの `1`〜`3` でメーカー固定、`0` で全社送信、`↑`/`+` と `↓`/`-` で明示操作も可能です）。
- **Download**: `?"MJ GSP tv_ch_in"`

```basic
NEW
10 'TV CH Remote (Built-in IR)
20 CLS:?"TV CH (BUILTIN IR)"
30 ?"MJ IR DEFAULT":?"MJ I2C ON"
40 M=0:D=0:?"0:ALL 1:SONY 2:PANA 3:REGZ"
50 ?"BTN:CH+/CH- KEY:0-3,+/-"
60 @LOOP
70 K=INKEY()
80 IF K>=48 && K<=51 M=K-48:?"M=";M
90 IF K=30 OR K=43 D=0:GSB @TX
100 IF K=31 OR K=45 D=1:GSB @TX
110 IF BTN() GSB @TX:D=1-D:WAIT 30
120 WAIT 2:GOTO @LOOP
200 @TX:LED 1:?"TX ";
210 IF D ?"CH-" ELSE ?"CH+"
220 IF M=0 OR M=1 GSB @SO
230 IF M=0 OR M=2 GSB @PA
240 IF M=0 OR M=3 GSB @RE
250 LED 0:RTN
300 @SO:IF D ?"MJ IR SONY 890 12" ELSE ?"MJ IR SONY 090 12"
310 RTN
320 @PA:IF D ?"MJ IR AEHA 40040100ACAD" ELSE ?"MJ IR AEHA 400401002C2D"
330 RTN
340 @RE:IF D ?"MJ IR 02FDF807" ELSE ?"MJ IR 02FDD827"
350 RTN
```

### 4-9-3. TV Channel Control & Learning (Grove Unit IR `U002` / `tv_ch_grv`）
- **Name**: テレビ チャンネル変更＆学習リモコン（Grove `Unit IR U002`）
- **Target Boards**: 全機種（M5GO / M5Stack Core / StickC / Atom / Stamp 等）
- **Description**: Grove Port.A（赤）に繋いだ `Unit IR (U002)` から CH+ / CH- を送信します（M5GO の黒 Port.B に繋ぐ場合は 30 行目を `?"MJ IR PIN 26 36"` に変更すると Port.A I2C を止めずに使えます）。さらに **`R` キー** を押すと手持ちのテレビリモコン信号を 5 秒待機で受信・学習し、以後は `BTN` でその信号をそのまま再送信できます（`0`〜`3` キーでプリセット送信へ戻せます）。
- **Download**: `?"MJ GSP tv_ch_grv"`

```basic
NEW
10 'TV CH Remote (Grove U002)
20 CLS:?"TV CH (GROVE U002)"
30 ?"MJ I2C OFF":?"MJ IR GROVE"
40 'M5GO PortB: ?"MJ IR PIN 26 36"
50 M=0:D=0:?"0:ALL 1:SONY 2:PANA 3:REGZ"
60 ?"BTN:TX R:LEARN KEY:0-3,+/-"
70 @LOOP
80 K=INKEY()
90 IF K>=48 && K<=51 M=K-48:?"M=";M
100 IF K=30 OR K=43 D=0:GSB @TX
110 IF K=31 OR K=45 D=1:GSB @TX
120 IF K=82 OR K=114 GSB @RX
130 IF BTN() GSB @TX:D=1-D:WAIT 30
140 WAIT 2:GOTO @LOOP
200 @TX:LED 1
210 IF M=4 ?"REPLAY":?"MJ IR REPLAY":LED 0:RTN
220 ?"TX ";:IF D ?"CH-" ELSE ?"CH+"
230 IF M=0 OR M=1 GSB @SO
240 IF M=0 OR M=2 GSB @PA
250 IF M=0 OR M=3 GSB @RE
260 LED 0:RTN
300 @SO:IF D ?"MJ IR SONY 890 12" ELSE ?"MJ IR SONY 090 12"
310 RTN
320 @PA:IF D ?"MJ IR AEHA 40040100ACAD" ELSE ?"MJ IR AEHA 400401002C2D"
330 RTN
340 @RE:IF D ?"MJ IR 02FDF807" ELSE ?"MJ IR 02FDD827"
350 RTN
400 @RX:?"PUSH REMOTE (5s)..."
410 ?"MJ IR RX 5000"
420 M=4:?"BTN=REPLAY (0-3:MAKER)":RTN
```

### 4-10. I2C Device Scan（`MJ I2C SCAN`）
- **Name**: I2C バス接続デバイススキャン
- **Description**: 本体の `SDA` / `SCL` 端子（Grove Port.A 等）に繋がっている I2C デバイスのアドレス（`0x03〜0x77`）を一覧表示します（CardKB は `0x5F` 等）。
- **Download**: `?"MJ GSP i2c_scan"`

```basic
NEW
10 'I2C Bus Scanner (MJ I2C SCAN)
20 CLS:?"I2C SCANNER"
30 ?"MJ I2C SCAN
40 ?"PUSH BTN TO RESCAN"
50 @LOOP
60 IF BTN() ?"MJ I2C SCAN":WAIT 30
70 WAIT 5:GOTO @LOOP
```

### <img src="../images/core-color-128.png" height="24" align="absmiddle" alt=""> 4-11. M5Stack FACES 4-Panel Samples (QWERTY / GameBoy / Calc / Joystick)

#### ① FACES QWERTY キーボードテスト（`faces_kbd`）
- **Description**: `?"MJ FACES KBD"` を有効にし、打った文字と文字コード（ASCII・矢印・BS・Enter 等）を画面に表示します。
- **Download**: `?"MJ GSP faces_kbd"`

```basic
NEW
10 'FACES QWERTY Keyboard Test
20 CLS:?"MJ FACES KBD"
30 ?"=== FACES QWERTY TEST ==="
40 ?"TYPE KEYS (ESC=STOP)"
50 X=0:Y=3
60 @LOOP
70 K=INKEY():IF K=0 WAIT 1:GOTO @LOOP
80 BEEP 30,2
90 LC 0,2:?"CODE:";K;"  CHAR:";
100 IF K>=32 && K<=126 ?CHR$(K);" "; ELSE ?"[CTL]";
110 IF K=10 X=0:Y=Y+1:GOTO @CHK
120 IF K=8 && X>0 X=X-1:LC X,Y:?" ";:GOTO @LOOP
130 IF K=28 && X>0 X=X-1:GOTO @LOOP
140 IF K=29 && X<31 X=X+1:GOTO @LOOP
150 IF K=30 && Y>3 Y=Y-1:GOTO @LOOP
160 IF K=31 && Y<22 Y=Y+1:GOTO @LOOP
170 IF K>=32 && K<=126 LC X,Y:?CHR$(K);:X=X+1
180 @CHK:IF X>=32 X=0:Y=Y+1
190 IF Y>=23 CLS:?"TYPE KEYS (ESC=STOP)":Y=3
200 GOTO @LOOP
```

#### ② FACES GameBoy ゲーム＆ボタンテスト（`faces_gb`）
- **Description**: `?"MJ FACES GBKEY"` に切り替え、十字キー（`!IN(1..4)`）でキャラを動かして `*` を集めます。A / B / SELECT / START（`START` でスコアリセット、`SELECT` で `*` 再配置）の **全 8 ボタン** に反応し、押したボタンが上段の `LAST:` に表示されます。
- **Download**: `?"MJ GSP faces_gb"`

```basic
NEW
10 'FACES GameBoy 8-Button Test
20 CLS:?"MJ FACES GBKEY"
30 X=15:Y=12:S=0:A=RND(30)+1:B=RND(18)+4:Z=0
40 @LOOP
50 U=!IN(1):D=!IN(2):L=!IN(3):R=!IN(4):F=BTN()
60 FOR I=0 TO 7:K=INKEY():IF K GSB @KEY
70 NEXT
80 LC 0,0:?"FACES GB  SC:";S;" LAST:";:IF Z ?CHR$(Z);"  "; ELSE ?"-  ";
90 LC 0,1:?"U:";U;" D:";D;" L:";L;" R:";R;" BTN:";F;" "
100 LC X,Y:?" ";
110 X=X+R-L:Y=Y+D-U
120 IF X<1 X=1
130 IF X>30 X=30
140 IF Y<3 Y=3
150 IF Y>22 Y=22
160 LC A,B:?"*";
170 LC X,Y:?CHR$(236);
180 IF X=A && Y=B S=S+1:BEEP 10,4:A=RND(30)+1:B=RND(18)+4
190 WAIT 3:GOTO @LOOP
200 @KEY
210 IF K=32 Z=65:BEEP 5,3:RTN
220 IF K=66 Z=66:BEEP 20,3:RTN
230 IF K=90 Z=83:BEEP 30,3:LC A,B:?" ";:A=RND(30)+1:B=RND(18)+4:RTN
240 IF K=10 Z=84:BEEP 40,5:S=0:LC 10,11:?"RESET!":WAIT 15:CLS
250 RTN
```

#### ③ FACES 電卓パネル（`faces_calc`）
- **Description**: `?"MJ FACES KBD"` で電卓パネル（`0-9`, `+`, `-`, `*`, `/`, `=`, `C`）から 4 則演算を行うテストプログラムです（押したキーの ASCII コードも下部に表示されます）。
- **Download**: `?"MJ GSP faces_calc"`

```basic
NEW
10 'FACES Calculator Test
20 CLS:?"MJ FACES KBD"
30 A=0:N=0:O=0:F=0
40 LC 0,0:?"=== FACES CALCULATOR ==="
50 LC 0,1:?"KEYS: 0-9 + - * / = C"
60 @DRAW
70 LC 0,3:?"[ ";
80 IF F ?N; ELSE ?A;
90 ?" ] ";:IF O ?CHR$(O); ELSE ?" ";
100 ?"              "
110 @LOOP
120 K=INKEY():IF K=0 WAIT 1:GOTO @LOOP
130 BEEP 35,2:LC 0,6:?"KEY:";K;" ";
140 IF K>=32 && K<=126 ?CHR$(K);" "; ELSE ?"[CTL]";
150 IF K>=48 && K<=57 GSB @NUM:GOTO @DRAW
160 IF K=43 OR K=45 OR K=42 OR K=47 GSB @OP:GOTO @DRAW
170 IF K=61 OR K=10 GSB @EQ:GOTO @DRAW
180 IF K=67 OR K=99 OR K=65 OR K=97 OR K=8 A=0:N=0:O=0:F=0:LC 0,5:?"          ":GOTO @DRAW
190 GOTO @LOOP
300 @NUM
310 IF F=0 N=0:F=1
320 IF N<3200 N=N*10+(K-48)
330 RTN
340 @OP
350 IF F GSB @DO ELSE O=K:RTN
360 O=K:N=0:F=0:RTN
370 @EQ
380 IF F=0 && O=0 RTN
390 GSB @DO:O=0:N=0:F=0:RTN
400 @DO
410 IF O=0 A=N:RTN
420 IF O=43 A=A+N:RTN
430 IF O=45 A=A-N:RTN
440 IF O=42 A=A*N:RTN
450 IF O<>47 RTN
460 IF N<>0 A=A/N ELSE LC 0,5:?"DIV BY 0!":BEEP 50,10
470 RTN
```

#### ④ FACES ジョイスティック（`0x5E` / `faces_joy`）
- **Description**: 自動検出された FACES Joystick の `ANA(0)`（X）、`ANA(1)`（Y）、押込ボタン（`!IN(2)` / `BTN()`）を画面の十字カーソル `+` と数値で表示します。スティックを押し込むと軌跡（お絵かき）モードの ON / リセットが切り替わります。
- **Download**: `?"MJ GSP faces_joy"`

```basic
NEW
10 'FACES Joystick Test (0x5E)
20 CLS:?"=== FACES JOYSTICK (0x5E) ==="
30 ?"PUSH=PEN/CLR  ESC=STOP"
40 P=15:Q=12:E=0
50 @LOOP
60 X=ANA(0):Y=ANA(1):B=(!IN(2)+BTN())>0
70 LC 0,1:?"X:";X;"  Y:";Y;"  PUSH:";B;"  "
80 U=1+X*29/1023:V=3+Y*19/1023
90 IF U<>P OR V<>Q GSB @MV
100 LC U,V:?"+";:P=U:Q=V
110 IF B GSB @PUSH
120 WAIT 2:GOTO @LOOP
200 @MV:LC P,Q:IF E ?"."; ELSE ?" ";
210 RTN
300 @PUSH:BEEP 15,3:E=1-E
310 IF E=0 CLS:?"=== FACES JOYSTICK (0x5E) ===":?"PUSH=PEN/CLR  ESC=STOP":LC U,V:?"+";
320 WAIT 15:RTN
```

### 4-12. M5 ENV Unit Temp/Humidity/Pressure Monitor（`MJ ENV` / `env_demo`）
- **Name**: M5 ENV Unit Temp/Humidity/Pressure Monitor
- **Description**: Grove I2C に繋いだ初代 ENV ユニット（`DHT12 0x5C` + `BMP280 0x76`）や ENV II（`SHT30+BMP280`）から、約 3 秒おき（or `BTN` 押下時）に温度・湿度・気圧を読み取って表示します。
- **Download**: `?"MJ GSP env_demo"`

```basic
NEW
10 'M5 ENV Sensor Demo (MJ ENV)
20 CLS:?"=== M5 ENV MONITOR ==="
30 ?"BTN=NOW (ESC TO STOP)"
40 @LOOP
50 ?"MJ ENV"
60 FOR I=0 TO 48
70 K=INKEY():IF K ?CHR$(K);:IF K=10 I=48
80 IF K=0 WAIT 1
90 NEXT
100 FOR W=0 TO 35:IF BTN() W=35
110 WAIT 5:NEXT
120 GOTO @LOOP
```

### <img src="../images/atom-color-128.png" height="24" align="absmiddle" alt=""> 4-13. ATOMIC GPS Base Raw NMEA Monitor（`gps_mon`）
- **Name**: ATOMIC GPS Base Raw NMEA Monitor
- **Description**: M5Atom Lite ＋ ATOMIC GPS Base（非 v2.0 系、`GPS TX → G22`）から届く生の NMEA-0183 センテンスを受信表示します。受信ごとに LED が青⇔シアンで切り替わり、`BTN()` 押下で `UART 0,0` を実行して綺麗に終了します。
- **Download**: `?"MJ GSP gps_mon"`

```basic
NEW
10 'Atomic GPS NMEA Monitor
20 ?"MJ PIN UART 21 22":WAIT 5:FOR I=0 TO 15:K=INKEY():NEXT
30 ?"GPS MONITOR (BTN=STOP)":BPS 9600:UART 0,1:F=0
40 @LP:IF BTN() UART 0,0:LED 0:?"GPS STOP":END
50 K=INKEY():IF K=0 GOTO @LP
60 IF K=36 F=!F:LED 4+F*2
70 ?CHR$(K);:GOTO @LP
```

### <img src="../images/atom-color-128.png" height="24" align="absmiddle" alt=""> 4-14. ATOMIC GPS Base Google Maps Coordinates（`gps_map`）
- **Name**: ATOMIC GPS Base Google Maps Coordinates（5秒おき）
- **Description**: M5Atom Lite ＋ ATOMIC GPS Base の `$GNRMC` を解析し、5 秒おきに測位状態（`A`/`V`）・JST 時刻・Google マップにそのまま貼り付けられる **10進数緯度経度（小数点以下6桁）** を表示します（LED は未測位 `V`=青 / 測位 `A`=緑、本体ボタンで停止）。
- **Download**: `?"MJ GSP gps_map"`

```basic
NEW
10 'GPS Map 5s (Atomic GPS Base)
20 ?"MJ PIN UART 21 22":WAIT 5:CLK:BPS 9600:UART 0,1:A=#700:N=4
30 @LP:IF BTN() UART 0,0:LED 0:END
40 K=INKEY():IF K=10 GSB @P:P=0:GOTO @LP
50 IF K>31 IF P<110 POKE A+P,K:P=P+1
60 GOTO @LP
70 @P:IF P<10||PEEK(A+3)!=82||PEEK(A+5)!=67 RTN
80 C=0:[12]=0:FOR I=0 TO P-1:IF PEEK(A+I)=44 IF C<9 C=C+1:[10+C]=I+1
90 NEXT:IF ![12] RTN
100 S=PEEK(A+[12]):LED 4-(S=65)*2:N=(N+1)%5:IF N RTN
110 ?CHR$(S);" ";:IF [12]-[11]>6 GSB @T ELSE ?"--:--:--";
120 IF S!=65 ?" WAIT FIX":RTN
130 ?" ";:IF PEEK(A+[14])=83 ?"-";
140 X=[13]:Y=[14]-1:GSB @L:?",";:IF PEEK(A+[16])=87 ?"-";
150 X=[15]:Y=[16]-1:GSB @L:?:RTN
160 @T:U=[11]:?DEC$((PEEK(A+U)*10+PEEK(A+U+1)-519)%24,2);
170 FOR I=2 TO 5:IF I%2=0 ?":";
180 ?CHR$(PEEK(A+U+I));:NEXT:RTN
190 @L:Z=0:FOR I=X TO Y-1:IF PEEK(A+I)=46 Z=I
200 NEXT:IF Z<X+3 ?"0";:RTN
210 FOR I=X TO Z-3:?CHR$(PEEK(A+I));:NEXT:".";:R=PEEK(A+Z-2)*10+PEEK(A+Z-1)-528
220 FOR I=1 TO 6:W=0:IF Z+I<Y W=PEEK(A+Z+I)-48
230 R=R*10+W:?R/60;:R=R%60:NEXT:RTN
```

### 4-15. 0.96" Dual-Color OLED 6-App Launcher（`oled_launcher`）
- **Name**: 0.96" Dual-Color OLED 6-App Launcher（`oled_launcher`）
- **Description**: 汎用 ESP32 ＋ 0.96インチ 2色 OLED（SSD1306 / I2C `0x3C`）向けの自動起動ランチャー（`SAVE 0` 用）。起動時に保存済み Wi-Fi へ自動接続し、`BOOT` ボタン短押しで選択・長押しで Slot 1〜6 のアプリを `LRUN` します。
- **Download**: `?"MJ GSP oled_launcher"`

<img src="../images/oled_launcher.jpeg" alt="0.96インチ 2色 OLED 6アプリ切替ランチャー" width="210">

```basic
NEW
1 'ARUN
2 CLV:POKE#700,0,#AE,#8D,#14,#20,0,#A1,#C8,#AF:Z=I2CW(60,#700,9)
3 ?"MJ APC"
4 CLS:LC2,0:?"2C LAUNCHER":LC1,1:?"TAP:+ HOLD:GO"
5 LC1,2:?"1.JUMP!":LC1,3:?"2.STACK!":LC1,4:?"3.UFO SHOT!"
6 LC1,5:?"4.2C SLOT!":LC1,6:?"5.WIFI CLOCK":LC1,7:?"6.WEATHER"
7 S=1:GSB18:X=0:Y=2:C=62:GSB19
9 IF !BTN() WAIT2:GOTO9
10 T=0
11 WAIT2:T=T+1:IF BTN()*(T<20) GOTO11
12 IF T>=20 BEEP10,8:GOTO15
13 BEEP20,2:X=0:Y=1+S:C=32:GSB19:S=S%6+1:Y=1+S:C=62:GSB19:GOTO9
15 WAIT2:IF BTN() GOTO15
16 LRUN S
18 FORI=0TO7:FORX=0TO15:C=PEEK(#900+I*32+X):Y=I:GSB19:NEXT:NEXT:RTN
19 POKE#700,0,#21,X*8,127,#22,Y,Y:Z=I2CW(60,#700,7)
20 POKE#700,#40:FORJ=0TO7:B=0
21 FORK=0TO7:IFPEEK(C*8+K)&(128>>J) B=B|(1<<K)
22 NEXT:POKE#701+J,B:NEXT:Z=I2CW(60,#700,9):RTN
```

### 4-16. 0.96" Dual-Color OLED 1-Button Jump Game（`oled_jump`）
- **Name**: 0.96" Dual-Color OLED 1-Button Jump Game（`oled_jump`）
- **Description**: 黄色エリアにスコア／ハイスコア、青色エリアにプレイ画面を配置したチラつき削減版ジャンプゲーム（Slot 1 用）。`BOOT` ボタンor `Space` で障害物を飛び越えます。
- **Download**: `?"MJ GSP oled_jump"`

<img src="../images/oled_jump.png" alt="0.96インチ 2色 OLED 1ボタン・ジャンプゲーム" width="160">

```basic
NEW
10 CLV:H=0:FORI=9TO16:POKE#700+I,0:NEXT
20 POKE#700,0,#AE,#8D,#14,#20,0,#A1,#C8,#AF:R=I2CW(60,#700,9)
30 CLS:LC5,0:?"JUMP!":LC4,1:?"HI:";H:LC4,4:?"PUSH BTN":GSB400
40 IF !BTN()*(INKEY()<>32) GOTO40
50 CLS:?"S:0":LC2,5:?">":LC0,1:?"================":GSB400
60 P=5:V=0:E=15:F=5:S=0:BEEP10,5
70 Q=P:IF (P=5)*(BTN()+(INKEY()=32)) V=-2:BEEP20,3
80 P=P+V:IF V<0 V=V+1 ELSE IF P<5 P=P+1
90 IF P>=5 P=5:V=0
100 IF P<>Q X=2:Y=Q:C=32:GSB500:Y=P:C=62:GSB500
110 E=E-1:IF E<0 X=0:Y=F:C=32:GSB500:E=15:F=5-RND(2):S=S+10:LC2,0:?S:GSB600
120 X=E:Y=F:C=42:W=17-(E=15)*8:GSB500:W=9
130 IF E=2 AND P=F GOTO150
140 WAIT3:GOTO70
150 BEEP30,20:IF S>H H=S
160 LC5,3:?"OVER!":LC4,5:?"RETRY?":GSB400:WAIT20
170 IF !BTN()*(INKEY()<>32) GOTO170
180 GOTO30
400 W=9:FORY=0TO7:FORX=0TO15:C=PEEK(#900+Y*32+X):GSB500:NEXT:NEXT:RTN
500 POKE#700,0,#21,X*8,127,#22,Y,Y:R=I2CW(60,#700,7)
510 POKE#700,#40:FORJ=0TO7:B=0
520 FORK=0TO7:IFPEEK(C*8+K)&(128>>J) B=B|(1<<K)
530 NEXT:POKE#701+J,B:NEXT:R=I2CW(60,#700,W):RTN
600 FORX=2TO5:Y=0:C=PEEK(#900+X):GSB500:NEXT:RTN
```

### 4-17. 0.96" Dual-Color OLED Block Stacker（`oled_stack`）
- **Name**: 0.96" Dual-Color OLED Block Stacker（`oled_stack`）
- **Description**: 左右に動くブロックを `BOOT` ボタンで止めて積み上げ、上の黄色エリア（`Y=1`）を目指すタイミングゲーム（Slot 2 用）。
- **Download**: `?"MJ GSP oled_stack"`

<img src="../images/oled_stack.png" alt="0.96インチ 2色 OLED ブロック積みゲーム" width="160">

```basic
NEW
10 CLV
20 POKE#700,0,#AE,#8D,#14,#20,0,#A1,#C8,#AF:R=I2CW(60,#700,9)
30 CLS:LC4,0:?"2C STACK!":LC2,3:?"GOAL:YELLOW!"
35 LC3,5:?"PUSH BTN":GSB400
40 IF !BTN()*(INKEY()<>32) GOTO40
50 CLS:?"STACK!  LV:1":GSB400
60 Y=7:L=5:W=6:V=1
70 P=0:D=1:FORX=0TOW-1:C=35:GSB500:NEXT
80 WAIT 4+Y
90 IF BTN() OR INKEY()=32 GOTO120
100 Q=P:P=P+D
105 IF D>0 X=Q:C=32:GSB500:X=P+W-1:C=35:GSB500
110 IF D<0 X=Q+W-1:C=32:GSB500:X=P:C=35:GSB500
115 IF P<=0 OR P+W>=16 D=-D
118 GOTO80
120 BEEP15,5:IF Y<7 W=W-ABS(P-L):IF P>L L=P
125 IF Y=7 L=P
130 IF W<=0 BEEP30,20:LC3,0:?"GAME OVER!":GSB400:GOTO200
140 FORX=0TO15:C=32+(X>=L)*(X<L+W)*3:GSB500:NEXT
150 Y=Y-1:IF Y>=1 GOTO70
160 BEEP10,30:LC2,0:?"CLEAR! W=";W:GSB400
200 WAIT20:IF BTN() OR INKEY()=32 GOTO200
210 IF !BTN()*(INKEY()<>32) GOTO210
220 GOTO30
400 FORI=0TO7:FORX=0TO15:C=PEEK(#900+I*32+X):Y=I:GSB500:NEXT:NEXT:RTN
500 POKE#700,0,#21,X*8,127,#22,Y,Y:R=I2CW(60,#700,7)
510 POKE#700,#40:FORJ=0TO7:B=0
520 FORK=0TO7:IFPEEK(C*8+K)&(128>>J) B=B|(1<<K)
530 NEXT:POKE#701+J,B:NEXT:R=I2CW(60,#700,9):RTN
```

### 4-18. 0.96" Dual-Color OLED UFO Shooter（`oled_ufo`）
- **Name**: 0.96" Dual-Color OLED UFO Shooter（`oled_ufo`）
- **Description**: 上の黄色エリアを飛ぶ UFO（`W`）を、下の青色エリアの砲台 `A` から `BOOT` ボタンで撃ち落とす 1 ボタンシューティング（Slot 3 用）。
- **Download**: `?"MJ GSP oled_ufo"`

<img src="../images/oled_ufo.png" alt="0.96インチ 2色 OLED UFO撃ちシューティング" width="160">

```basic
NEW
10 CLV
20 POKE#700,0,#AE,#8D,#14,#20,0,#A1,#C8,#AF:R=I2CW(60,#700,9)
30 CLS:LC3,0:?"UFO SHOT!":LC4,3:?"HIT UFO!":LC4,5:?"PUSH BTN":GSB400
40 IF !BTN()*(INKEY()<>32) GOTO40
50 CLS:?"S:0":LC10,0:?"L:5":LC7,7:?"A":GSB400
60 S=0:L=5:U=7:D=1:M=0:W=4:BEEP10,5
80 WAIT W
90 IF !M*(BTN()+(INKEY()=32)) M=6:X=7:Y=6:C=124:GSB500:BEEP25,2
100 Q=U:U=U+D:X=Q:Y=1:C=32:GSB500:X=U:C=87:GSB500:IF U<=0 OR U>=15 D=-D
120 IF !M GOTO80
130 X=7:Y=M:C=32:GSB500:M=M-1
140 IF M>1 X=7:Y=M:C=124:GSB500:GOTO80
150 M=0:IF U=7 GOTO170
160 BEEP40,10:L=L-1:X=12:Y=0:C=48+L:GSB500:IF L GOTO80
165 GOTO190
170 BEEP10,8:S=S+10:IF W>1 W=W-1
175 LC2,0:?S:FORX=2TO5:Y=0:C=PEEK(#900+X):GSB500:NEXT:GOTO80
190 BEEP30,20:LC5,3:?"OVER!":LC4,5:?"RETRY?":GSB400
200 WAIT20:IF !BTN()*(INKEY()<>32) GOTO200
210 GOTO30
400 FORI=0TO7:FORX=0TO15:C=PEEK(#900+I*32+X):Y=I:GSB500:NEXT:NEXT:RTN
500 POKE#700,0,#21,X*8,127,#22,Y,Y:R=I2CW(60,#700,7)
510 POKE#700,#40:FORJ=0TO7:B=0
520 FORK=0TO7:IFPEEK(C*8+K)&(128>>J) B=B|(1<<K)
530 NEXT:POKE#701+J,B:NEXT:R=I2CW(60,#700,9):RTN
```

### 4-19. 0.96" Dual-Color OLED Slot Machine（`oled_slot`）
- **Name**: 0.96" Dual-Color OLED Slot Machine（`oled_slot`）
- **Description**: 3 つのリールを `BOOT` ボタンで順番に止めて揃えるスロットマシン（Slot 4 用）。`777` で +500 コイン！
- **Download**: `?"MJ GSP oled_slot"`

<img src="../images/oled_slot.png" alt="0.96インチ 2色 OLED スロットマシン" width="160">

```basic
NEW
10 CLV:M=100:T="7$*#@"
20 POKE#700,0,#AE,#8D,#14,#20,0,#A1,#C8,#AF:Z=I2CW(60,#700,9)
30 CLS:LC5,0:?"C:";M:LC4,1:?"777:500"
40 LC2,3:?"[ ] [ ] [ ]":LC5,6:?"PUSH!":GSB400
60 WAIT10:IF BTN()+(INKEY()=32) GOTO60
65 M=M-10:GSB600:R=0:BEEP10,3
70 FORI=R TO 2:[I]=([I]+1)%5:X=3+I*4:Y=3:C=PEEK(T+[I]):GSB500:NEXT
80 WAIT4:IF !BTN()*(INKEY()<>32) GOTO70
90 BEEP20,4:R=R+1
100 WAIT10:IF BTN()+(INKEY()=32) GOTO100
110 IF R<3 GOTO70
120 W=([0]=[1] OR [1]=[2] OR [0]=[2])*20
125 IF [0]=[1] AND [1]=[2] W=100+([0]=0)*400
130 M=M+W:BEEP10+(W=0)*30,10
140 LC3,5:IF W ?"WIN+";W ELSE ?"MISS!"
150 GSB600:IF M<=0 LC3,5:?"OVER!":M=100
160 FORX=3TO10:Y=5:C=PEEK(#900+160+X):GSB500:NEXT
170 IF !BTN()*(INKEY()<>32) GOTO170
180 GOTO60
400 FORI=0TO7:FORX=0TO15:C=PEEK(#900+I*32+X):Y=I:GSB500:NEXT:NEXT:RTN
500 POKE#700,0,#21,X*8,127,#22,Y,Y:Z=I2CW(60,#700,7)
510 POKE#700,#40:FORJ=0TO7:B=0
520 FORK=0TO7:IFPEEK(C*8+K)&(128>>J) B=B|(1<<K)
530 NEXT:POKE#701+J,B:NEXT:Z=I2CW(60,#700,9):RTN
600 LC7,0:?M;" ":Y=0:FORX=7TO10:C=PEEK(#900+X):GSB500:NEXT:RTN
```

### 4-20. 0.96" Dual-Color OLED Wi-Fi NTP 2x Clock（`oled_clock`）
- **Name**: 0.96" Dual-Color OLED Wi-Fi NTP 2x Clock（`oled_clock`）
- **Description**: MicJack の `MJ NTP` で時刻を取得し、黄色エリアに日付、青色エリアに 2 倍角（16×16 ドット）のデジタル時刻を表示する卓上時計（Slot 5 用）。
- **Download**: `?"MJ GSP oled_clock"`

<img src="../images/oled_clock.png" alt="0.96インチ 2色 OLED Wi-Fi NTP 2倍角デジタル時計" width="160">

```basic
NEW
10 CLV:POKE#700,0,#AE,#8D,#14,#20,0,#A1,#C8,#AF:Z=I2CW(60,#700,9)
20 CLS:LC1,0:?"2C WIFI CLOCK":LC4,7:?"BTN:SYNC"
30 FORI=0TO7:FORX=0TO15:C=PEEK(#900+I*32+X):Y=I:GSB500:NEXT:NEXT
40 FORI=0TO25:POKE#740+I,0:NEXT
50 ?"MJ NTP":N=0:T=0
60 K=INKEY():IF K=0 WAIT1:T=T+1:IF T<400 GOTO60 ELSE GOTO50
70 IF K=39 N=0:GOTO60
80 IF K=10 GOTO100
90 IF N<24 POKE#720+N,K:N=N+1
95 GOTO60
100 IF N<19 GOTO150
110 FORI=0TO9:C=PEEK(#720+I):IF C<>PEEK(#740+I) POKE#740+I,C:X=3+I:Y=1:GSB500
120 NEXT
130 FORI=0TO7:C=PEEK(#72B+I):IF C<>PEEK(#74B+I) POKE#74B+I,C:X=I:GSB600
140 NEXT
150 WAIT 45:IF BTN() BEEP20,4
160 GOTO50
500 POKE#700,0,#21,X*8,127,#22,Y,Y:Z=I2CW(60,#700,7)
510 POKE#700,#40:FORJ=0TO7:B=0
520 FORK=0TO7:IFPEEK(C*8+K)&(128>>J) B=B|(1<<K)
530 NEXT:POKE#701+J,B:NEXT:Z=I2CW(60,#700,9):RTN
600 FORP=0TO1:POKE#700,0,#21,X*16,127,#22,4+P,4+P:Z=I2CW(60,#700,7)
610 POKE#700,#40:FORJ=0TO7:B=0:FORK=0TO3:IFPEEK(C*8+P*4+K)&(128>>J) B=B|(3<<(K*2))
620 NEXT:POKE#701+J*2,B:POKE#702+J*2,B:NEXT:Z=I2CW(60,#700,17):NEXT:RTN
```

### 4-21. 0.96" Dual-Color OLED Weather Monitor（`oled_weather`）
- **Name**: 0.96" Dual-Color OLED Weather Monitor（`oled_weather`）
- **Description**: `MJ GET` で `wttr.in` から現在の地域・天気（半角カタカナ変換）・気温・湿度を取得して 2 色 OLED に表示します（Slot 6 用、`BOOT` ボタンで再取得）。
- **Download**: `?"MJ GSP oled_weather"`

<img src="../images/oled_weather.png" alt="0.96インチ 2色 OLED ネット天気・気温モニター" width="160">

```basic
NEW
1 CLV:POKE#700,0,#AE,#8D,#14,#20,0,#A1,#C8,#AF:Z=I2CW(60,#700,9)
2 CLS:LC3,0:?"2C WEATHER":LC0,3:?"WTH :WAIT":GSB18
3 ?"MJ GET wttr.in/?format=%l|%C|%t|%h"
4 T=0:N=0:Y=1:X=0:CLS:LC3,0:?"2C WEATHER":LC4,7:?"BTN:RE"
5 LC0,3:?"WTH :":LC0,5:?"TEMP:":LC0,6:?"HUM :"
6 K=INKEY():IF K=0 WAIT1:T=T+1:IF T<400 GOTO6 ELSE GOTO12
7 IF K=10 GOTO12
8 IF K>127 GOTO6
9 IF K=124 N=N+1:X=6*(N>0):Y=1+(N=1)*2+(N=2)*4+(N=3)*5:GOTO6
10 IF X<16 POKE#900+Y*32+X,K:X=X+1
11 T=0:GOTO6
12 A=PEEK(#966):W=A*256+PEEK(#967):LC5,3:?"           ":LC6,3
13 IF W=21365 OR W=17260 ?CHR$(202,218)
14 IF A=79 OR A=80 OR W=17263 ?CHR$(184,211,216)
15 IF A=82 OR A=68 OR W=21352 ?CHR$(177,210)
16 IF W=21358 ?CHR$(213,183)
17 GSB18:WAIT2:IF !BTN()*(INKEY()<>32) GOTO17 ELSE BEEP20,4:GOTO2
18 FORI=0TO7:FORX=0TO15:C=PEEK(#900+I*32+X):Y=I:GSB19:NEXT:NEXT:RTN
19 POKE#700,0,#21,X*8,127,#22,Y,Y:Z=I2CW(60,#700,7)
20 POKE#700,#40:FORJ=0TO7:B=0
21 FORK=0TO7:IFPEEK(C*8+K)&(128>>J) B=B|(1<<K)
22 NEXT:POKE#701+J,B:NEXT:Z=I2CW(60,#700,9):RTN
```

### 4-22. Touchscreen Paint Tool（`touch_paint`）
- **Name**: Touchscreen Paint Tool（`touch_paint`）
- **Target Boards**: M5Stack Core2 / CoreS3、or `MJ TOUCHPIN` で XPT2046 を有効化した外付け液晶モデル
- **Description**: `ANA(10)`（押下判定）と `ANA(13), ANA(14)`（画面の文字座標）を使って、画面上をタッチペンや指でなぞってお絵描きできるツールです。IchigoJam フォントのグラデーションブロック（文字コード `1`=100%白、`2`=75%、`3`=50%、`4`=25%、`[ERS]`=黒/消去）を画面下のパレットからタッチで切り替えられます（`POKE #900+...` で描画するため右端・右下でもスクロールしません）。
- **Download**: `?"MJ GSP touch_paint"`

<img src="../images/touch_paint.png" alt="Touchscreen Paint Tool" width="135">

```basic
NEW
10 CLS:P=1:GSB 300:GSB 200
20 IF BTN() LRUN 0
25 IF !ANA(10) WAIT 2:GOTO 20
30 X=ANA(13):Y=ANA(14):IF Y=0&&X>=29 BEEP 30,2:WAIT 10:LRUN 0
40 IF Y=23 GSB 100:GOTO 20
50 POKE #900+X+Y*32,P:WAIT 1:GOTO 20
100 IF X<5 CLS:GSB 200:BEEP 10,3:WAIT 15:RTN
110 IF X>=6&&X<9 P=1:BEEP 20,2
120 IF X>=10&&X<13 P=2:BEEP 20,2
130 IF X>=14&&X<17 P=3:BEEP 20,2
140 IF X>=18&&X<21 P=4:BEEP 20,2
150 IF X>=22&&X<27 P=32:BEEP 15,2
160 GSB 200:WAIT 10:RTN
200 LC 29,0:?"[X]";:LC 0,23:?"[CLR] [ ] [ ] [ ] [ ] [ERS] P: ";
210 FOR I=1 TO 4:POKE #900+23*32+3+I*4,I:NEXT
220 POKE #900+23*32+30,P:RTN
300 FOR Y=12 TO 19:W=Y-12
310 FOR X=8-W TO 10+W:D=(Y>14)+(Y>16)+(Y>18)+1
320 POKE #900+X+Y*32,D:NEXT:NEXT
330 FOR Y=3 TO 7:FOR X=23 TO 27
340 R=ABS(X-25)+ABS(Y-5):IF R<=2 POKE #900+X+Y*32,(R=2)*2+1
350 NEXT:NEXT
360 FOR Y=17 TO 21:FOR X=0 TO 31:IF Y<20&&X<18 GOTO 380
370 D=4:IF ABS(X-25)<=2-(Y-17)/2 D=2+(Y>19)
375 POKE #900+X+Y*32,D
380 NEXT:NEXT:LC 2,2:?".   *   .":LC 5,6:?"*":LC 10,4:?".":RTN
```

### 4-23. Touchscreen 3×3 Whack-a-Mole（`touch_mogura`）
- **Name**: Touchscreen 3×3 Whack-a-Mole（`touch_mogura`）
- **Target Boards**: M5Stack Core2 / CoreS3、or `MJ TOUCHPIN` で XPT2046 を有効化した外付け液晶モデル
- **Description**: 画面いっぱいに並んだ 3×3 の穴（土台グラデーション付き）から、宇宙人キャラと爆弾が飛び出します。キャラを叩くと `*HIT*`（+1点）、爆弾を叩くと `BOOM!`（-2点）になる見た目もゲーム性も豪華なモグラ叩きです。
- **Download**: `?"MJ GSP touch_mogura"`

<img src="../images/touch_mogura.png" alt="Touchscreen 3×3 Whack-a-Mole" width="135">

```basic
NEW
10 CLS:S=0:T=300:LC 4,8:?"=== TOUCH MOGURA DX ===":LC 8,12:?"TOUCH TO START"
20 IF BTN() LRUN 0
25 IF !ANA(10) WAIT 2:GOTO 20
30 BEEP 20,4:WAIT 15:CLS:GSB 200
40 H=RND(9):X=5+(H%3)*10:Y=5+(H/3)*6:B=(RND(5)=0):C=236-B*3
50 LC X-1,Y:?CHR$(32,C,32);:W=20
60 LC 0,0:?"SCORE:";DEC$(S,3);"   TIME:";DEC$(T/10,2);"      [X]";
65 IF BTN() LRUN 0
70 IF ANA(10) IF ANA(14)=0&&ANA(13)>=29 BEEP 30,2:WAIT 10:LRUN 0
75 IF ANA(10) IF ABS(ANA(13)-X)<=3&&ABS(ANA(14)-Y)<=2 GOTO 110
80 WAIT 2:T=T-1:W=W-1:IF T<=0 GOTO 150
90 IF W>0 GOTO 60
100 LC X-1,Y:?"   ";:IF T>0 GOTO 40
110 IF B S=S-(S>1)*2:LC X-2,Y:?"BOOM!":BEEP 50,12 ELSE S=S+1:LC X-2,Y:?"*HIT*":BEEP 10,3
120 WAIT 6:LC X-2,Y:?"     ";:GOTO 40
150 CLS:LC 10,9:?"TIME UP!":LC 9,11:?"SCORE: ";S
160 LC 7,14:?"TOUCH TO RETRY":BEEP 30,10:WAIT 30
170 IF !ANA(10) WAIT 2:GOTO 170
180 GOTO 10
200 FOR I=0 TO 8:X=5+(I%3)*10:Y=5+(I/3)*6
210 LC X-3,Y-1:?" .---. ":LC X-3,Y:?"|     |":LC X-3,Y+1:?"'-----'"
220 FOR K=X-3 TO X+3:POKE #900+K+(Y+2)*32,3:NEXT:NEXT:RTN
```

### 4-24. Touchscreen 13-Key Piano（`touch_piano`）
- **Name**: Touchscreen 13-Key Piano（`touch_piano`）
- **Target Boards**: M5Stack Core2 / CoreS3、or `MJ TOUCHPIN` で XPT2046 を有効化した外付け液晶モデル
- **Description**: 画面いっぱいに白鍵 8 本（`C〜C`）と黒鍵 5 本（`C#, D#, F#, G#, A#`）をグラデーションブロックで描画し、タッチした鍵盤が明るく光って `PLAY`（MML）で正確な12音階を鳴らせるタッチピアノです。
- **Download**: `?"MJ GSP touch_piano"`

<img src="../images/touch_piano.png" alt="Touchscreen 13-Key Piano" width="135">

```basic
NEW
10 CLS:PLAY"T180L8O4":LC 10,1:?"TOUCH PIANO":LC 29,0:?"[X]":GSB 200
20 IF !ANA(10) IF O>=0 K=O:O=-1:GSB 300
25 IF BTN() LRUN 0
30 IF !ANA(10) WAIT 1:GOTO 20
40 X=ANA(13):Y=ANA(14):IF Y=0&&X>=29 LRUN 0
45 IF Y<4 GOTO 20
50 K=X/4:IF Y<13 GSB 150
60 IF K<>O IF O>=0 T=K:K=O:O=-1:GSB 300:K=T
70 IF K<>O O=K:GSB 300:GSB 400+K
80 WAIT 2:GOTO 20
150 FOR I=0 TO 4:Z=(I>1)+I:IF ABS(X-(Z*4+3))<=1 K=8+I
160 NEXT:RTN
200 O=-1:FOR K=0 TO 7:GSB 300:NEXT
220 FOR I=0 TO 4:Z=(I>1)+I:C=4:GSB 320:NEXT:RTN
300 IF K>7 I=K-8:Z=(I>1)+I:C=4-(O=K)*2:GSB 320:RTN
310 C=2-(O=K):FOR Y=4 TO 22:FOR X=K*4 TO K*4+2:POKE #900+X+Y*32,C:NEXT:NEXT
315 LC K*4+1,21:?CHR$(65+(K+2)%7);:IF O=K RTN
318 FOR I=0 TO 4:Z=(I>1)+I:C=4:IF Z=K OR Z+1=K GSB 320
319 NEXT:RTN
320 FOR Y=4 TO 12:POKE #900+Z*4+3+Y*32,C:POKE #900+Z*4+4+Y*32,C:NEXT:RTN
400 PLAY"C":RTN
401 PLAY"D":RTN
402 PLAY"E":RTN
403 PLAY"F":RTN
404 PLAY"G":RTN
405 PLAY"A":RTN
406 PLAY"B":RTN
407 PLAY"<C>":RTN
408 PLAY"C#":RTN
409 PLAY"D#":RTN
410 PLAY"F#":RTN
411 PLAY"G#":RTN
412 PLAY"A#":RTN
```

### 4-25. Touchscreen Missile Defense（`touch_defense`）
- **Name**: Touchscreen Missile Defense（`touch_defense`）
- **Target Boards**: M5Stack Core2 / CoreS3、or `MJ TOUCHPIN` で XPT2046 を有効化した外付け液晶モデル
- **Description**: 画面下部にグラデーションの地面と 5 つの街（`###`）が並び、空から降ってくる流星をタッチペンで直接タップして迎撃（`*` 爆発）するアクションゲームです。5 つの街がすべて破壊されるとゲームオーバーになります。
- **Download**: `?"MJ GSP touch_defense"`

<img src="../images/touch_defense.png" alt="Touchscreen Missile Defense" width="135">

```basic
NEW
10 CLS:LC 4,8:?"=== TOUCH DEFENSE ===":IF S LC 9,10:?"SCORE: ";S
15 S=0:L=5:LC 8,12:?"TOUCH TO START"
20 IF BTN() LRUN 0
25 IF !ANA(10) WAIT 2:GOTO 20
30 BEEP 20,4:WAIT 15:CLS:GSB 300:FOR I=0 TO 3:GSB 200:NEXT
40 LC 0,0:?"SC:";S;"  CITY:";L;"            [X]";
50 IF BTN() LRUN 0
55 IF ANA(10) GSB 150
60 FOR I=0 TO 3:LC [I],[I+4]:?" ";:[I+4]=[I+4]+1
70 [I]=[I]+[I+8]:IF [I]<1 OR [I]>30 [I+8]=-[I+8]:[I]=[I]+[I+8]
80 IF [I+4]>=21 GSB 250 ELSE LC [I],[I+4]:?CHR$(233);
90 NEXT:IF L<=0 BEEP 40,12:WAIT 30:GOTO 10
100 WAIT 4:GOTO 40
150 X=ANA(13):Y=ANA(14):IF Y=0&&X>=29 LRUN 0
155 IF Y<1 OR Y>20 RTN
160 LC X,Y:?"*";:BEEP 15,2
170 FOR J=0 TO 3:IF ABS(X-[J])<=2&&ABS(Y-[J+4])<=2 S=S+10:LC [J],[J+4]:?" ";:I=J:GSB 200:BEEP 8,3
180 NEXT:WAIT 2:LC X,Y:?" ";:RTN
200 [I]=RND(28)+2:[I+4]=RND(3)+1:[I+8]=RND(3)-1:RTN
250 C=([I]-1)/6:IF [12+C] [12+C]=0:L=L-1:LC C*6+2,21:?"   ":BEEP 50,10
260 GSB 200:RTN
300 FOR X=0 TO 31:POKE #900+X+22*32,3:POKE #900+X+23*32,4:NEXT
310 FOR C=0 TO 4:[12+C]=1:LC C*6+2,21:?"###";:NEXT:RTN
```

### 4-26. 16-Color GJ Flash & microSD Auto Launcher（`touch_launcher`）
- **Name**: 16-Color GJ Flash & microSD Auto Launcher（`touch_launcher`）
- **Target Boards**: M5Stack Core2 / CoreS3、or `MJ TOUCHPIN` で XPT2046 を有効化した外付け液晶モデル
- **Description**: Slot 0 に保存（`SAVE 0`）しておくと `1 'ARUN` により電源オンで自動起動し、**GraphicJack (`GJ`) の 16色カード UI** で本体スロット（`1〜19`）と microSD（`/ij/` 内の `.bas` / `.txt`）のプログラム名（先頭行 `'タイトル`）を自動取得して一覧表示します。右端の `↑` / `↓` で 5 件ずつページ切り替えができます。
- **Download**: `?"MJ GSP touch_launcher"`

<img src="../images/touch_launcher.png" alt="タッチパネルアプリ切替ランチャー" width="135">

```basic
NEW
1 'ARUN
10 ?"GJ CLS":?"GJ BOX 220 44 251 75 13 1":?"GJ BOX 220 124 251 155 13 1"
15 ?"MJ ICNT":N=INKEY()-64
20 ?"MJ SCNT":M=INKEY()-64
25 Z=N+M:P=0:GSB 200
40 IF !ANA(10) WAIT 2:GOTO 40
50 X=ANA(13):Y=ANA(14)
60 IF X>25 O=P:P=P+(Y>12&&P*5+5<Z)-(Y<=12&&P>0):IF P<>O BEEP 20,2:GSB 200:GOTO 90 ELSE GOTO 40
80 I=(Y-3)/4+1:IF Y<3||Y>22||P*5+I-1>=Z GOTO 40
84 IF ANA(10) WAIT 2:GOTO 84
85 BEEP:?"GJ OFF":WAIT 2:IF [I]<100 LRUN [I] ELSE ?"MJ SRUN ";[I]-100:END
90 IF ANA(10) WAIT 2:GOTO 90
95 GOTO 40
200 CLS:LC 29,7:?CHR$(226):LC 29,17:?CHR$(227):LC 0,22:?"GJ BOX 0 4 255 20 11 1":LC 0,22:?"GJ TEXT 16 8 5 IJ LAUNCHER ";P+1;"/";(Z-1)/5+1
210 FOR I=1 TO 5:T=I*4:K=P*5+I-1:Q=T*8-6:C=0:IF K<Z C=9+(K>=N)*5
215 LC 0,22:?"GJ BOX 8 ";Q;" 202 ";Q+18;" ";C;" 1":IF K>=Z GOTO 240
220 LC 0,22:IF K<N ?"MJ INAME ";K:S=INKEY()-64:[I]=S:LC 2,T:?S;". "; ELSE J=K-N:[I]=100+J:?"MJ SNAME ";J:LC 2,T:?"S";J+1;". ";
230 C=INKEY():IF C>31 ?CHR$(C);:GOTO 230
240 NEXT:LC 0,22:?"                        ";:RTN
```

### 4-27. GraphicJack (GJ) 16-Color BG & 12-Sprite Bounce Demo（`gj_demo`）
- **Name**: GraphicJack (GJ) 16-Color BG & 12-Sprite Bounce Demo（`gj_demo`）
- **Target Boards**: LCD 搭載モデル（Core / Core2 / CoreS3 / StickC 系 / AtomS3 / Cardputer / 外付け液晶）
- **Description**: `GraphicJack (GJ)` の 16色内蔵背景 6種（`IMAGE 0〜5`）を切り替えながら、12種類のオリジナル 16色ドット絵スプライト（`PSPR 0〜11`）を並べて表示し、大きなイチゴちゃんがブロック崩しのように上下左右へ跳ね返りながら飛び回ります。タッチまたは本体ボタンで `GJ OFF` してランチャーへ戻ります。
- **Download**: `?"MJ GSP gj_demo"`

<img src="../images/gj_demo.png" alt="GraphicJack 16色デモ" width="135">

```basic
NEW
1 'GAMEJACK DEMO
10 ?"GJ MODE 2":I=1:X=100:Y=100:U=3:V=2:C=0
20 ?"GJ IMAGE ";I
30 FOR J=0 TO 11:?"GJ PSPR ";J;" ";J*20+8;" 56 ";J;" 2":NEXT
40 ?"GJ TEXT 8 8 1 GAMEJACK IMAGE:";I;" (0-5)"
50 ?"GJ TEXT 8 20 5 12 ORIGINAL 16-COL SPRITES!"
60 ?"GJ PSPR 12 ";X;" ";Y;" 0 3"
70 X=X+U:Y=Y+V
80 IF X<=0 X=0:U=RND(3)+2
90 IF X>=232 X=232:U=-(RND(3)+2)
100 IF Y<=0 Y=0:V=RND(3)+2
110 IF Y>=168 Y=168:V=-(RND(3)+2)
120 C=C+1:IF C>60 C=0:I=(I+1)%6:GOTO 20
125 IF BTN()||ANA(10) ?"GJ OFF":WAIT 10:LRUN 0
130 WAIT 2:GOTO 60
```

### 4-28. GraphicJack (GJ) Vertical Car Race（`gj_race`）
- **Name**: GraphicJack (GJ) Vertical Car Race（`gj_race`）
- **Target Boards**: LCD 搭載モデル（Core / Core2 / CoreS3 / StickC 系 / AtomS3 / Cardputer / 外付け液晶）
- **Description**: `GJ` の 16色サーキット背景とユーザー定義スプライト（`DEF` / `DSPR`）を使った縦スクロール・カーレースです。迫りくる敵車を避けながらダイヤを集めてハイスコアを目指します。
- **Controls**: ←/→ キーまたは画面タッチで自車を左右に移動します。画面上端タッチでランチャーへ戻ります。
- **Download**: `?"MJ GSP gj_race"`

<img src="../images/gj_race.png" alt="GJ縦スクロール・カーレース" width="135">

```basic
NEW
1 'GJﾚｰｽ
10 ?"GJ MODE 2":?"GJ DEF 0 00022000002222000C2AA2C00C2112C0002222000C2222C00C2552C000200200"
20 ?"GJ DEF 1 00B00B000CB22BC00CBBBBC000BBBB000CBAABC00CBBBBC000BBBB00000BB000"
30 FOR I=0 TO 3:?"GJ SPR ";I;" 120 0 124 1 2":NEXT:?"GJ DSPR 4 0 0 1 2":?"GJ DSPR 7 0 0 0 2"
50 ?"GJ IMAGE 2":?"GJ BOX 126 0 129 191 0 1":?"GJ PSPR 8 0 0 -1":X=120:S=0:A=70:B=0:E=99:F=9
60 V=3+S/150:IF V>8 V=8
70 L=(L+V)%48:FOR I=0 TO 3:?"GJ SPR ";I;" 120 ";I*48+L-24:NEXT
80 IF ANA(10) T=ANA(13)*8:X=X-(T<X+4)*5+(T>X+12)*5:IF ANA(14)<2 ?"GJ MODE 0":LRUN 0
90 K=INKEY():X=X-(K=28)*6+(K=29)*6:IF X<56 X=56:ELSE IF X>184 X=184
100 B=B+V:IF B>192 B=-20:A=56+RND(128)
110 F=F+V:IF F>192 F=-20:E=56+RND(128)
120 ?"GJ DSPR 4 ";A;" ";B:?"GJ PSPR 6 ";E;" ";F;" 5 2":?"GJ DSPR 7 ";X;" 160"
130 IF ABS(X-E)<14&&ABS(160-F)<14 S=S+50:BEEP:F=200
140 IF ABS(X-A)<12&&ABS(160-B)<13 ?"GJ PSPR 8 ";X;" 160 9 3":BEEP 40,20:?"GJ TEXT 99 88 5 OVER":WAIT 90:GOTO 50
150 S=S+1:?"GJ BOX 54 2 96 9 0 1":?"GJ TEXT 56 2 1 ";S:WAIT 2:GOTO 60
```

### 4-29. GraphicJack (GJ) Paddle Bounce Game（`gj_bounce`）
- **Name**: GraphicJack (GJ) Paddle Bounce Game（`gj_bounce`）
- **Target Boards**: LCD 搭載モデル（Core / Core2 / CoreS3 / 外付け液晶など）
- **Description**: `GJ PAD 2`（左右 3+3 仮想ボタン）と `GJ TITLE` を活用し、宇宙背景の上で跳ね回るスターをパドルで打ち返すバウンスゲームです。
- **Controls**: ←/→ キー、画面タッチ、or `PAD 2` の `<` / `>` ボタンでパドルを操作します。`BTN()`（or `B` ボタン）で終了します。
- **Download**: `?"MJ GSP gj_bounce"`

<img src="../images/gj_bounce.png" alt="GJ パドル・バウンスゲーム" width="135">

```basic
NEW
1 'GJ BOUNCE
10 ?"GJ MODE 2":?"GJ PAD 2":?"GJ TITLE GJ BOUNCE"
20 ?"GJ IMAGE 4":?"GJ BOX 0 0 255 12 12 1"
30 X=120:Y=60:U=3:V=3:P=108:S=0
40 ?"GJ TEXT 8 2 5 SC:";S
50 @LOOP
60 K=INKEY():P=P-(K=28)*8+(K=29)*8
70 IF ANA(10) P=ANA(13)*8-16
80 IF P<8 P=8:ELSE IF P>216 P=216
90 ?"GJ BOX 0 176 255 191 0 1"
100 ?"GJ BOX ";P;" 176 ";P+32;" 181 10 1"
110 ?"GJ PSPR 0 ";X;" ";Y;" 11 2"
120 X=X+U:Y=Y+V
130 IF X<4 X=4:U=ABS(U):BEEP 20,2
140 IF X>236 X=236:U=-ABS(U):BEEP 20,2
150 IF Y<14 Y=14:V=ABS(V):BEEP 20,2
160 IF Y>=160&&Y<=176&&X+12>=P&&X<=P+32&&V>0 V=-V:S=S+10:BEEP 10,3:?"GJ BOX 0 0 96 12 12 1":?"GJ TEXT 8 2 5 SC:";S
170 IF Y>184 BEEP 40,20:?"GJ TEXT 92 88 2 GAME OVER":WAIT 90:GOTO 20
180 IF BTN() ?"GJ PAD 0":?"GJ TITLE OFF":?"GJ MODE 0":LRUN 0
190 WAIT 2:GOTO 50
```

### 11. GraphicJack (GJ) Frame/Color/Skin/PAD Loop Demo（`gj_ui_demo`）
- **Name**: GraphicJack (GJ) Frame/Color/Skin/PAD Loop Demo（`gj_ui_demo` / Slot 11 推奨）
- **Target Boards**: LCD 搭載モデル（周囲に余白がある 320×240 以上のモデル）
- **Description**: `GJ TCOL`（文字色）、`GJ BORDER`（外枠色）、`GJ SKIN`（`0..9`）、`GJ PAD`（`0..8`）、`GJ TITLE`、および `LED 1/0` の各パラメータを一定間隔で切り替えながらループ表示するデモプログラムです。
- **Controls**: `RUN` で開始します。`BTN()` or `ESC` キーを押すと設定を標準に戻して終了します。
- **Download**: `?"MJ GSP gj_ui_demo"`

<img src="../images/gj_ui_demo.png" alt="GJ UIパラメータデモ" width="135">

```basic
NEW
1 'GJ UI DEMO
10 I=0
20 @LOOP
30 C=RND(15)+1:B=RND(16):S=RND(10):P=RND(9)
40 ?"GJ TCOL ";C;" 0"
50 ?"GJ BORDER ";B
60 ?"GJ SKIN ";S
70 ?"GJ PAD ";P
80 ?"GJ TITLE UI DEMO ";I;" S:";S;" P:";P
90 CLS:?"=== GJ UI PARAMETER DEMO ==="
100 ?:?"TCOL  : ";C;" / 0"
110 ?"BORDER: ";B
120 ?"SKIN  : ";S;" (0..9)"
130 ?"PAD   : ";P;" (0..8)"
140 ?:?"LED   : ";I%2:LED I%2
150 ?:?"BTN/ESC: RESET & EXIT"
160 FOR W=0 TO 45
170 IF BTN()||INKEY()=27 GOTO @EXIT
180 WAIT 2:NEXT
190 I=(I+1)%12:GOTO @LOOP
200 @EXIT
210 LED 0:?"GJ TCOL -1":?"GJ BORDER -1":?"GJ SKIN 0":?"GJ PAD 0":?"GJ TITLE OFF":END
```

### 12. GraphicJack (GJ) 4-Way Coin Action（`gj_maze`）
- **Name**: GraphicJack (GJ) 4-Way Coin Action（`gj_maze` / Slot 12 推奨）
- **Target Boards**: LCD 搭載モデル（タッチ対応モデルで `PAD 2` 操作可）
- **Description**: `GJ SKIN 1`・`GJ PAD 2`・`GJ TITLE` を使い、上下左右キーまたは仮想パッドでイチゴちゃんを動かして、敵モンスターを避けながらコインを集めるアクションゲームです。
- **Controls**: ↑/↓/←/→ キーor `PAD 2` で移動、`BTN()`（`B` ボタン）で終了します。
- **Download**: `?"MJ GSP gj_maze"`

<img src="../images/gj_maze.png" alt="GJ 4方向コイン集めアクション" width="135">

```basic
NEW
1 'GJ MAZE
10 ?"GJ MODE 2":?"GJ SKIN 1":?"GJ PAD 2":?"GJ TITLE GJ MAZE"
20 ?"GJ CLS 12":?"GJ BOX 0 0 255 12 11 1":?"GJ BOX 8 16 247 183 9 0"
30 X=120:Y=96:S=0:A=40:B=40:C=200:D=140:U=3:V=2
40 ?"GJ TEXT 8 2 5 SC:";S
50 @LOOP
60 K=INKEY():X=X-(K=28)*6+(K=29)*6:Y=Y-(K=30)*6+(K=31)*6
70 IF K=32 X=X-(K=28)*6+(K=29)*6
80 IF X<12 X=12:ELSE IF X>228 X=228
90 IF Y<20 Y=20:ELSE IF Y>164 Y=164
100 C=C+U:D=D+V:IF C<12||C>228 U=-U
110 IF D<20||D>164 V=-V
120 ?"GJ PSPR 0 ";X;" ";Y;" 0 2"
130 ?"GJ PSPR 1 ";A;" ";B;" 5 2"
140 ?"GJ PSPR 2 ";C;" ";D;" 8 2"
150 IF ABS(X-A)<14&&ABS(Y-B)<14 S=S+10:BEEP 10,3:A=16+RND(208):B=24+RND(136):?"GJ BOX 0 0 96 12 11 1":?"GJ TEXT 8 2 5 SC:";S
160 IF ABS(X-C)<12&&ABS(Y-D)<12 BEEP 40,20:?"GJ TEXT 92 88 2 GAME OVER":WAIT 90:GOTO 20
170 IF BTN() ?"GJ PAD 0":?"GJ SKIN 0":?"GJ TITLE OFF":?"GJ MODE 0":LRUN 0
180 WAIT 2:GOTO 50
```

### 13. GraphicJack (GJ) PADKEY Custom Piano（`gj_pad_piano`）
- **Name**: GraphicJack (GJ) PADKEY Custom Piano（`gj_pad_piano` / Slot 13 推奨）
- **Target Boards**: LCD・タッチ搭載モデル
- **Description**: `GJ PADKEY` を使って `PAD 2` の左右 6 ボタンの表示ラベルと送信キーを `C, D, E, F, G, A` に書き換え、タッチで音階を演奏できるサンプルです。
- **Controls**: 左右の仮想パッド（`C〜A`）またはキーボードの `C〜A` キーで演奏、`ESC` キーで `GJ RESET` して終了します。
- **Download**: `?"MJ GSP gj_pad_piano"`

<img src="../images/gj_pad_piano.png" alt="GJ PADKEY カスタム音階ピアノ" width="135">

```basic
NEW
1 'GJ PAD PIANO
10 ?"GJ MODE 2":?"GJ SKIN 1":?"GJ PAD 2":?"GJ TITLE PAD PIANO"
20 ?"GJ PADKEY 0 67 C":?"GJ PADKEY 1 68 D":?"GJ PADKEY 2 69 E"
30 ?"GJ PADKEY 4 70 F":?"GJ PADKEY 5 71 G":?"GJ PADKEY 3 65 A"
40 ?"GJ CLS 12":?"GJ TEXT 24 40 5 TOUCH SIDE PAD!"
50 ?"GJ TEXT 24 72 1 L: C  D  E"
60 ?"GJ TEXT 24 92 1 R: F  G  A"
70 ?"GJ TEXT 24 140 15 ESC: EXIT"
80 @LOOP
90 K=INKEY()
100 IF K=67 PLAY"O4C8":?"GJ PSPR 0 112 108 11 2"
110 IF K=68 PLAY"O4D8":?"GJ PSPR 0 112 108 11 2"
120 IF K=69 PLAY"O4E8":?"GJ PSPR 0 112 108 11 2"
130 IF K=70 PLAY"O4F8":?"GJ PSPR 0 112 108 11 2"
140 IF K=71 PLAY"O4G8":?"GJ PSPR 0 112 108 11 2"
150 IF K=65 PLAY"O4A8":?"GJ PSPR 0 112 108 11 2"
160 IF K=27 GOTO @EXIT
170 WAIT 1:GOTO @LOOP
180 @EXIT
190 ?"GJ RESET":?"GJ MODE 0":LRUN 0
```

### 14. GraphicJack (GJ) Theme Customizer & Save Tool（`gj_theme`）
- **Name**: GraphicJack (GJ) Theme Customizer & Save Tool（`gj_theme` / Slot 14 推奨）
- **Target Boards**: LCD 搭載モデル（周囲に余白があるモデル）
- **Description**: `TCOL`・`BORDER`・`SKIN`・`PAD`・`VLED` を切り替えてプレビューし、気に入った設定を `GJ SAVE` で本体デフォルトとして保存（`GJ RESET` で初期化）できるツールです。
- **Controls**: ↑/↓（or `PAD 2`）で項目選択、←/→ で値変更、`A` / `S` で `GJ SAVE`、`R` で `GJ RESET`、`ESC` / `BTN()` で終了します。
- **Download**: `?"MJ GSP gj_theme"`

<img src="../images/gj_theme.png" alt="GJ 見た目カスタム＆保存ツール" width="135">

```basic
NEW
1 'GJ THEME
10 T=1:B=0:S=1:P=2:V=1:M=0:GSB 200
20 @LOOP
30 K=INKEY():IF !K WAIT 2:GOTO 30
40 IF K=30 M=(M+4)%5:GSB 200
50 IF K=31 M=(M+1)%5:GSB 200
60 IF K=29 D=1:GSB 300
70 IF K=28 D=-1:GSB 300
80 IF K=32||K=83 ?"GJ SAVE":BEEP 10,4:LC 2,18:?"SAVED!   "
90 IF K=82 ?"GJ RESET":BEEP 30,6:T=1:B=0:S=0:P=0:V=1:GSB 200
100 IF K=27||BTN() END
110 GOTO 30
200 ?"GJ TCOL ";T;" 0":?"GJ BORDER ";B:?"GJ SKIN ";S:?"GJ PAD ";P:?"GJ VLED ";V:?"GJ TITLE GJ THEME"
210 CLS:?"=== GJ THEME TOOL ==="
220 ?CHR$(62*(M=0)+32);" 1.TCOL  : ";T
230 ?CHR$(62*(M=1)+32);" 2.BORDER: ";B
240 ?CHR$(62*(M=2)+32);" 3.SKIN  : ";S
250 ?CHR$(62*(M=3)+32);" 4.PAD   : ";P
260 ?CHR$(62*(M=4)+32);" 5.VLED  : ";V
270 ?:?"A/S:SAVE R:RESET ESC:END":RTN
300 IF M=0 T=(T+16+D)%16
310 IF M=1 B=(B+16+D)%16
320 IF M=2 S=(S+10+D)%10
330 IF M=3 P=(P+9+D)%9
340 IF M=4 V=(V+3+D)%3
350 GSB 200:RTN
```
