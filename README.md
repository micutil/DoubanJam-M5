<p align="center">
  <img src="images/doubanjam-icon.png" alt="DoubanJam M5 Icon" width="88" valign="middle" />
  <img src="images/doubanjam-logo.png" alt="DoubanJam M5" height="88" valign="middle" />
</p>

[English](README.md) | [日本語](README_ja.md) | [中文](README_zh.md) | [Samples](Sample.md) | [Web Keyboard Guide](WEBKBD_GUIDE.md) | [Web Installer](https://micutil.github.io/DoubanJam-M5/)

**DoubanJam M5** (`豆瓣酱 M5`) is a Chinese (Simplified & Traditional, 21,336 glyphs) Pinyin-capable IchigoJam BASIC compatible environment for M5Stack / ESP32 devices, built on the `IJM5Stack` LCD, touch, CardKB, and MicJack platform.

## Key Features
- **21,336 Chinese & CJK Glyphs (16×16 `dj_cn_font.h`)**:
  - Covers Simplified & Traditional Chinese (`U+4E00..U+9FFF`), CJK punctuation, fullwidth symbols, and ASCII on a 16×16 dot grid.
  - Default screen size is `20×15` (`320×240 px`), fitting M5Stack Core / Core2 / CoreS3 / ILI9341 natively, and expandable via `?"MJ SCREEN <W> <H>"` within the 768-cell VRAM.
- **Built-in Pinyin IME (`dj_cn_ime.h` + `dj_cn_dict.h`)**:
  - `?"MJ IM0"` (`ASCII`): Standard English / BASIC command mode
  - `?"MJ IM1"` (`PINYIN`): Chinese Pinyin input with 10,436-entry dictionary (`nihao` → `你好`, `zhongguo` → `中国`, `beijing` → `北京`, `v` for `ü` e.g. `nv` → `女`), Space to convert & cycle candidates, Enter to commit.
  - `Tab` / `Ctrl+K` (`0x0B`): Quick toggle between ASCII (`TAB:OFF`) and Pinyin (`TAB:拼`).
- **Web Keyboard & Live Mirroring (`MJ SVR`)**:
  - Supports direct UTF-8 Chinese input from smartphone/PC Chinese keyboards, `TAB:OFF` / `TAB:拼` toggle button, and live 16×16 Chinese character Web mirroring.
- **Samples (`samples/`)**:
  - `samples/cn_hello.bas`: Chinese display & Pinyin demo (`?"MJ GKP 2265"` on kidspod.club)
  - `samples/cn_quiz.bas`: 4-choice Chinese vocabulary quiz (`?"MJ GKP 2266"` on kidspod.club)
  - `samples/cn_phrase.bas`: Chinese phrasebook & fortune (`运势`) (`?"MJ GKP 2267"` on kidspod.club)
  - `samples/cn_memo.bas`: Mini memo pad with `Tab` CN/EN toggle during `RUN` (`?"MJ GKP 2268"` on kidspod.club)
  - <img src="images/doubanjam-samples.png" alt="DoubanJam M5 Sample Screen Preview" width="640" />
- **IchigoJam BASIC + MicJack + CardKB + Touch UI**:
  - Full IchigoJam BASIC compatibility (`PRINT`, `LIST`, `SAVE`/`LOAD`, `OUT`/`IN`/`ANA`/`PWM`/`LED`/`BEEP`/`PLAY`/`I2C`)
  - CardKB (I2C), Web Keyboard (`MJ APC` / `MJ SVR`), Touch Pads (`GJ PAD`), External SPI LCD (`MJ EXTLCD`), microSD (`MJ SDLOAD` / `MJ SDSAVE`), kidspod.club (`MJ GKP` / `MJ PKP`).

## Web Installer
You can flash prebuilt binaries directly from Chrome / Edge via Web Serial:
- **DoubanJam M5 Web Installer**: https://micutil.github.io/DoubanJam-M5/
  *(Enable GitHub Pages from `Settings > Pages > Deploy from branch: main / docs`)*

## How to Build (`arduino-cli`)
Requires `arduino-cli` with the `m5stack:esp32` board package and `M5Unified` / `M5GFX` / `NimBLE-Arduino` libraries installed.

### 1. Build a single board (Example: M5Stack Core2 4K)
```bash
cd ijm5stack
arduino-cli compile \
  --fqbn m5stack:esp32:core2:PSRAM=disabled,PartitionScheme=huge_app \
  --output-dir build/m5stack_core2_4k \
  --build-property "compiler.c.extra_flags=-DC99 -DIJ_BOARD_CORE2 -DIJ_4K_MODE=1 -I$(pwd)/src -I$(cd ../IchigoJam_BASIC && pwd) -I$(cd ../console/src && pwd)" \
  --build-property "compiler.cpp.extra_flags=-DC99 -DIJ_BOARD_CORE2 -DIJ_4K_MODE=1 -I$(pwd)/src -I$(cd ../IchigoJam_BASIC && pwd) -I$(cd ../console/src && pwd)" \
  .
```

### 2. Build merged binaries & manifests for Web Installer
```bash
python3 docs/build_firmware.py m5stack_core2_4k m5stack_cores3_4k m5stack_core_4k m5cardputer_4k m5stickc_plus2_4k generic_esp32_4k_ili9341
```

---

## ⚠️ Disclaimer
This software (firmware, Web Installer, prebuilt binaries), sample programs, and documentation are provided **AS-IS** without any warranty of completeness, safety, or fitness for a particular purpose. Use everything at **your own risk**. The author and contributors shall not be held liable for any hardware damage, data loss, communication issues, or any other damages arising from the use of this project. (Note: ESP32 / ESP32-S3 GPIOs are **3.3V only** and NOT 5V-tolerant.)

- **Use of Generative AI**: Generative AI was used in the development and creation of this project's source code, documentation, and assets. Please review and use them at your own discretion.
