---
title: デスワーム
order: 10
translation-of: 5f4770f7e4b0
---

# デスワーム

<!-- gen:icon -->
![デスワーム](game:interface/icons/characters/pagan_infernal_engine.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Infernal Engine
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 食料400、金50 |
| 食料消費 | 2 |
| 耐久力 | 500 |
| 防御力 | 5（正面5、側面3.75、背面0.5） |
| 近接攻撃 | 20、2秒ごと |
| 飛び道具の攻撃 | 70、5秒ごと、射程60m |
| 建物へのダメージ | 60（1発ごと） |
| 速度 | 3.5 |
| 視界 | 12 (60m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

デスワームは[環状列石](../buildings/henge.md)から現れる異教の戦争兵器です。耐久力500で、遠距離攻撃を三つ持っています。70（建物には60）のダメージを与える石、毒の雲、そして粘液だまりです。費用は食料400、金50です。動きは遅く（速度3.5）、防御力は正面5、後ろはほぼなく、命令するまで自分からは攻撃しません。

## 訓練・建設する場所 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **訓練する建物：** [環状列石](../buildings/henge.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- [デスワーム](../upgrades/infernal-engine.md)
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
- [闇の門に入る](../commands/enter-dark-portal.md)
- [射撃中止](../commands/hold-fire.md)
- [自由射撃](../commands/fire-at-will.md)
- [胆石を吐く](../commands/spit-projectile.md)
- [毒の胆汁を噴射](../commands/poison-bile.md)
- [粘液を飛ばす](../commands/squirt-ichor.md)
- [弾薬を補充](../commands/resupply.md)
- [船に乗る](../commands/board-vessel.md)
- [次に選ぶユニットを護衛](../commands/guard.md)
- [逃走](../commands/run-away.md)
- [移動](../commands/move.md)
<!-- /gen:commands -->

## 能力 <!-- #abilities -->

三つの攻撃はどれも60m先まで届き、60まで入るマナバーを使います。バーは最初は空で、毎秒約1ポイントずつひとりでにたまります。

- **[胆石を吐く](../commands/spit-projectile.md)：** 1発につきマナ2。ダメージ70、建物へのダメージ60から、防御力を引きます。着弾点から8m以内のユニットは、味方も含めてその10分の1を受けます。
- **[毒の胆汁を噴射](../commands/poison-bile.md)：** マナ30。着弾点から15m以内のユニットは、敵も味方も、3秒ごとに耐久力を10ずつ、8回失います（約24秒で最大80）。
- **[粘液を飛ばす](../commands/squirt-ichor.md)：** マナ50。15mの粘液だまりができます。中にいる者は約31秒のあいだ、毎秒耐久力を2失い、はうような遅さ（速度1）になります。
- **悪魔：** 聖なる炎のダメージが2倍になり、[悪魔祓い](../commands/exorcism.md)も効きます。

## 有利な相手 <!-- #strong-against -->

以下のダメージは、1撃または1発ごとの値です。研究、経験、高さ、隊形の補正は含みません。攻撃から、当たった面の防御力を引いた値です（[戦闘](../mechanics/combat.md)を参照）。

- **離れた相手すべて：** 石は1発70で、騎士に58、[帝国パイク兵](man-at-arms.md)に55を与えます。
- **固まった部隊：** 毒の胆汁と粘液は、防御力に関係なく隊形全体を襲います。粘液は、ほかの武器で狙えるように敵を足止めします。
- **建物：** 石1発につき、建物へのダメージは60です。

## 不利な相手 <!-- #weak-against -->

- **騎兵と足の速い部隊：** どの騎兵もデスワームにとても有利と評価されています。騎士の一撃は、正面から24、背後から28を与えます。
- **弓兵と銃兵：** 矢への防御力がないので、矢は10、銃弾は15を与えます。
- **目標の近くの味方：** 胆汁と粘液は、敵と同じように味方も傷つけます。

## ヒント <!-- #tips -->

- 戦列の後ろに置き、攻撃を命じましょう。命令を待っています。
- 隊形に粘液を浴びせ、はっているあいだに石を撃ち込みましょう。
- 胆汁と粘液の中に味方を入れないようにしましょう。
