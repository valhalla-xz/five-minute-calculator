# 五分電卓

入力のたびに謎の演出が出る、Windows向けの電卓です。`=` または `Enter` を押すと、5秒ごとに切り替わる60種類の演出を経て、5分後に計算結果が出ます。

## 使い方

[Releases](../../releases/latest) から `FiveMinuteCalc.exe` をダウンロードして実行します。Windows x64 用です。

- マウスでもキーボードでも入力できます。掛け算は `*`、割り算は `/` です。
- 四則演算、小数、括弧に対応しています。
- `Backspace` で1文字削除し、`Esc` または `C / 中止` で入力のクリアや演出の中止ができます。

## ソースからビルド

Visual Studioの「C++によるデスクトップ開発」をインストールし、`x64 Native Tools Command Prompt for VS` でリポジトリのフォルダを開いて実行します。

```bat
cl /nologo /std:c++17 /O2 /W4 /WX /EHsc /utf-8 /MT /Fe:FiveMinuteCalc.exe calc.cpp /link /SUBSYSTEM:WINDOWS user32.lib gdi32.lib comctl32.lib
```
