<p align="center">
  <img src="images/doubanjam-icon.png" alt="DoubanJam M5 Icon" width="88" valign="middle" />
  <img src="images/doubanjam-logo.png" alt="DoubanJam M5" height="88" valign="middle" />
</p>

[English](README.md) | [日本語](README_ja.md) | [中文](README_zh.md) | [示例程序](Sample.md) | [Web 键盘指南](WEBKBD_GUIDE.md) | [Web 安装器](https://micutil.github.io/DoubanJam-M5/)

**DoubanJam M5（豆瓣酱 M5）** 是基于 `IJM5Stack`（LCD、触控、CardKB、MicJack 平台）构建的、面向 M5Stack / ESP32 设备的**支持中文（简体与繁体共 21,336 字）及拼音输入法**的 IchigoJam BASIC 兼容环境。

## 主要特性
- **21,336 个中文及 CJK 16×16 点阵字库（`dj_cn_font.h`）**:
  - 支持简体中文与繁体中文（`U+4E00..U+9FFF`）、中文标点符号、全角符号及 ASCII 字符。
  - 默认屏幕分辨率为 `20×15`（`320×240 px`），原生适配 M5Stack Core / Core2 / CoreS3 / ILI9341，亦可通过 `?"MJ SCREEN <W> <H>"` 在 768 格 VRAM 内调整大小。
- **内置拼音输入法（`dj_cn_ime.h` + `dj_cn_dict.h`）**:
  - `?"MJ IM0"`（`ASCII`）：标准英文 / BASIC 命令输入模式
  - `?"MJ IM1"`（`PINYIN`）：内置 10,436 词条拼音词库（例如：`nihao` + 空格 → `你好`、`zhongguo` + 空格 → `中国`、`nv` + 空格 → `女`），按空格选词与翻页，回车确认。
  - `Tab` / `Ctrl+K`（`0x0B`）：一键在英文（`TAB:OFF`）与拼音（`TAB:拼`）之间切换。
- **Web 键盘与实时屏幕镜像（`MJ SVR`）**:
  - 支持通过手机或电脑的中文输入法直接发送 UTF-8 中文，网页端提供 `TAB:OFF` / `TAB:拼` 切换按钮及 16×16 中文实时镜像显示。
- **示例程序（`samples/`）**:
  - `samples/cn_hello.bas`：中文显示演示（`?"MJ GKP 2265"`）
  - `samples/cn_quiz.bas`：中文四选一问答测验（`?"MJ GKP 2266"`）
  - `samples/cn_phrase.bas`：常用中文短语手册与今日运势抽签（`?"MJ GKP 2267"`）
  - `samples/cn_memo.bas`：在 `RUN` 运行中按 `Tab` 切换中英文输入的迷你备忘录（`?"MJ GKP 2268"`）
  - <img src="images/doubanjam-samples.png" alt="DoubanJam M5 Sample Screen Preview" width="640" />
- **IchigoJam BASIC + MicJack + CardKB + 触控手柄**:
  - 完整兼容 IchigoJam BASIC（`PRINT`, `LIST`, `SAVE`/`LOAD`, `OUT`/`IN`/`ANA`/`PWM`/`LED`/`BEEP`/`PLAY`/`I2C`）
  - 支持 CardKB (I2C)、Web 键盘（`MJ APC` / `MJ SVR`）、虚拟触控手柄（`GJ PAD`）、外接 SPI LCD（`MJ EXTLCD`）、microSD（`MJ SDLOAD` / `MJ SDSAVE`）、kidspod.club（`MJ GKP` / `MJ PKP`）。

## Web 安装器
通过 Chrome / Edge 浏览器的 Web Serial 功能即可直接在线刷写固件：
- **DoubanJam M5 Web Installer**: https://micutil.github.io/DoubanJam-M5/
  *(请在仓库 `Settings > Pages > Deploy from branch: main / docs` 中启用 GitHub Pages)*

## 编译方法（`arduino-cli`）
需要安装 `arduino-cli`、`m5stack:esp32` 开发板包以及 `M5Unified` / `M5GFX` / `NimBLE-Arduino` 库。

### 1. 编译单个开发板（示例：M5Stack Core2 4K）
```bash
cd ijm5stack
arduino-cli compile \
  --fqbn m5stack:esp32:core2:PSRAM=disabled,PartitionScheme=huge_app \
  --output-dir build/m5stack_core2_4k \
  --build-property "compiler.c.extra_flags=-DC99 -DIJ_BOARD_CORE2 -DIJ_4K_MODE=1 -I$(pwd)/src -I$(cd ../IchigoJam_BASIC && pwd) -I$(cd ../console/src && pwd)" \
  --build-property "compiler.cpp.extra_flags=-DC99 -DIJ_BOARD_CORE2 -DIJ_4K_MODE=1 -I$(pwd)/src -I$(cd ../IchigoJam_BASIC && pwd) -I$(cd ../console/src && pwd)" \
  .
```

### 2. 为 Web 安装器批量生成合并固件与清单
```bash
python3 docs/build_firmware.py m5stack_core2_4k m5stack_cores3_4k m5stack_core_4k m5cardputer_4k m5stickc_plus2_4k generic_esp32_4k_ili9341
```

---

## ⚠️ 免责声明 (Disclaimer)
本软件（固件、Web 安装器、预编译二进制文件）、示例程序及文档均按**“现状”（AS-IS）**提供，不对其完整性、安全性或特定用途适用性作任何保证。因使用本项目而产生的任何设备损坏、数据丢失、通信故障或其他任何损害，作者及相关人员均不承担任何责任。请在**自行承担风险**的前提下使用。（※ESP32 / ESP32-S3 的 GPIO 仅支持 **3.3V**，不耐受 5V 输入）

- **关于生成式 AI 的使用**：本项目的源代码、文档及图像等在开发和制作过程中使用了生成式 AI。请自行确认内容并自负风险使用。
