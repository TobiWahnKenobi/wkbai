---
title: wkbaiとオリジナル版
order: 5
translation-of: bca05b8546e3
---

# wkbaiとオリジナル版 <!-- #wkbai-and-the-original-game -->

wkbaiは、*Warrior Kings: Battles*を新しいエンジンで動かします。マップ、ユニット、建物、ルールなど、ゲームそのものは自分のゲームから読み込まれます。このページでは、変わらない点、wkbaiが加えたもの、まだ違う点をまとめます。各項目から詳しいページに移れます。各ページでは、wkbai独自の部分に「wkbai」の注記があります。

## 変わらない点 <!-- #what-stays-the-same -->

- **ルール：** wkbaiは、ゲームのスクリプト（ゲームセット）をそのまま動かします。費用、耐久力、ダメージ、研究、属性、AI将軍のキングメーカーのスクリプト、勝利条件などです。いくつかの修正は、ゲームセットとは別のパッチになっています（[MOD](mechanics/mods.md#what-a-mod-can-change)）。
- **ゲームモード：** 標準モードとヴァルハラモードのスカーミッシュ、王の駒、キングメーカーの[キャンペーン](mechanics/campaign.md)、[チュートリアル](ui/frontend/tutorial.md)、マルチプレイ。
- **画面：** オリジナル版の配置、メニュー、ボタン、カーソル、ウィンドウ（[試合中の画面](ui/hud/index.md)）。
- **オリジナル版のキー**が初期設定です（[キー](controls/keys.md)）。
- **セーブデータ**はオリジナル版の形式で保存され、オリジナル版のセーブデータもロードできます（[セーブとリプレイ](mechanics/saves-and-replays.md)）。
- WKB Plusのような、オリジナル版用の**MOD**は、オリジナル版と同じように読み込まれます（[MOD画面](ui/frontend/mods.md)）。
- **wkbaiの追加機能をオフにすると、** オリジナル版と同じような試合になります（季節なし、昼と夜なし、グラフィックはオリジナル版の設定）。

## wkbaiが加えたもの <!-- #what-wkbai-adds -->

**グラフィック**

- Direct3D 12またはVulkan、自由なウィンドウサイズ、高解像度の画面（[システム](options/system.md)）。
- マップ全体を見渡せる視界、マップの端の外に広がる土地、新しい水、流れる川と滝、wkbai独自のマップでマス目の対角線をまっすぐ横切る崖（[対角線を横切る崖](ui/editor/map-format.md#cliffs-across-the-diagonal)）、雲、草、影、火と空の光、レイトレーシング、アンチエイリアス、アップスケーリング（[グラフィック](options/graphics/index.md)）。

**世界**

- [昼と夜](mechanics/day-night.md)、[季節と天気](mechanics/seasons-weather.md)：雪、雨、洪水、凍る川、稲妻、野火。夜は眠り、冬は屋内で過ごす農民（[夜と冬の農民](mechanics/peasant-lodging.md)）。燃える建物の火を消す雨。好みに応じて、[谷、海岸、丘の頂だけにかかる霧](mechanics/seasons-weather.md#the-kinds-of-fog)。ユニットを押し流し、泳がせる[川の流れ](mechanics/water-and-currents.md)。いずれも、ロビーでオンにするまではオフです。季節を使うと、緯度と土地に応じた[気候](mechanics/climate.md)がマップごとに決まります。海洋性から亜寒帯まで、砂漠、モンスーン、毎年氾濫する川のオアシスなどがあります。
- 雲、雨、煙、波、木、草を動かす[風](ui/frontend/skirmish/wind.md)。海の波を高くし、野火をあおり、ユニットの体を冷やし、船を速くも遅くもします。最初はオンで、ロビーのタブでオフにできます。
- 外海の[潮の満ち引き](mechanics/tides.md)：干潮に現れる干潟、潮に取り残されるユニット、座礁する船。最初はオンで、同じタブにあります。
- 戦場の霧の中の木は、最後に見たときの姿で残ります（[戦場の霧](mechanics/fog-of-war.md#trees)）。

**遊びやすさ**

- すべてのキーを変更でき、一つの操作に二つのキーを割り当てられます（[キーボード](options/controls/keyboard.md)）。
- より大規模な試合：プレイヤーごとに10,000人まで（[人口上限](ui/frontend/skirmish/settings.md#population-limit)）。経路の探索が速いので、八人の試合でも滑らかです。
- 自由なゲーム速度：キーを押すたびに半分または二倍になります（[上部バー](ui/hud/top-bar.md)）。
- [ユニットの経歴と英雄](mechanics/unit-history.md)、[統計とタイムライン](ui/hud/chronicle.md)、建物の耐久力バー、英雄の名前の表示。
- 試合全体の[記録とリプレイ](ui/hud/replay-controls.md)。進行バーには戦いの印が付きます。

**対戦相手**

- AI将軍の新しい選択肢：攻撃的なAI、内閣AI、Lua AI（[AIの対戦相手](mechanics/ai-opponents.md)）。
- [エージェント操作](options/agent-control.md)：コンピューター上のプログラムが代わりにプレイできます。そのことは全員に表示されます。

**メニューとツール**

- 順序を自分で決められる[MOD画面](ui/frontend/mods.md)、[マップエディター](ui/frontend/map-editor.md)、[AI将軍エディター](ui/frontend/general-editor.md)、そしてこのヘルプ。
- [独自のマップ形式](ui/editor/map-format.md)：マップ作者の手作業の編集が残るマップフォルダーで、湖の数や川の速さに制限がありません。オリジナル版のマップの取り込み、マップに置けるものの一覧、マップの説明のためのツールと、マップを設計するAIアシスタント用のサーバーもあります。
- [さらに多くのオプション](options/index.md)。
- 独自のネットワークプレイによるマルチプレイ。ローカルの試合一覧、パスワード、観戦、試合への途中参加、抜けたプレイヤーのAIによる引き継ぎがあります（[マルチプレイ](mechanics/multiplayer.md)）。

## まだオリジナル版と違う点 <!-- #not-yet-as-in-the-original -->

wkbaiは今も開発中です。このバージョンでは次の点が違います。

- **オンラインプレイ：** オリジナル版のGameSpyのサービスは終了しました。wkbaiのネットワークプレイは独自のもので、オリジナル版とは対戦できません（[マルチプレイ](mechanics/multiplayer.md)）。
- **チートコード：** オリジナル版の、チャットに入力するチートコードはありません。代わりに、スカーミッシュのロビーにチートモードがあります（[チートモード](ui/frontend/skirmish/weather.md#cheat-mode)）。
- **キャンペーン**はwkbai独自のファイルに保存されます。オリジナル版のキャンペーンのプロフィールはロードできません（[キャンペーン](ui/frontend/campaign.md)）。
- **移動：** 陸上ユニットはすべて、同じ陸地の決まりに従います（[移動と地形](mechanics/movement.md)）。
- **声：** ユニットを選択しても、返事の声は出ません（[選択](controls/selection.md)）。
- **変装：** 変装したユニットのツールチップに、本当の正体が表示されます（[変装と密偵](mechanics/disguises-and-spies.md)）。
- **セーブデータ：** 進行中のAIの計画は、ロード後に最初からやり直しになります（[セーブとリプレイ](mechanics/saves-and-replays.md#not-kept-by-a-save)）。
- **ロビーの初期設定：** 「戦場の霧なし」は最初はオフです（[設定タブ](ui/frontend/skirmish/settings.md)）。
