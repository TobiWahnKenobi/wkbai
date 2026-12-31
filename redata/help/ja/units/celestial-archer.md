---
title: 帝国弓兵
order: 10
translation-of: 663d2e71ed1c
---

# 帝国弓兵

<!-- gen:icon -->
![帝国弓兵](game:interface/icons/characters/Celestial_Archer.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Celestial Archer
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 食料100、金20 |
| 食料消費 | 1 |
| 耐久力 | 70 |
| 防御力 | 6（正面5、側面1、背面0） |
| 近接攻撃 | 15、1.5秒ごと |
| 飛び道具の攻撃 | 20、6秒ごと、射程125m |
| 速度 | 5.5 |
| 視界 | 25 (125m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

帝国弓兵は帝国の道の精鋭の弓兵です。耐久力70、正面の防御力5、攻撃20の矢を放ち、射程は弓兵の中で最も長い125mです。射撃は遅く、約6秒ごとに1回です。費用は食料100、金20で、[大天使像](../buildings/michael-statue.md)が必要です。

## 訓練・建設する場所 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **訓練する建物：** [兵舎](../buildings/barracks-stone.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- 建設：[大天使像](../buildings/michael-statue.md)
- 帝国または中立の陣営のみ。[メイポール](../buildings/maypole.md)を建てる（異教の道）とボタンは消えます。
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
- [尋問](../commands/interrogate.md)
- [矢を射る](../commands/fire-arrow.md)
- [狩り（飛び道具）](../commands/hunt-missile.md)
- [兵士を農民に戻す](../commands/military-unit-convert-to-peasant.md)
- [駐留](../commands/garrison.md)
- [船に乗る](../commands/board-vessel.md)
- [整列](../commands/formation.md)
- [稽古](../commands/train.md)
- [弾薬を補充](../commands/resupply.md)
- [攻城塔から城壁に登る](../commands/scale-siege-tower.md)
- [次に選ぶユニットを護衛](../commands/guard.md)
- [逃走](../commands/run-away.md)
- [移動](../commands/move.md)
<!-- /gen:commands -->

## 能力 <!-- #abilities -->

- **[矢を射る](../commands/fire-arrow.md)：** ダメージ20、約6秒ごとに1本、射程125m。目標が見えないときは、壁や丘を越えて山なりに射ます。
- **弾薬：** 矢10本。毎秒約1ポイントずつひとりでに回復し、[補給馬車](supply-wagon.md)から25m以内（[兵站術](../upgrades/logistics.md)のあとは50m）では速くなります。
- **[散兵戦](../commands/skirmish-mode.md)：** 近づく敵から40mの距離まで下がります。
- **[狩り（飛び道具）](../commands/hunt-missile.md)：** 羊を射ます。

## 有利な相手 <!-- #strong-against -->

以下のダメージは、1撃または1発ごとの値です。研究、経験、高さ、隊形の補正は含みません。攻撃から、当たった面の防御力を引いた値です（[戦闘](../mechanics/combat.md)を参照）。

- **遠くの、足の遅い相手：** 射程125mは、ほかのどの弓兵や銃兵よりも長く届きます。
- **鎧のない部隊：** 1射で銃兵や弓兵に18、農民に19を与えます。
- **側面や背後からの騎兵：** 騎士の側面には15、背面には19です。正面には8です。

## 不利な相手 <!-- #weak-against -->

- **矢への防御力を持つ相手：** 攻城兵器、聖職者、精霊、ベヒモス、アバドンです。20の4分の1から防御力を引けば、何も残りません。
- **たどり着いた重騎兵：** 騎士の一撃は24を与えます。重騎兵はどの弓兵にも有利と評価されています。
- **正面が厚い鎧の相手：** [帝国パイク兵](man-at-arms.md)には5、[太陽の戦士](pagan-pikeman.md)には2しか通りません。

## ヒント <!-- #tips -->

- 視界が広いので、敵に見つかる前に目標を選べます。射て、下がりましょう。
- 射撃は遅いので、こちらに手の届かない相手に使うと生きます。
- 騎兵に備えて、前にパイク兵を置きましょう。
