# AP06 + AZ01C シリアル Hello World

AP06からAZ01C USB-Cリーフを通して、PCのシリアルモニターに約1秒ごとに `Hello World` を表示するArduinoスケッチです。PlatformIOでは `board = leafony_ap06`、`framework = arduino` を使用します。[スケッチ](./src/main.cpp) · [PlatformIO設定](./platformio.ini)

`Serial.begin(115200)` でSCI9を開き、`Serial.println()` で1行送信します。AP06から見た送信はD1（F20、P109/TXD9）、受信はD0（F18、P110/RXD9）で、通信設定は **115200 bps、8N1** です。

## ビルドと書き込み

このフォルダをPlatformIOプロジェクトとして開きます。ビルドにはPlatformIO、書き込みにはPATHから実行できる `rfp-cli`（Renesas Flash Programmer）が必要です。[Renesas Flash Programmer](https://www.renesas.com/en/software-tool/renesas-flash-programmer-programming-gui)

1. 電源を切った状態でAP06とAZ01Cを重ね、データ通信対応のUSBケーブルでAZ01CをPCに接続します。
2. このフォルダでビルドし、AZ01Cのシリアルポート名を確認します。

   ```sh
   pio run
   pio device list
   ```

3. シリアルモニターを閉じ、AP06のSW1を **PG** 側にして赤色LEDの点灯を確認します。SW2（RST）を押して離し、次のコマンドの `PORT` をAZ01Cのポート名（macOSでは `/dev/cu.usbserial-…` など）に置き換えて書き込みます。

   ```sh
   pio run -t upload --upload-port PORT
   ```

4. 書き込みと照合が完了したらSW1を通常側に戻し、もう一度SW2を押して離します。同じポートでモニターを開くと、次の行が繰り返し表示されます。

   ```sh
   pio device monitor --port PORT
   ```

   ```text
   Hello World
   Hello World
   ```

AP06用の端子定義とArduino公式のRenesasコアを組み合わせ、内蔵HOCOを48 MHzで使用します。書き込みにはRA4M1のROMにあるSCIブートモードを使います。スケッチはコードフラッシュの先頭に配置されるので、Arduinoブートローダーの事前書き込みは不要です。[AP06の端子定義](./variants/AP06/variant.cpp) · [ArduinoCore-renesas](https://github.com/arduino/ArduinoCore-renesas)
