<p align="center">
  <img src="images/doubanjam-icon.png" alt="DoubanJam M5 Icon" width="72" valign="middle" />
  <img src="images/doubanjam-logo.png" alt="DoubanJam M5" height="72" valign="middle" />
</p>

# Sample Programs

[English README](README.md) | [日本語 README](README_ja.md) | [中文 README](README_zh.md) | [Web Samples](https://micutil.github.io/DoubanJam-M5/sample.html)

DoubanJam M5 用のサンプルプログラム一覧と、実機へのダウンロード・実行方法です。

<p align="center">
  <img src="images/doubanjam-samples.png" alt="DoubanJam M5 Sample Screen Preview" width="760" />
</p>

---

## 1. サンプル一覧（`samples/`）

| ファイル | 内容 | kidspod.club 番号 | 実行後の操作 |
| :--- | :--- | :---: | :--- |
| [cn_hello.bas](samples/cn_hello.bas) | 中国語（簡体字）表示デモ | `2265` | そのまま実行で文字表示を確認 |
| [cn_quiz.bas](samples/cn_quiz.bas) | 中国語 4択クイズ | `2266` | `1`〜`3` キーで回答 |
| [cn_phrase.bas](samples/cn_phrase.bas) | 中国語フレーズ帳（挨拶・食事・買い物）＆おみくじ（运势） | `2267` | `1`〜`4` キーで選択、`0` で終了 |
| [cn_memo.bas](samples/cn_memo.bas) | `RUN` 中に `Tab` で中国語ピンイン/英字を切り替えて入力できるミニメモ帳 | `2268` | `Tab` で 拼/OFF 切替、`ESC` で終了 |

---

## 2. ダウンロードして実行する方法

### A. `kidspod.club` からダウンロードする（`MJ GKP`）
Wi-Fi 接続後、kidspod.club のプログラム番号を指定して読み込めます。

```basic
?"MJ APC"
```

- **中国語（簡体字）表示デモ**
  ```basic
  ?"MJ GKP 2265"
  RUN
  ```
- **中国語 4択クイズ（Slot 0 に保存して実行）**
  ```basic
  ?"MJ GKP 2266"
  SAVE 0
  RUN
  ```
- **中国語フレーズ帳＆おみくじ（Slot 1 に保存して実行）**
  ```basic
  ?"MJ GKP 2267"
  SAVE 1
  RUN
  ```
- **中国語ピンイン/英字 切り替えメモ**
  ```basic
  ?"MJ GKP 2268"
  RUN
  ```

※ 自分のプログラムを kidspod.club に登録する場合は `?"MJ PKP <番号>"` を使用します。

### B. Web URL（GitHub など）から直接ダウンロードする（`MJ GETS`）
UTF-8 の `.bas` ファイルを置いた公開 URL から直接ダウンロードできます。

```basic
?"MJ APC"
?"MJ GETS https://raw.githubusercontent.com/micutil/DoubanJam-M5/main/samples/cn_phrase.bas"
SAVE 1
RUN
```

### C. microSD カードから読み込む（`MJ SDLOAD`）
PC/Mac で microSD カード（ルートまたは `/files/`）に `.bas` ファイルをコピーし、M5Stack に挿して読み込みます。

```basic
?"MJ SDLOAD cn_phrase.bas"
RUN
```
