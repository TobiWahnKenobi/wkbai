---
title: よくある質問
order: 920
translation-of: aec137de788a
---

# よくある質問 <!-- #questions-and-answers -->

よくある質問に短く答えます。詳しい説明へのリンクも付いています。

## はじめに <!-- #getting-started -->

**オリジナル版は必要ですか？**
はい。wkbaiには*Warrior Kings: Battles*の中身は一切含まれておらず、自分のゲームのファイルを読み込みます（[wkbaiのインストール](install.md)）。

**wkbaiはゲームのフォルダーを変更しますか？**
いいえ。読み込むだけです。セーブデータや設定などは、すべてwkbaiのフォルダーと自分専用のフォルダーに保存されます（[ファイルとフォルダー](files.md)）。

**LinuxやMacで動きますか？**
まだ動きません。今のところ、64ビット版のWindowsだけに対応しています。

**最初の起動に時間がかかるのはなぜですか？**
お使いのグラフィックボードに合わせて、シェーダーを一度だけ準備し、保存するためです。次からはずっと速く起動します（[困ったときは](troubleshooting.md#the-game-runs-slowly)）。

**初期設定に戻すには？**
wkbaiを終了し、wkbaiのフォルダーにある`wkconfig.json`を削除します。キーの設定も失われ、wkbaiはゲームをもう一度探します（[困ったときは](troubleshooting.md#wkbai-doesnt-start)）。

## 遊び方 <!-- #playing -->

**何から始めればよいですか？**
[初めてのスカーミッシュ](getting-started.md)か、[チュートリアル](ui/frontend/tutorial.md)から始めましょう。

**ボタンやユニットのヘルプを見るには？**
カーソルを合わせてF1を押すか、右クリックして「ヘルプ」を選びます（[ヘルプの使い方](using-help.md)）。

**キーは変更できますか？**
はい。すべてのキーを変更でき、一つの操作に二つのキーを割り当てられます（[キーボード](options/controls/keyboard.md)）。

**オリジナル版のセーブデータをロードできますか？**
はい。wkbaiは、オリジナル版の形式でセーブデータを読み書きします（[セーブとリプレイ](mechanics/saves-and-replays.md)）。

**オリジナル版で始めたキャンペーンの続きを遊べますか？**
いいえ。wkbaiはキャンペーンを独自のファイルに保存し、オリジナル版のプロフィールは読み込めません（[キャンペーン](ui/frontend/campaign.md)）。

**夜になるのはなぜですか？ 畑に何もないのはなぜですか？**
ロビーの[「季節と天気」タブ](ui/frontend/skirmish/weather.md)で、昼と夜、または季節をオンにしたからです。最初はどちらもオフです。[昼と夜](mechanics/day-night.md)と[季節と天気](mechanics/seasons-weather.md)を参照してください。

**夕方になると農民が働かなくなるのはなぜですか？**
昼と夜がオンのとき、農民は夜に建物の中で眠り、農場の農民は冬を屋内で過ごすことがあります（[夜と冬の農民](mechanics/peasant-lodging.md)）。

**チートはありますか？**
オリジナル版の、チャットに入力するコードはありません。スカーミッシュで[チートモード](ui/frontend/skirmish/weather.md#cheat-mode)をオンにすると、[開発者用ツールとチートツール](controls/developer-tools.md)が使えます。マルチプレイでは使えません。

**ゲームを速くしたり遅くしたりできますか？**
はい。テンキーの+と−を押すたびに、速度が二倍または半分になります（[上部バー](ui/hud/top-bar.md)）。

**試合をもう一度見られますか？**
開始前にロビーの設定で「試合を記録」をオンにし、終わってから「ゲームをロード > リプレイ」を開きます（[セーブとリプレイ](mechanics/saves-and-replays.md#recordings)）。

## 対戦相手とマルチプレイ <!-- #opponents-and-multiplayer -->

**AI将軍がおとなしすぎる、または強すぎます。何を変えればよいですか？**
ロビーで、ランク、攻撃的なAI、内閣AI、Lua AIを選べます（[AIの対戦相手](mechanics/ai-opponents.md)）。

**オリジナル版を使っている人と対戦できますか？**
いいえ。wkbaiのネットワークプレイは独自のものです。オリジナル版のオンラインサービスGameSpyは終了しました（[マルチプレイ](mechanics/multiplayer.md)）。

**インターネットで遊ぶには？**
試合をホストして友達に自分のアドレスを教えるか、マッチメイキングサーバーを使います（[マルチプレイ](ui/frontend/multiplayer/index.md)、[オンラインのオプション](options/online.md)、[Nakamaサーバーを立てる](multiplayer/nakama-server.md)）。

## MODと見た目 <!-- #mods-and-the-look -->

**WKB PlusのようなMODは使えますか？**
はい。オリジナル版と同じように読み込まれます。MOD画面では、オンとオフの切り替えと順序の変更ができます（[MOD](ui/frontend/mods.md)）。

**オリジナル版と同じ見た目にできますか？**
はい。`wkconfig.json`で`enhancedGraphics`を`false`にするか（[メニューにない設定](options/config-file.md#enhancedgraphics)）、グラフィックのオプションを「オリジナル」にします（[グラフィック](options/graphics/index.md)）。

**コンピューターの動作が遅いです。何を下げればよいですか？**
[遅いコンピューターの場合](options/graphics/index.md#on-a-slower-computer)に、効果の大きい順に設定が並んでいます。

## 問題が起きたとき <!-- #problems -->

**wkbaiがクラッシュしました。どうすればよいですか？**
クラッシュレポートが保存され、その場所が表示されています。[wkbaiがクラッシュしたとき](troubleshooting.md#when-wkbai-crashes)を参照してください。

**wkbaiはゲームの開発元が作ったものですか？**
いいえ。独立したファンプロジェクトで、Black Cactus Gamesや*Warrior Kings*の権利者とは関係ありません（[wkbaiについて](about.md)）。
