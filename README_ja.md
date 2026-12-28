<p align="center">
  <img src="images/doubanjam-icon.png" alt="DoubanJam M5 Icon" width="88" valign="middle" />
  <img src="images/doubanjam-logo.png" alt="DoubanJam M5" height="88" valign="middle" />
</p>

[English](README.md) | [日本語](README_ja.md) | [中文](README_zh.md) | [サンプル](Sample.md) | [Webキーボードガイド](WEBKBD_GUIDE_ja.md) | [Web インストーラー](https://micutil.github.io/DoubanJam-M5/)

**DoubanJam M5（豆瓣酱 M5）** は、`IJM5Stack`（LCD・タッチ・CardKB・MicJack プラットフォーム）をベースに構築された、M5Stack / ESP32 向けの**中国語（簡体字・繁体字 21,336 文字）＆ ピンイン IME 対応** IchigoJam BASIC 互換環境です。

## 主な特徴
- **中国語 16×16 ドットフォント（21,336 文字 `dj_cn_font.h`）**:
  - 簡体字・繁体字（`U+4E00..U+9FFF`）、中国語句読点・全角記号・ASCII を 16×16 ドットで表示できます。
  - デフォルト画面サイズは `20×15`（`320×240 px`）で、M5Stack Core / Core2 / CoreS3 / ILI9341 にネイティブ適合します。768 セルの範囲内で `?"MJ SCREEN <W> <H>"` によるサイズ変更も可能です。
- **内蔵ピンイン IME（`dj_cn_ime.h` + `dj_cn_dict.h`）**:
  - `?"MJ IM0"`（`ASCII`）：通常の英数字 / BASIC コマンド入力モード
  - `?"MJ IM1"`（`PINYIN`）：10,436 語収録のピンイン入力（例：`nihao` + Space → `你好`、`zhongguo` + Space → `中国`、`nv` + Space → `女`）
  - `Tab` / `Ctrl+K`（`0x0B`）：ASCII（`TAB:OFF`）とピンイン（`TAB:拼`）をワンタッチで切り替えます。
- **Web キーボード＆ミラーリング（`MJ SVR`）**:
  - スマホや PC の中国語キーボードからの UTF-8 直接入力、`TAB:OFF` / `TAB:拼` 切替ボタン、Web 画面への中国語リアルタイムミラーリングに対応しています。
- **サンプルプログラム（`samples/`）**:
  - `samples/cn_hello.bas`：中国語表示デモ（`?"MJ GKP 2265"`）
  - `samples/cn_quiz.bas`：中国語 4択クイズ（`?"MJ GKP 2266"`）
  - `samples/cn_phrase.bas`：中国語フレーズ帳＆おみくじ（`运势`）（`?"MJ GKP 2267"`）
  - `samples/cn_memo.bas`：`RUN` 中に `Tab` で中国語/英字を切り替えて入力できるミニメモ帳（`?"MJ GKP 2268"`）
  - <img src="images/doubanjam-samples.png" alt="DoubanJam M5 Sample Screen Preview" width="640" />
- **IchigoJam BASIC + MicJack + CardKB + タッチ UI**:
  - IchigoJam BASIC 互換機能（`PRINT`, `LIST`, `SAVE`/`LOAD`, `OUT`/`IN`/`ANA`/`PWM`/`LED`/`BEEP`/`PLAY`/`I2C`）
  - CardKB (I2C)、Web キーボード（`MJ APC` / `MJ SVR`）、タッチゲームパッド（`GJ PAD`）、外部 SPI LCD（`MJ EXTLCD`）、microSD（`MJ SDLOAD` / `MJ SDSAVE`）、kidspod.club（`MJ GKP` / `MJ PKP`）に対応。

## Web インストーラー
Chrome / Edge の Web Serial を使ってブラウザから直接書き込めます：
- **DoubanJam M5 Web Installer**: https://micutil.github.io/DoubanJam-M5/
  *(GitHub Pages を `Settings > Pages > Deploy from branch: main / docs` で有効化してください)*

## ビルド方法（`arduino-cli`）
`arduino-cli` と `m5stack:esp32` ボードパッケージ、`M5Unified` / `M5GFX` / `NimBLE-Arduino` ライブラリが必要です。

### 1. 単体ボードのビルド（例：M5Stack Core2 4K）
```bash
cd ijm5stack
arduino-cli compile \
  --fqbn m5stack:esp32:core2:PSRAM=disabled,PartitionScheme=huge_app \
  --output-dir build/m5stack_core2_4k \
  --build-property "compiler.c.extra_flags=-DC99 -DIJ_BOARD_CORE2 -DIJ_4K_MODE=1 -I$(pwd)/src -I$(cd ../IchigoJam_BASIC && pwd) -I$(cd ../console/src && pwd)" \
  --build-property "compiler.cpp.extra_flags=-DC99 -DIJ_BOARD_CORE2 -DIJ_4K_MODE=1 -I$(pwd)/src -I$(cd ../IchigoJam_BASIC && pwd) -I$(cd ../console/src && pwd)" \
  .
```

### 2. Web インストーラー用バイナリー＆マニフェストの一括ビルド
```bash
python3 docs/build_firmware.py m5stack_core2_4k m5stack_cores3_4k m5stack_core_4k m5cardputer_4k m5stickc_plus2_4k generic_esp32_4k_ili9341
```

---

## ⚠️ 免責事項（Disclaimer）
本ソフトウェア（ファームウェア・Web インストーラ・ビルド済みバイナリ）、サンプルプログラム、およびドキュメントは **現状のまま（AS-IS）** 提供され、動作の完全性・安全性・特定目的への適合性を保証するものではありません。本プロジェクトを使用したことにより生じた機器の故障・データの消失・通信トラブルその他いかなる損害についても、作者および関係者は一切の責任を負いません。すべて **利用者ご自身の責任** においてご利用ください。（※ESP32 / ESP32-S3 の GPIO は **3.3V 専用・5V 非耐性** です）

- **生成 AI の利用について**：本プロジェクトのソースコード・ドキュメント・画像等の作成には生成 AI を利用しています。内容をご確認のうえ、自己責任でご利用ください。
