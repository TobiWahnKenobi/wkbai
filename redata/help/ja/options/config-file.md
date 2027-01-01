---
title: メニューにない設定
order: 90
translation-of: 479fcce2e1a5
---

# メニューにない設定 <!-- #settings-without-a-menu -->

すべての設定は、[wkbaiのフォルダー](../files.md#wkbais-folder)にある1つのファイル、`wkconfig.json`に保存されます。wkbaiは起動時にこれを読み込み、オプションでOKを押すと書き込みます。書き込みは「すべて」か「まったくなし」かのどちらかなので、途中でクラッシュや停電が起きても、設定は元のまま残ります。いくつかの設定はメニューにありません。特殊な環境のためのものか、メニューが自分で管理しているものです。wkbaiを閉じている間に、テキストエディターでファイルを書き換えれば変更できます。ファイルに書かれていない設定は、初期設定の値になります。

ファイルの形式はJSONです。引用符で囲んだ名前、コロン、値の順に書き、コンマで区切ります。たとえば`"introVideo": false,`のように書きます。

## gamePath <!-- #gamepath -->

wkbaiがゲームのファイルを読み込む、*Warrior Kings: Battles*のインストール先フォルダーです。初期設定は`"."`、つまりwkbaiを実行しているフォルダーです。そこに`data.bcp`がなければ、wkbaiはSteam版のゲームを探し、見つけたフォルダーを`gamePath`に設定します（[wkbaiのインストール](../install.md#the-first-start)）。バックスラッシュは2つ重ねて書きます：`"D:\\Games\\Warrior Kings Battles"`。

## gameVersion <!-- #gameversion -->

どのゲームのファイルかを示します。`2`は*Warrior Kings: Battles*、`0`は最初の*Warrior Kings*です。wkbaiが最初の起動時に設定します。*Battles*のプログラムか`WKB_Plus.bcp`があるゲームフォルダーなら*Battles*です。地面のテクスチャが黒い、または間違っているときは、`2`になっているか確かめてください。

## userPath <!-- #userpath -->

セーブ、リプレイ、キャンペーン、クラッシュレポートを保存する自分用のフォルダーです。書かれていなければ（初期設定）、`%APPDATA%\wkbai`です。[ファイルとフォルダー](../files.md#your-own-folder)を参照。

## enhancedGraphics <!-- #enhancedgraphics -->

`true`（初期設定）：wkbaiの拡張レンダラーを使います。オリジナル版にないグラフィック設定は、どれもこれが必要です。`false`：オリジナル版と同じ描き方をします。再起動後に有効になります。

## adapterIndex <!-- #adapterindex -->

コンピューターにグラフィックボードが複数あるとき、どれを使うかを番号（0、1……）で指定します。初期設定は`-1`で、システムに任せます。

## windowWidthとwindowHeight <!-- #windowwidth-and-windowheight -->

[表示モード](system.md#display-mode)が「ウィンドウ」のときのウィンドウの大きさ（ピクセル）です。初期設定は1280 x 720です。

## ssaoRadius <!-- #ssaoradius -->

[アンビエントオクルージョン](graphics/shadows-light.md#ambient-occlusion)が届く距離（単位）で、初期設定は2.5です。強さはオプションの「[アンビエントオクルージョンの強さ](graphics/shadows-light.md#ambient-occlusion-strength)」で変えます。

## fogOfWarBrightness <!-- #fogofwarbrightness -->

探索済みで、今は自軍の誰にも見えていない土地を、[戦場の霧](help:mechanic/fog-of-war)の下でどれだけ明るく描くかを決めます。0（黒）～1（見えている土地と同じ明るさ）で、初期設定は0.55です。

## stainedGlass <!-- #stainedglass -->

`true`（初期設定）：左下のパネルのステンドグラスを、光を曲げる本物のガラスのように描きます。`false`：オリジナル版と同じ平らな絵です。

## skyLight <!-- #skylight -->

`true`（初期設定）：「[モデルのつや](graphics/models.md#model-highlights)」がオンのとき、モデルの周りの光と映り込みが空の色を帯びます。

## skyMultiScatterFix <!-- #skymultiscatterfix -->

`true`（初期設定）：[物理ベースの空のモデル](graphics/sky-weather.md#sky-model)で、正午の空は明るい青になり、夜明けと夕暮れの空は青みが増します。`false`：以前のバージョンと同じ、正午に濃紺になる空です。かすみ、映り込み、空からの光は、どちらでも変わりません。

## modelSpecular <!-- #modelspecular -->

「モデルのつや」がオンのときの、モデルのハイライトの強さです。初期設定は1です。

## terrainOriginalLight <!-- #terrainoriginallight -->

`true`（初期設定）：オリジナル版と同じく、太陽に背を向けた斜面にも、少なくともわずかな光が当たります。「[空からの光](graphics/shadows-light.md#light-from-the-sky)」を使わないときに働きます。

## chimneySmoke <!-- #chimneysmoke -->

`true`（初期設定）：煙突のあるHDモデルの煙突から煙が上がります。

## drips <!-- #drips -->

`true`（初期設定）：しずくが設定されたHDモデルから、しずくが落ちます。

## forest <!-- #forest -->

`true`（初期設定）：動かない木をグラフィックボードが保持して描きます。大きな森のあるマップで、ずっと速くなります（[風に揺れる木](graphics/terrain-grass.md#trees-in-the-wind)）。`false`：以前の方法で、木を1本ずつ描きます。

## introVideo <!-- #introvideo -->

`true`（初期設定）：ゲームフォルダーにあれば、メインメニューの前にオリジナル版のオープニング映像を再生します。`false`：すぐにメニューを表示します。

## playerName <!-- #playername -->

マルチプレイでの自分の名前です。[マルチプレイ画面](../ui/frontend/multiplayer/index.md#name)で設定します。

## joinAddress <!-- #joinaddress -->

最後に参加したアドレスです。マルチプレイ画面の「[ホストのアドレス](../ui/frontend/multiplayer/index.md#host-address)」で設定します。初期設定は`localhost`です。

## hostPort <!-- #hostport -->

ホストする試合が使うネットワークポートで、ローカルの試合一覧もこのポートに問い合わせます。初期設定は1234です。参加者は`address:port`の形で参加します。

## hostBind <!-- #hostbind -->

ホストするときの設定です。コンピューターにネットワークアドレスが複数あるとき、どれで参加者を受け付けるかを指定します。初期設定：すべて。

## modsPath <!-- #modspath -->

[MODマネージャー](../ui/frontend/mods.md)がMODのフォルダーを探す場所です。初期設定は`mods`です。

## modAllowList <!-- #modallowlist -->

**MOD：ホストと同じもののみ**を選んだホスト向けの設定です。ホストのMODのほかに参加者が使ってよいMODを、フォルダー名かIDの一覧で書きます。例：`["BetterTrees", "hd-music"]`。

## gfxValidation <!-- #gfxvalidation -->

`true`：グラフィックスAPIがすべての呼び出しを調べ、誤りを報告します。ずっと遅くなります。グラフィックの不具合を探すときだけ使います。初期設定は`false`です。

## madeSwimAnimations <!-- #madeswimanimations -->

`true`（初期設定）：泳ぐアニメーションのないユニットに、wkbaiが歩きのアニメーションから作ったものを使い、泳いでいる間は水面に描きます（[泳ぎ](../mechanics/water-and-currents.md#swimming)）。`false`：何も作りません。泳ぐユニットは、歩きのアニメーションをゆっくり再生します。

## editorSaveFormat <!-- #editorsaveformat -->

[マップエディター](../ui/editor/saving.md#save-map)が保存する形式です。書かれていなければ（初期設定）、wkbai独自のマップフォルダー`saved\Maps\<name>.wkbai`になります。`"original"`：以前のバージョンのwkbaiと同じく、オリジナル版のファイル、つまり`.lvl`のレベルと`.bcm`のマップを保存します（[オリジナル版の形式](../ui/editor/saving.md#saving-in-the-original-format)）。

## hiddenWindow <!-- #hiddenwindow -->

`true`：ウィンドウを隠したままゲームを開きます。描画は続き、ベンチマーク中のスクリーンショットも撮影されますが、画面には何も表示されません。マップの画像を作るツールのための設定です。初期設定は`false`です。

## windowTitle <!-- #windowtitle -->

ウィンドウのタイトルに加える名前で、`wkbai - <name>`と表示されます。同時に動かしている複数のゲームを見分けるのに使います。書かれていなければ、環境変数`WKBAI_TITLE`の名前を使い、それもなければタイトルは`wkbai`だけになります。

## メニューが管理する設定 <!-- #kept-by-the-menus -->

次の設定もファイルにありますが、書き込むのはそれぞれのメニューです。`graphicsPreset`と`graphicsPresetVersion`（設定を保存したときの[グラフィック品質](graphics/quality.md)。今後の更新のためのもので、ここで変えても今は何も起きません）、`graphicsPresetNote`（更新で「ウルトラ」の内容が変わったあと、「品質」ページに一度だけ表示するお知らせ）、`keyBindings`（「[キーボード](controls/keyboard.md)」ページ）、`matchmaking`（「[オンライン](online.md)」ページ。サーバーそのものについては[Nakamaサーバーを立てる](../multiplayer/nakama-server.md)）、`disabledMods`と`modLoadOrder`（[MOD画面](../ui/frontend/mods.md)）、`agentControl`（「[エージェント操作](agent-control.md)」ページ）です。オプションのほかの項目は、それぞれ固有の名前で保存されます。ヘルプのID（`option/<name>`）には、その名前が入っています。
