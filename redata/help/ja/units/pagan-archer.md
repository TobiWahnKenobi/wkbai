---
title: 暁の女狩人
order: 10
translation-of: 0b8ae7bd6209
---

# 暁の女狩人

<!-- gen:icon -->
![暁の女狩人](game:interface/icons/characters/pagan_archer.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Pagan Archer
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 食料100、木材50 |
| 食料消費 | 1 |
| 耐久力 | 60 |
| 防御力 | 6（正面3、側面1、背面0） |
| 近接攻撃 | 15、2秒ごと |
| 飛び道具の攻撃 | 20、4秒ごと、射程70m |
| 速度 | 5 |
| 視界 | 14 (70m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

暁の女狩人は、異教の弓兵です。耐久力60、4秒ごとに20の矢を70m先まで放ちます。[戦士の館](../buildings/hall-of-warriors.md)で訓練し、費用は食料100と木材50です。軽歩兵で、防御力はほとんどありません（正面3、側面1、背面なし）。

## 能力 <!-- #abilities -->

- **[矢を射る](../commands/fire-arrow.md)：** 満タンのマナバーで10本。1秒に約1ずつ回復します。目標が直接見えないときは障害物越しに山なりに射ますが、命中率は下がります。
- **[散兵戦](../commands/skirmish-mode.md)：** 敵の重歩兵、重騎兵、戦う攻城獣が約35m以内に来ると、射ながら後退します（隊形を組んでいるときや、すぐ前に自軍の重歩兵がいるときを除く）。[陣地固守（隊形）](../commands/hold-ground.md)でこの動きを止められます。

## 有利な相手 <!-- #strong-against -->

- **軽装の部隊：** [弓兵](archer.md)に1本18、農民に19を与えます。
- **側面や背後から狙った騎兵：** [騎士](knight.md)には側面から15、背後から19（正面からは8）です。
- **槍兵：** [槍兵](spearman.md)の正面に1本12です。

## 不利な相手 <!-- #weak-against -->

- **間合いに入った重騎兵：** 重騎兵にとって、軽歩兵は最良の目標の一つと評価されています。[騎士](knight.md)の一撃は26で、三撃で倒されます。
- **矢に強いユニット：** 攻城兵器、司祭、[大天使](michael.md)、巨人は矢のダメージを4分の1しか受けず、たいていは防御力ですべて防いでしまいます。
- **正面の防御力が高い相手：** [太陽の戦士](pagan-pikeman.md)には1本2、[アンデッド軍団](undead-legion.md)には1です。

## 訓練・建設する場所 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **訓練する建物：** [戦士の館](../buildings/hall-of-warriors.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- 建設：[戦士の館](../buildings/hall-of-warriors.md)
- 異教または中立の陣営のみ。[教会](../buildings/church-stone.md)を建てる（帝国の道）とボタンは消えます。
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- なし。建物、ユニット、研究を解放しません。
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [占領](../commands/capture.md)
- [隊形に加わる](../commands/join-formation.md)
- [停止](../commands/halt.md)
- [射撃中止](../commands/hold-fire.md)
- [自由射撃](../commands/fire-at-will.md)
- [陣地固守（隊形）](../commands/hold-ground.md)
- [散兵戦](../commands/skirmish-mode.md)
- [荷車を引き取る](../commands/take-cart.md)
- [闇の門に入る](../commands/enter-dark-portal.md)
- [尋問](../commands/interrogate.md)
- [矢を射る](../commands/fire-arrow.md)
- [兵士を農民に戻す](../commands/military-unit-convert-to-peasant.md)
- [駐留](../commands/garrison.md)
- [船に乗る](../commands/board-vessel.md)
- [整列](../commands/formation.md)
- [稽古](../commands/train.md)
- [攻城塔から城壁に登る](../commands/scale-siege-tower.md)
- [弾薬を補充](../commands/resupply.md)
- [次に選ぶユニットを護衛](../commands/guard.md)
- [逃走](../commands/run-away.md)
- [移動](../commands/move.md)
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- 暁の女戦士か太陽の戦士の戦列の後ろに置き、散兵戦で後退させましょう。
- 高い場所から射ましょう。目標より1m高いごとに、ダメージが5%増えます。
- [ウィッカーマン](../buildings/wickerman.md)を建てると、暁の女狩人は全員、より強い[太陽の女狩人](pagan-archer-upgrade.md)に変わります。
