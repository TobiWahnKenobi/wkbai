---
title: 困ったときは
order: 910
translation-of: 1d550d0ce6fb
---

# 困ったときは <!-- #troubleshooting -->

wkbaiが起動しない、表示がおかしい、動作が遅い、クラッシュする、といったときの対処法です。

## wkbaiが起動しない <!-- #wkbai-doesnt-start -->

- **「data.bcp」が見つかりません：** wkbaiにゲームの場所がわかっていません。`wkconfig.json`で`gamePath`を設定してください（[wkbaiのインストール](install.md#when-wkbai-cant-find-the-game)）。
- **設定ファイルwkconfig.jsonを読み取れません：** 設定ファイルに間違いがあります。編集した後に、コンマ、引用符、波かっこが抜けていることがよくあります。間違いの場所はメッセージに示されます。直すか、`wkconfig.json`を削除してください。削除すると、wkbaiは初期設定で起動し、新しいファイルを作ります。設定とキーは失われ、wkbaiはゲームをもう一度探します。
- **メッセージもなくすぐに終了する：** テキストのウィンドウの[ログ](#the-log)を見て、上と同じように`wkconfig.json`に間違いがないか確かめてください。
- **別のグラフィックボードで起動する、** または[レンダラー](options/system.md#renderer)を変えてから起動しない：`wkconfig.json`を開き、`"diligentBackend": "d3d12"`（または`"vulkan"`）でレンダラーを、`adapterIndex`でグラフィックボードを指定してください（[メニューにない設定](options/config-file.md#adapterindex)）。

## 表示の問題 <!-- #graphics-problems -->

- **GPUの停止：** グラフィックボードが停止し（ドライバーのリセットまたはハングアップ）、描画を続けられなくなりました。wkbaiはクラッシュせずに、その旨を表示して終了します。ログには、Windowsが示した理由が残ります。繰り返し起こるときは、グラフィックの設定を下げるか、グラフィックドライバーを更新してください。（Direct3D 12の場合。）
- **片方のレンダラーだけで問題が起こる**（黒い部分、ちらつき、マップを読み込むとクラッシュするなど）：[オプション > システム](options/system.md#renderer)でDirect3D 12とVulkanを切り替え、再起動してください。グラフィックドライバーも更新してください。
- **地面のテクスチャが黒い、または間違っている：** ゲームが最初の*Warrior Kings*と判定されている可能性があります。`wkconfig.json`で`"gameVersion": 2`と設定してください（[gameVersion](options/config-file.md#gameversion)）。
- **高解像度の画面でぼやける：** [ディスプレイの最大解像度（高DPI）](options/system.md#full-display-resolution-high-dpi)をオンにしてください。画面表示が小さくなりすぎたら、[画面表示の大きさ](options/system.md#interface-size)で調整します。
- **画面が横にずれて裂けて見える：** [垂直同期](options/system.md#v-sync)をオンにしてください。
- **オリジナル版と見た目が違う：** [enhancedGraphics](options/config-file.md#enhancedgraphics)を`false`にすると、wkbaiの効果を使わず、オリジナル版と同じように描画します。

## 動作が遅い <!-- #the-game-runs-slowly -->

- [FPSを表示](options/system.md#show-fps)をオンにすると、フレームレートを確認できます。
- 負荷の高いグラフィックの設定から下げてください。[遅いコンピューターの場合](options/graphics/index.md#on-a-slower-computer)に、順番に並んでいます。画質の低下が最も少なく、効果が最も大きいのは[アップスケーリング](options/graphics/anti-aliasing.md#upscaling-amd-fsr)です。
- **最初の起動と最初のマップの読み込みが遅い：** グラフィックボードに合わせて、シェーダーを一度だけ準備するためです。ドライバーやwkbaiを更新した後にも、もう一度準備します。水の設定がウルトラのときは、数分かかることがあります。次からはずっと速くなります。
- **マップの読み込みが長い：** [マップを拡張](options/graphics/terrain-grass.md#extend-map)は、マップの端の外の土地を作ります。ウルトラでは最大で約12秒かかります。[遠景をディスクに保存](options/graphics/terrain-grass.md#keep-the-far-land-on-disk)をオンにすると、同じマップを次に読み込むときに速くなります。
- **ゲームの進行そのものが遅い**（ユニットの動きが遅い、速度の行に、選んだ速度より低い値が出る）：コンピューターの計算が追いついていません。八人の試合でもめったに起こりません。AI将軍を減らすと改善します。

## wkbaiがクラッシュしたとき <!-- #when-wkbai-crashes -->

wkbaiはクラッシュレポートを保存し、その場所を表示します。自分専用のフォルダーの`crashes`フォルダー（`%APPDATA%\wkbai\crashes`）にある、`crash-<date>-<time>.dmp`というファイルです（[ファイルとフォルダー](files.md#your-own-folder)）。

クラッシュを報告するには：

1. 何をしていたかを書き留めます。マップ、画面、最後の命令などです。
2. `.dmp`ファイルと[ログ](#the-log)を添付します。
3. wkbaiのプロジェクトに送ります。送り先は、`wkbai.exe`と同じ場所にある`SOURCE.txt`に書かれています。

レポートに入っているのは、クラッシュした瞬間のプログラムの状態です。プログラマーがデバッガーで調べるためのもので、ゲームのファイルは含まれません。

## ログ <!-- #the-log -->

wkbaiと一緒に開くテキストのウィンドウには、ログが表示されます。読み込んでいるもの、使っているゲームのフォルダーとMOD、マッチメイキングのメッセージ、エラーなどです。このウィンドウを閉じると、wkbaiも終了します。

ログ全体をファイルに残すには、wkbaiのフォルダーでコマンドプロンプトから起動します。

```
wkbai.exe > wkbai-log.txt
```

ログはウィンドウの代わりに`wkbai-log.txt`に書き込まれ、クラッシュする直前まで残ります。

## そのほかの問題 <!-- #other-problems -->

- **MODが問題を起こす：** [MOD画面](ui/frontend/mods.md)でオフにするか、**元の順序**に戻してください。
- **キーが思いどおりに働かない：** キーボードのページの[すべて初期設定に戻す](options/controls/keyboard.md#reset-all-to-defaults)を使ってください。
- **キャンペーンの場面中にクリックもカメラの移動もできない：** レベルが、場面の間だけ操作をロックしています（[操作がロックされるとき](ui/hud/index.md#when-the-interface-is-locked)）。ウィンドウのボタンを押すと、操作できるようになります。その間も、Escでメニューを開けます。
- **ほかの人が自分の試合に参加できない：** ホストした試合は、ネットワークのポート1234（UDP）を使います（[hostPort](options/config-file.md#hostport)）。ファイアウォールでwkbaiを許可してください。マッチメイキングサービスを使わずにインターネットで遊ぶ場合は、このポートが自分のコンピューターに届く必要があり、ルーターでのポート転送が必要になることがあります。[マルチプレイ](ui/frontend/multiplayer/index.md)と[オンライン](options/online.md)のオプションを参照してください。
- **参加者がロビーから落ちる：** ホストには、接続が切れたことしかわかりません。理由は、参加者のコンピューターの[ログ](#the-log)の、`Lobby: left it:`で始まる行に残ります（「戻る」ボタンを押した、ホストのマップをダウンロードしなかった、参加を断られた）。
- **ヘルプに画像ではなく枠が表示される：** お使いのコンピューターで、画像がまだ撮影されていません（[ヘルプの使い方](using-help.md#the-help-window)）。
