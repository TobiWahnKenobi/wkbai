---
title: wkbaiについて
order: 950
translation-of: ae0a4af35fb5
---

# wkbaiについて <!-- #about-wkbai -->

wkbaiは、リアルタイムストラテジーゲーム*Warrior Kings: Battles*（2003年）のための新しいエンジンです。オリジナル版の仕組みを調べ、AIの助けを借りて作られた、独立したファンプロジェクトです。

## 非公式のプロジェクトです <!-- #not-affiliated -->

wkbaiは、Black Cactus Gamesをはじめ、*Warrior Kings*と*Warrior Kings: Battles*の開発元、発売元、権利者とは一切関係がなく、承認も受けていません。wkbre2やその作者AdrienTDとも関係ありません。*Warrior Kings*は権利者の商標です。

wkbaiには、ゲームのプログラムコード、マップ、モデル、テクスチャ、音、テキストは一切含まれていません。自分の*Warrior Kings: Battles*が必要で、wkbaiはそれを読み込みます（[wkbaiのインストール](install.md)）。このヘルプの画像は、お使いのコンピューターで自分のゲームから撮影されるもので、配布物には含まれません。

## ライセンス <!-- #the-licence -->

wkbaiは、**GNU General Public Licenseバージョン3**（GPL-3）に基づくフリーソフトウェアです。全文は、`wkbai.exe`と同じ場所にあるファイル`LICENSE`にあります。要点は次のとおりです。

- どんな目的にも使え、誰にでもコピーを渡せます。
- 改変できます。改変版を人に渡すときは、同じライセンスのもとで、ソースコードを添えなければなりません。
- wkbaiは無保証です。

## ソースコード <!-- #the-source-code -->

`wkbai.exe`と同じ場所にあるファイル`SOURCE.txt`に、お使いのwkbaiのもとになったソースコードの正確なバージョンと、それを無料で入手できる場所が書かれています。

wkbaiは、*Warrior Kings*と*Warrior Kings: Battles*のためにAdrienTDが作ったオープンソースのエンジン、**wkbre2**を改変したものです。wkbre2もGPL-3です。wkbre2の功績は、すべてAdrienTDと協力者のものです。

## ほかの人の成果 <!-- #other-peoples-work -->

wkbaiは、ほかのフリーソフトウェアも使って作られています。それぞれに独自のライセンスがあり、すべてGPL-3と両立します。`THIRD-PARTY-NOTICES.md`にはバージョンとともに一覧があり、`licenses`フォルダーにはライセンスの全文があります。主なものは次のとおりです。

| コンポーネント | wkbaiでの役割 | ライセンス |
|---|---|---|
| Diligent Engine | Direct3D 12とVulkanでゲームを描画 | Apache-2.0 |
| SDL | ウィンドウ、キーボード、マウス | Zlib |
| OpenAL Soft | 3Dサウンド | LGPL-2.0以降 |
| mpg123 | 音楽の再生 | LGPL-2.1 |
| Lua | メニューと画面表示のスクリプト、Lua AI | MIT |
| Dear ImGui | メニューとウィンドウの図形や文字、開発者用ツールの描画 | MIT |
| AMD FidelityFX | FSRのアップスケーリングとアンチエイリアス | MIT |
| AMD FSR APIヘッダー | wkbaiのFSR 4プラグインとAMDのファイルをつなぐ | MIT |
| ENet | ネットワークプレイ | MIT |
| MD4C、lunasvg | このヘルプのページと図 | MIT |

LGPLの二つのライブラリは別々のDLLファイルなので、同じバージョンの別のビルドに置き換えられます。

**wkbaiに含まれないもの：** 自分で追加できる、AMDの署名付きFSR 4ファイルです（[AMD FSR 4](options/graphics/anti-aliasing.md#amd-fsr-4)）。それを使うwkbaiのプラグインは、MITライセンスのwkbai独自のコードです。オンラインの試合のために動かせるNakamaゲームサーバーは、Heroic Labsによる別のプログラムで、Apache-2.0ライセンスです（[Nakamaサーバーを立てる](multiplayer/nakama-server.md)）。

## クレジット <!-- #credits -->

メインメニューの[クレジット](ui/frontend/credits.md)画面には、*Warrior Kings: Battles*を作った人たち、続いてwkbaiを作った人たちが表示されます。
