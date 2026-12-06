# ichigojam-m5stack サンプルプログラム集

`ichigojam-m5stack` でそのまま動かせる IchigoJam BASIC 1.4 のサンプル集です。  
全機種で動く基本サンプルから、各機種の特徴（3ボタン・`M5.DISP 2`・5×5 LED マトリックス・スピーカー）を活かしたゲーム、内蔵 MicJack（Wi-Fi / BLE）連携サンプルまでまとめています。

### 🌐 サンプルプログラムの簡単ダウンロード（`MJ GSP`）

Wi-Fi 接続済みの状態でダイレクトコマンド **`?"MJ GSP <名前>"`** を実行すると、GitHub から対応するサンプルプログラムを直接ダウンロードして読み込みます（読み込み後は **`RUN`** で実行できます）。

```basic
?"MJ GSP"          ' ダウンロードできるサンプル一覧を表示
?"MJ GSP lchika"   ' 例: lchika を読み込む
RUN                ' 実行する
```

---

## 1. 全機種共通で使えるサンプル

### 1-1. ボタンで L チカ（動作確認用）
- **名称**: ボタンで L チカ（動作確認用）
- **説明**: 本体ボタンを押している間、LED が点灯し、離すと消灯する最もシンプルな動作確認プログラムです。
- **操作方法**: RUN で実行し、本体のメインボタン（BtnA）を押したり離したりして LED の点灯を確認します。ESC キーで終了します。
- **ダウンロード**: `?"MJ GSP lchika"`

```basic
10 LED BTN()
20 WAIT 1
30 GOTO 10
```

### 1-2. LED タイミングルーレット
- **名称**: LED タイミングルーレット
- **説明**: LED が順番に色を変えながら点滅し、緑（LED 2）になった瞬間にボタンを押してスコアを競うゲームです。
- **操作方法**: RUN で開始します。LED が緑（LED 2）に光った瞬間に本体ボタン（BtnA）を押すと成功しスピードが上がります。
- **ダウンロード**: `?"MJ GSP roulette"`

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

### 1-3. 1ボタン・ジャンプロード
- **名称**: 1ボタン・ジャンプロード
- **説明**: 右から迫ってくる障害物（*）をジャンプで飛び越える横スクロールアクションゲームです。
- **操作方法**: RUN で開始します。本体ボタン（BtnA）またはスペースキーでジャンプします。ゲームオーバー時はボタンか任意のキーでリトライします。
- **ダウンロード**: `?"MJ GSP jumproad"`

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
- **名称**: 数当てハイ＆ロー（LED ヒント付き）
- **説明**: 1〜99 の秘密の数字を推理して当てるゲームです。小さすぎると赤 LED、大きすぎると青 LED、正解すると緑 LED が光ります。
- **操作方法**: RUN で開始し、キーボードから 1〜99 の数値を入力して Enter を押します。終了後は 1 + Enter でリトライできます。
- **ダウンロード**: `?"MJ GSP highlow"`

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

### 2-1. M5Stack Core 川下りゲーム
- **名称**: M5Stack Core 川下りゲーム
- **説明**: M5Stack Core / Core2 / CoreS3 の 3 ボタンと 32×24 画面表示を活かした定番の川下りゲームです。
- **操作方法**: RUN 実行後、中央ボタン（BtnB）でスタート／ポーズ／リトライします。左ボタン（BtnA）または ← キーで左移動、右ボタン（BtnC）または → キーで右移動します。
- **ダウンロード**: `?"MJ GSP kawakudari"`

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

### 2-2. タイピング早打ちゲーム（Kidspod 2249）
- **名称**: タイピング早打ちゲーム（Kidspod 2249）
- **説明**: 画面に表示されるアルファベットを制限時間内に素早くタイプする早打ちゲームです（30×16 画面向け）。
- **操作方法**: RUN で起動後、任意のキーを押すとスタートします。表示された文字（A〜Z）をキーボードで入力してください。タイムアップ後はスペースキーでリトライします。
- **ダウンロード**: `?"MJ GSP typing"`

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

### 2-3. 落下文字タイピング防衛（Kidspod 2250）
- **名称**: 落下文字タイピング防衛（Kidspod 2250）
- **説明**: 上から落ちてくるアルファベットが地面（===）に到達する前にタイプして迎撃する防衛タイピングゲームです。
- **操作方法**: RUN で起動後、スペースキーでスタートします。落ちてくる文字をキーボードで入力して消してください。ライフが 0 になるとゲームオーバーです。
- **ダウンロード**: `?"MJ GSP droptyping"`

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

### 2-4. 暗算スピードチャレンジ（Kidspod 2251）
- **名称**: 暗算スピードチャレンジ（Kidspod 2251）
- **説明**: 1桁の足し算（答え 0〜9）が次々と出題される、スピード暗算ゲームです。
- **操作方法**: RUN で起動後、任意のキーでスタートします。表示された計算問題の答え（0〜9 の数字キー）を素早く押してください。タイムアップ後はスペースキーでリトライします。
- **ダウンロード**: `?"MJ GSP math"`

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

### 2-5. M5Atom Matrix フルカラーランナー
- **名称**: M5Atom Matrix フルカラーランナー
- **説明**: M5Atom Matrix の 5×5 フルカラー LED を順番に点灯させて走らせるプログラムです。
- **操作方法**: RUN で実行します。前面ボタン（BtnA）を押すたびに LED の色が緑→赤→青と切り替わります。
- **ダウンロード**: `?"MJ GSP matrix_run"`

```basic
10 FOR I=0 TO 74:[I]=0:NEXT:P=0:C=0
20 @LOOP
30 FOR I=0 TO 74:[I]=0:NEXT
40 IF BTN() C=(C+1)%3:WAIT 15
50 [P*3+C]=25:WS.LED 25
60 P=(P+1)%25:WAIT 4:GOTO @LOOP
```

### 2-6. 1ボタン反射神経テスト
- **名称**: 1ボタン反射神経テスト
- **説明**: ランダムな待ち時間のあと LED が緑（LED 2）に光った瞬間にボタンを押し、反応速度（1/60秒単位）を計測します。
- **操作方法**: RUN で実行し、緑色に光るまで待ちます。緑になったらすぐ本体ボタン（BtnA）を押してください（フライングすると赤点灯します）。
- **ダウンロード**: `?"MJ GSP reflex"`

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

### 2-7-1. MML演奏：かえるのうた
- **名称**: MML演奏：かえるのうた
- **説明**: 内蔵スピーカーまたは外付けサウンダで「かえるのうた」を MML 演奏します。
- **操作方法**: RUN で演奏が始まります。音量を変えたい場合は事前に ?"MJ VOL 50" などで設定してください。
- **ダウンロード**: `?"MJ GSP kaeru"`

```basic
10 TEMPO 120
20 PLAY "CDEFEDCR EFGAGFER CRCRCRCR CCDDEEDD CR"
```

### 2-7-2. MML演奏：きらきら星
- **名称**: MML演奏：きらきら星
- **説明**: 内蔵スピーカーまたは外付けサウンダで「きらきら星」を MML 演奏します。
- **操作方法**: RUN で演奏が始まります。
- **ダウンロード**: `?"MJ GSP kirakira"`

```basic
10 TEMPO 120
20 PLAY "CCGGAAG2FFEEDDC2GGFFEED2GGFFEED2CCGGAAG2FFEEDDC2"
```

### 2-7-3. MML演奏：メリーさんのひつじ
- **名称**: MML演奏：メリーさんのひつじ
- **説明**: 内蔵スピーカーまたは外付けサウンダで「メリーさんのひつじ」を MML 演奏します。
- **操作方法**: RUN で演奏が始まります。
- **ダウンロード**: `?"MJ GSP merry"`

```basic
10 TEMPO 130
20 PLAY "EDCDEEE2DDD2EGG2EDCDEEEEDDEDC2"
```

### 2-7-4. MML演奏：よろこびのうた
- **名称**: MML演奏：よろこびのうた
- **説明**: ベートーヴェン交響曲第9番「よろこびのうた」を MML 演奏します。
- **操作方法**: RUN で演奏が始まります。
- **ダウンロード**: `?"MJ GSP joy"`

```basic
10 TEMPO 120
20 PLAY "EEFGGFEDCCDEED4.E8E2EEFGGFEDCCDED4.C8C2"
```

### 2-7-5. MML演奏：ちょうちょ
- **名称**: MML演奏：ちょうちょ
- **説明**: 童謡「ちょうちょ」を MML 演奏します。
- **操作方法**: RUN で演奏が始まります。
- **ダウンロード**: `?"MJ GSP chocho"`

```basic
10 TEMPO 120
20 PLAY "GEE2FDD2CDEFGGG2GEE2FDD2CEGGC2"
```

### 2-7-6. MML演奏：トルコ行進曲
- **名称**: MML演奏：トルコ行進曲
- **説明**: モーツァルト「トルコ行進曲」の冒頭フレーズを MML 演奏します。
- **操作方法**: RUN で演奏が始まります。
- **ダウンロード**: `?"MJ GSP turkish"`

```basic
10 TEMPO 140
20 PLAY "O4L16BAG+A<C8R8DC>B<CE8R8FED+EBAG+ABAG+A<C8>A8"
```

### 2-7-7. MML演奏：エリーゼのために
- **名称**: MML演奏：エリーゼのために
- **説明**: ベートーヴェン「エリーゼのために」の冒頭フレーズを MML 演奏します。
- **操作方法**: RUN で演奏が始まります。
- **ダウンロード**: `?"MJ GSP elise"`

```basic
10 TEMPO 120
20 PLAY "O5L16ED+ED+E>B<DC>A8R8CEAB8R8EG+B<C8"
```

### 2-7-8. MML演奏：聖者の行進
- **名称**: MML演奏：聖者の行進
- **説明**: スタンダード曲「聖者の行進」を MML 演奏します。
- **操作方法**: RUN で演奏が始まります。
- **ダウンロード**: `?"MJ GSP saints"`

```basic
10 TEMPO 160
20 PLAY "O4L4CEFG2R4CEFG2R4CEFG2E2C2E2D2."
```

### 2-7-9. MML演奏：メヌエット ト長調（ロング版）
- **名称**: MML演奏：メヌエット ト長調（ロング版）
- **説明**: バッハ「メヌエット ト長調」を連続 PLAY 待機サブルーチン付きでロング演奏します。
- **操作方法**: RUN で演奏が始まります。ESC キーで途中停止できます。
- **ダウンロード**: `?"MJ GSP minuet"`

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

### 2-7-10. MML演奏：きらきら星＆よろこびのうたメドレー
- **名称**: MML演奏：きらきら星＆よろこびのうたメドレー
- **説明**: 「きらきら星」と「よろこびのうた」を連続演奏するロングメドレーです。
- **操作方法**: RUN で演奏が始まります。ESC キーで途中停止できます。
- **ダウンロード**: `?"MJ GSP medley"`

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

### 2-8. M5AtomS3 ジャンプ避けゲーム（16×16）
- **名称**: M5AtomS3 ジャンプ避けゲーム（16×16）
- **説明**: M5AtomS3 の 128×128 画面（M5.DISP 2 = 16×16 文字）と正面ボタンに合わせた 1 ボタン障害物避けゲームです。
- **操作方法**: RUN で開始します。正面ボタン（BtnA）を押して障害物 # をジャンプで飛び越えてください。ゲームオーバー時はボタンを押すとリトライします。
- **ダウンロード**: `?"MJ GSP atoms3_jump"`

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

### 2-9. M5AtomS3 10秒ジャスト止めゲーム（8×8 大文字）
- **名称**: M5AtomS3 10秒ジャスト止めゲーム（8×8 大文字）
- **説明**: M5.DISP 3（2倍拡大）の大きな文字で見やすく表示する 10.0 秒ぴったり止めチャレンジです。
- **操作方法**: RUN 実行後、正面ボタン（BtnA）を押して計測スタートし、10.0 秒だと思ったタイミングで再度ボタンを押してストップします。
- **ダウンロード**: `?"MJ GSP atoms3_10sec"`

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

## 3. 内蔵 MicJack（Wi-Fi / HTTP / HTTPS / UDP / NTP / BLE）を使ったサンプル

### 3-1. ボタンで NTP 現在時刻を取得
- **名称**: ボタンで NTP 現在時刻を取得
- **説明**: Wi-Fi 接続中にボタンを押すと、内蔵 MicJack の MJ NTP コマンドを実行して現在時刻を取得・表示します。
- **操作方法**: 事前に Wi-Fi 接続（MJ APL / MJ APC）を済ませてから RUN し、本体ボタン（BtnA）を押します。
- **ダウンロード**: `?"MJ GSP ntp"`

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

### 3-2. HTTPS GET 通信テスト
- **名称**: HTTPS GET 通信テスト
- **説明**: mj.micutil.com/index.txt へ HTTPS GET を行い、受信したテキストを INKEY() で読み取って画面に表示します。
- **操作方法**: Wi-Fi 接続済みの状態で RUN を実行すると、通信結果が画面に表示されます。
- **ダウンロード**: `?"MJ GSP https"`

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

### 3-3. Kidspod; からサンプルをダウンロードして遊ぶ
- **名称**: Kidspod; ダウンロード（ダイレクトコマンド）
- **説明**: `kidspod.club` に公開されているプログラムを ID 指定でダウンロードします。
- **操作方法**: Wi-Fi 接続後に下記コマンドを入力し、読み込み完了後に `RUN` を実行します（`2249`: タイピング、`2250`: 落下タイピング、`2251`: 暗算）。
- **ダウンロード**: `?"MJ GKP 2249"` または `?"MJ GSP typing"`

```basic
?"MJ GKP 2249"
```

### 3-4. UDP パケット送信テスト
- **名称**: UDP パケット送信テスト
- **説明**: 同一 Wi-Fi ネットワーク内の別端末（IP 192.168.1.100 ポート 20001）へ UDP メッセージを送信する最小例です。
- **操作方法**: 必要に応じてプログラム内の送信先 IP アドレス・ポート番号を書き換えてから RUN を実行してください。
- **ダウンロード**: `?"MJ GSP udp"`

```basic
10 ?"MJ UDP 192.168.1.100 20001 HELLO FROM M5"
```

### 3-5. 周辺 BLE デバイススキャン
- **名称**: 周辺 BLE デバイススキャン
- **説明**: 内蔵の BJ SCAN コマンドを実行して周囲の BLE キーボードやビーコンを探索し、結果を画面に出力します。
- **操作方法**: RUN を実行すると約 4 秒間周囲の BLE デバイスをスキャンし、検出された一覧を表示します。
- **ダウンロード**: `?"MJ GSP blescan"`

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

## 4. 機種ごとのハードウェア活用サンプル

### 4-1. M5Atom Matrix 5×5 レインボーカラー
- **名称**: M5Atom Matrix 5×5 レインボーカラー
- **説明**: M5Atom Matrix の前面 25 個のフルカラー LED をレインボー風にローテーション点灯させるデモです。
- **操作方法**: RUN でアニメーションが開始します。前面ボタン（BtnA）を押すと全消灯して停止します。
- **ダウンロード**: `?"MJ GSP matrix_rain"`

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

### 4-2. M5Stack Core / Core2 / CoreS3 ハードデモ
- **名称**: M5Stack Core / Core2 / CoreS3 ハードデモ
- **説明**: 320×240 液晶表示（M5.DISP 2）と本体ボタン、仮想 LED、スピーカーを組み合わせた基本動作確認デモです。
- **操作方法**: RUN で実行し、左ボタン（BtnA）を押している間ビープ音が鳴り、仮想 LED（赤）が点灯します。ESC キーで終了します。
- **ダウンロード**: `?"MJ GSP core_demo"`

```basic
10 'Core/Core2/CoreS3 Demo
20 M5.DISP 2:CLS:?"M5STACK CORE DEMO"
30 ?"PRESS BTNA TO BEEP & LED"
40 @LOOP
50 IF BTN() LED 1:BEEP 10,5 ELSE LED 0
60 LOCATE 0,5:?"TICK:";TICK();"  "
70 WAIT 5:GOTO @LOOP
```

### 4-3. M5StickC / Plus / StickS3 ミニモニター
- **名称**: M5StickC / Plus / StickS3 ミニモニター
- **説明**: 小型液晶（135×240）で見やすい M5.DISP 2 表示を使い、ボタン状態とアナログ入力値（ANA(0)）をリアルタイム表示します。
- **操作方法**: RUN でモニター表示を開始します。本体正面の「M5」ボタン（BtnA）を押すと数値変化と LED 点灯が確認できます。
- **ダウンロード**: `?"MJ GSP stick_mon"`

```basic
10 'StickC / StickS3 Mini Monitor
20 M5.DISP 2
30 @LOOP
40 CLS:?"STICK MONITOR"
50 ?"BTN:";BTN();" ANA:";ANA(0)
60 LED BTN()
70 WAIT 10:GOTO @LOOP
```

### 4-4. M5AtomS3 / AtomS3R ビッグカウンター
- **名称**: M5AtomS3 / AtomS3R ビッグカウンター
- **説明**: 0.85 インチ超小型液晶でもくっきり読める 2 倍拡大表示（M5.DISP 3）のデジタルカウンターです。
- **操作方法**: RUN で起動し、液晶表面のボタン（BtnA）を押すたびにカウントが +1 されます。
- **ダウンロード**: `?"MJ GSP atoms3_cnt"`

```basic
10 'AtomS3 Big Counter
20 M5.DISP 3:N=0
30 @LOOP
40 CLS:?"CNT:";N
50 IF BTN() N=N+1:WAIT 15
60 WAIT 3:GOTO @LOOP
```

### 4-5. M5Cardputer / Adv ミニピアノ
- **名称**: M5Cardputer / Adv ミニピアノ
- **説明**: 本体キーボードの数字キー 1〜8 でドレミファソラシドを演奏できるミニ電子ピアノです。
- **操作方法**: RUN で起動後、キーボードの 1〜8 キーを押すと音階が鳴ります。ESC キーで終了します。
- **ダウンロード**: `?"MJ GSP piano"`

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

### 4-6. M5StickC 系＋JoyC 視覚モニター
- **名称**: M5StickC 系＋JoyC 視覚モニター
- **説明**: M5StickC / Plus / Plus2 に JoyC HAT を装着した状態で、左右アナログスティックの動き（3×3 マップ＆0〜200 換算値＆方向テキスト）と押し込みボタン・M5 ボタンの状態をリアルタイム表示します。縦向き（9文字幅）でも画面ズレせずに表示できます。
- **操作方法**: RUN で自動縦向き（MJ ROT 0）に切り替わって開始します。JoyC の左右スティックを倒す／押し込む、または M5 ボタンを押して各値の反応を確認できます。ESC キーで終了します。
- **ダウンロード**: `?"MJ GSP joyc_mon"`

```basic
10 'JoyC Visual Monitor
20 ?"MJ ROT 0":M5.DISP 2:WAIT 10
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

### 4-7. M5StickC 系＋JoyC スペースシューター (JOYC SHOT)
- **名称**: M5StickC 系＋JoyC スペースシューター (JOYC SHOT)
- **説明**: JoyC の左右スティックとボタンを使って遊ぶ、M5StickC 縦画面（1K モード完全対応）向けの本格シューティングゲームです。隕石 # を撃ち落とすと +2 点（かわすと +1 点）、ボーナス星 $ を取ると +5 点になります。
- **操作方法**: RUN で自動縦向き（MJ ROT 0）で起動し、スティック押し込みまたは M5 ボタンでスタートします。左スティックで自機 A を移動し、右スティックを倒すかボタンを押してレーザー | を発射します（10 @ARUN にして SAVE 0 すると電源オン自動起動で遊べます）。
- **ダウンロード**: `?"MJ GSP joyc_shot"`

```basic
10 'JoyC Shot
15 ?"MJ ROT 0":M5.DISP 2:WAIT 10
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

### 4-8. 外付け SPI 液晶 3 種切り替え（`ILI9341` / `ST7796` / `ILI9488`）
- **名称**: 外付け SPI 液晶ドライバ切り替え（ダイレクトコマンド）
- **説明**: 外付け液晶対応版（`*_ili9341` 系ファームウェア）において、接続した外部 SPI 液晶モジュールに合わせてドライバ（解像度・色形式）を切り替えます。
- **操作方法**: 使用する液晶に合わせて下記いずれかのコマンドを実行します。設定は NVS に保存され、自動で再起動して画面が表示されます（設定後は `M5.DISP 2` で全画面表示できます）。
- **ダウンロード**: ダイレクトコマンドのためダウンロード不要

```basic
?"MJ EXTLCD 0   ' ILI9341 (320x240)
?"MJ EXTLCD 1   ' ST7796  (480x320)
?"MJ EXTLCD 2   ' ILI9488 (480x320, 18bit)
```
