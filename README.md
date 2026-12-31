# Leafony AP06 RA4M1

AP06は、Renesas RA4M1を搭載する3.3 VのLeafonyプロセッサリーフです。

| 部品面 | 裏面 |
| :---: | :---: |
| ![AP06の部品面。右下に側面発光LED D1](./output/top.png) | ![AP06の裏面。バス接点とLeafonyロゴ](./output/bottom.png) |

[回路図 PDF](./output/schematic.pdf) · [基板レイアウト PDF](./output/layout.pdf) · [部品表 CSV](./kicad/ap06-ra4m1/panelized/Gerber/leafony-ap06-ra4m1-bom.csv) · [KiCadプロジェクト](./kicad/ap06-ra4m1/ap06-ra4m1.kicad_pro)

## ハードウェア概要

| 項目 | Prototype Aの仕様 |
| --- | --- |
| MCU | Renesas R7FA4M1AB3CNF、40ピンQFN、6 × 6 mm |
| CPU・メモリ | Arm Cortex-M4、コードフラッシュ256 KB、SRAM 32 KB |
| クロック | CPUは内蔵高速発振器（HOCO）48 MHz、サブクロックは外付け水晶振動子（X1）32.768 kHz |
| 電源・基板 | Leafonyバスから3.3 Vを供給。外形23 × 20 mm、4層、板厚0.8 mm |
| バス・デバッグ | CN1に表裏各29接点。SWDIO、SWCLK、RESETをバスに引き出す |

MCUの端子多重化と電気的特性はルネサスの資料を参照してください。[RA4M1データシート](https://www.renesas.com/en/document/dst/ra4m1-group-datasheet) · [RA4M1ハードウェアマニュアル](https://www.renesas.com/en/document/mah/renesas-ra4m1-group-users-manual-hardware)

### PGスイッチとシリアル書き込み

SW1をPG側にするとMD端子がLowになり、赤色LED（D1）が点灯する回路です。LEDはスイッチの位置を示し、RA4M1はリセット解除時に起動モードを読み取ります。

1. 電源を切ってAZ01C USB-Cリーフを重ね、PCにUSBで接続します。
2. SW1をPG側にして、SW2（RST）を押して離します。AP06はSCI9経由のシリアル書き込みモードに入る設計です。
3. PC側の書き込みツールでAZ01Cのシリアルポートを選びます。書き込み後はSW1を通常側に戻し、もう一度SW2を押して離すとプログラムが起動します。

AZ01CはUSB–UART変換を行い、AP06はF18（RXD9）で受信、F20（TXD9）で送信します。上記は回路上の操作手順で、実機での書き込みと消費電力は未検証です。PlatformIOのArduinoサンプルでは、このポートを `Serial` として使用します。[Hello Worldと書き込み手順](./platformio/hello_world/) · [PG・リセット回路](./kicad/ap06-ra4m1/reset_prog.kicad_sch) · [AZ01Cの仕様](https://docs.leafony.com/leaf/others/az01c/)

### バスの通信端子

| MCU機能 | CN1表面の接点（MCUから見た信号） |
| --- | --- |
| SCI0 / IIC1 | F8（TXD0 / SDA1）、F10（RXD0 / SCL1） |
| SCI2 | F11（TXD2）、F13（RXD2） |
| SCI9 | F18（RXD9）、F20（TXD9） |
| IIC0 | F23（SDA0）、F25（SCL0） |
| SCI1 簡易SPI | F17（MOSI）、F19（MISO）、F21（SCK）、F15（GPIOによるCS） |
| USB FS | F7（D−）、F15（D+）。F15はSPIのCS用にR4（10 kΩ）で3.3 Vにプルアップ。専用VBUS検出はF23のSDA0と共用 |
| CAN0 | F20（TX）、受信端子の候補はF18またはF11 |

同じ接点に割り当てられた機能はファームウェアで切り替えます。F3/B3（VBUS）とF4/B4（AREF）は表裏を導通させ、MCUには接続していません。CAN0の標準搭載は未決です。外付けトランシーバと外部主クロックの構成を検討する際には、主水晶とF17/F19の簡易SPIが端子を共用する点に注意してください。[Leafonyバス回路図](./kicad/ap06-ra4m1/leafony_bus.kicad_sch)

## ライセンス

このリポジトリの設計データ（回路図・レイアウト・製造用データ・3Dモデル・`output/` の出力ファイル）は [CC BY 4.0](LICENSE) で公開しています。`lib/` 内の第三者由来のシンボル・フットプリント・3Dモデルは、それぞれに同梱されたライセンスに従います。

「Leafony」の名称とロゴは商標であり、このライセンスの対象外です。[Leafonyのライセンス・商標表記](https://docs.leafony.com/license/)
