---
title: 蛮族
order: 10
translation-of: d6aa7f6fe2d8
---

# 蛮族

<!-- gen:icon -->
![蛮族](game:interface/icons/characters/unaligned_barbarian.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Barbarian
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 食料50 |
| 食料消費 | 1 |
| 耐久力 | 50 |
| 防御力 | 6（正面5、側面2、背面0） |
| 近接攻撃 | 27、1.5秒ごと |
| 速度 | 5 |
| 視界 | 6 (30m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

蛮族は[交易所](../buildings/trading-post.md)で雇う安い略奪兵です。食料50で、1.5秒ごとに27の一撃を与えますが、耐久力は50、防御力は正面5、背面0しかありません。[メイポール](../buildings/maypole.md)が必要で、帝国の建物があると雇えず、隊形も組めません。蛮族を有効にしていると、マップ上の蛮族の小屋から敵の蛮族が出てくることもあります。

## 訓練・建設する場所 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **訓練する建物：** [交易所](../buildings/trading-post.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- 建設：[メイポール](../buildings/maypole.md)
- 異教または中立の陣営のみ。[教会](../buildings/church-stone.md)を建てる（帝国の道）とボタンは消えます。
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- なし。建物、ユニット、研究を解放しません。
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [占領](../commands/capture.md)
- [停止](../commands/halt.md)
- [荷車を引き取る](../commands/take-cart.md)
- [闇の門に入る](../commands/enter-dark-portal.md)
- [尋問](../commands/interrogate.md)
- [放火](../commands/arson.md)
- [攻撃](../commands/attack.md)
- [駐留](../commands/garrison.md)
- [船に乗る](../commands/board-vessel.md)
- [稽古](../commands/train.md)
- [弾薬を補充](../commands/resupply.md)
- [攻城塔から城壁に登る](../commands/scale-siege-tower.md)
- [次に選ぶユニットを護衛](../commands/guard.md)
- [逃走](../commands/run-away.md)
- [移動](../commands/move.md)
<!-- /gen:commands -->

## 能力 <!-- #abilities -->

- **[放火](../commands/arson.md)：** 敵の建物のそばに15秒立ち、火をつけます。耐火性は役に立ちません。建物への攻撃命令は自動で放火になります。
- **[荷車を引き取る](../commands/take-cart.md)：** 御者が殺された荷車を自分のものにできます。
- 待機中は[アバドン](abaddon.md)と[ベヒモス](behemoth.md)から逃げ出します。

## 有利な相手 <!-- #strong-against -->

以下のダメージは、1撃または1発ごとの値です。研究、経験、高さ、隊形の補正は含みません。攻撃から、当たった面の防御力を引いた値です（[戦闘](../mechanics/combat.md)を参照）。

- **値段のわりに高いダメージ：** 食料50で1.5秒ごとに27。弓兵には25、騎士の正面には15、背面には26です。
- **攻城兵器と建物：** ゲームの評価では攻城兵器にとても有利で、放火は守りのない町を焼き払います。

## 不利な相手 <!-- #weak-against -->

- **飛び道具：** 矢で10、銃弾で15を受けます。何度か斉射されると、たどり着く前に倒れます。
- **重騎兵と重歩兵：** 騎士の一撃は24で3撃、[重装兵](pikeman.md)は30で2撃あれば蛮族を倒します。
- **軽騎兵：** ゲームの評価では、投槍兵と騎乗の弓兵は蛮族に有利です。

## ヒント <!-- #tips -->

- 数をそろえて素早く、敵の兵器、弓兵の側面、離れた建物を襲いましょう。
- 自軍が敵を引きつけているあいだに、数人で農場や村を焼かせましょう。
- 蛮族が相手なら、近づく途中を射ましょう。鎧はないも同然です。
