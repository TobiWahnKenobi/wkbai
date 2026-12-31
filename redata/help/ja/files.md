---
title: ファイルとフォルダー
order: 3
translation-of: 436a4a06c693
---

# ファイルとフォルダー <!-- #files-and-folders -->

wkbaiは三つのフォルダーを使います。ゲームのフォルダーから読み込み、設定は自分のプログラムと同じ場所に置き、そのほかはすべてプレイヤー専用のフォルダーに書き込みます。

## ゲームのフォルダー <!-- #the-games-folder -->

`data.bcp`がある、自分の*Warrior Kings: Battles*のフォルダーです。wkbaiはここから読み込むだけで、書き込みは一切しません。設定の名前は`gamePath`です（[wkbaiのインストール](install.md#when-wkbai-cant-find-the-game)）。

`data.bcp`と同じ場所にあるアーカイブ（`.bcp`）と、ゲームの`data`フォルダーは、オリジナル版と同じようにMODとして読み込まれます（[MOD画面](ui/frontend/mods.md)）。ゲームの`saved`フォルダーにあるセーブデータもロードできます。

## wkbaiのフォルダー <!-- #wkbais-folder -->

wkbaiをインストールしたフォルダーです。通常は`%LOCALAPPDATA%\Programs\wkbai`、またはzipを展開したフォルダーです（正確には、wkbaiを起動したフォルダー）。

- **`wkconfig.json`：** キーを含む、すべての設定です（[メニューにない設定](options/config-file.md)）。
- **`mods`：** MODのフォルダーが入ります。それぞれに`mod.json`があります。`modsPath`の設定で、別のフォルダーも指定できます。
- **`redata`：** wkbaiのメニュー、画面表示のスクリプト、Lua AI、このヘルプです。アップデートで置き換えられるので、変更しないでください。

## 自分専用のフォルダー <!-- #your-own-folder -->

`%APPDATA%\wkbai`です。Windowsのエクスプローラーのアドレスバーに入力すると開きます。wkbaiが書き込むものは、すべてここに入ります。

| フォルダーまたはファイル | 内容 |
|---|---|
| `saved\Save_Games` | セーブデータ（[名前を付けてセーブ](ui/frontend/save.md)） |
| `saved\Recordings` | 試合の記録。試合ごとに一つのフォルダー（[セーブとリプレイ](mechanics/saves-and-replays.md)） |
| `saved\Campaigns` | 進めているキャンペーン（[キャンペーン](ui/frontend/campaign.md)）と、専用のフォルダーに入れた自作のキャンペーン（`saved\Campaigns\<id>\campaign.json`、[キャンペーンとミッションの作成](mechanics/campaigns-and-missions.md)） |
| `saved\Armies` | 保存したヴァルハラモードの軍（[軍勢の編成](ui/frontend/skirmish/army.md)） |
| `saved\Warrior Kings Game Set\AI Generals` | 自作のAI将軍（[AI将軍エディター](ui/frontend/general-editor.md)） |
| `saved\Unlocked Levels.txt` | キャンペーンで解放したレベル |
| `saved`、そのほかのフォルダー | マップエディターで作ったマップと、ゲームのファイルを置き換えるファイル（下記） |
| `crashes` | クラッシュレポート（[困ったときは](troubleshooting.md#when-wkbai-crashes)） |
| `shadercache` | グラフィックボード用に準備したシェーダー。削除しても問題なく、wkbaiが作り直す |
| `farlandcache` | マップの端の外の土地をディスクに保存したもの（[マップを拡張](options/graphics/terrain-grass.md#keep-the-far-land-on-disk)）。削除しても問題ない |
| `mapcache` | マップごとに一度だけ計算して保存した水、海岸、浸水する土地。次からマップが速く読み込まれる。最大512MBで、90日間遊んでいないマップの分は消える。削除しても問題なく、wkbaiが作り直す（`wkconfig.json`の`"mapDataCache": false`でオフ） |
| `help\shots` | このヘルプの画像（撮影した後） |
| `HostMods` | マルチプレイのホストから、その試合のためだけに送られたMOD。試合の後にwkbaiが削除する |
| `chronicles` | Markdownまたはウェブページとして書き出したタイムライン（[書き出し](ui/hud/chronicle.md#export)） |
| `exported` | MOD作りのために書き出したモデル（[MOD](mechanics/mods.md#replacing-models-and-textures)） |
| `plugins` | 自分で追加した、マッチメイキングやアップスケーラーのプラグイン（[FSR 4](options/graphics/anti-aliasing.md#amd-fsr-4)用のAMDのファイルは、ここではなくwkbaiのフォルダーの`plugins\fsr4`に入れる） |
| `agent` | [エージェント操作](options/agent-control.md)でプレイするプログラムが撮った画像 |
| `matchmaking.json` | オンラインのマッチメイキングで使う、このコンピューターのID |

**`saved`の中のファイルは、同じパスにあるゲームのファイルの代わりになります。** ただし、ゲームにもMODにもそのファイルがない場合です。MODもこの仕組みを使います。

**別の場所に置くには：** `wkconfig.json`の`userPath`で、自分専用のフォルダーを移せます。例：`"userPath": "D:\\wkbai-files",`。wkbaiはそのフォルダーを使い、`%APPDATA%\wkbai`は見なくなります。

**wkbre2からの移行：** wkbaiは、以前はwkbre2という名前でした。最初の起動のとき、古い`%APPDATA%\wkbre2`フォルダーがあれば、`%APPDATA%\wkbai`にコピーします。古いフォルダーはそのまま残ります。

## バックアップ <!-- #backing-up -->

大切なデータを守るには、自分専用のフォルダーの`saved`フォルダーと、wkbaiのフォルダーの`wkconfig.json`をコピーします。ほかのバックアップは必要ありません。残りのフォルダーは自動で作り直されます。
