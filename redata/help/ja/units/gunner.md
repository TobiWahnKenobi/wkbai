---
title: 銃兵
order: 10
translation-of: 45b44ca213fc
---

# 銃兵

<!-- gen:icon -->
![銃兵](game:interface/icons/characters/tech_gunner.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Gunner
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 食料100、金15 |
| 食料消費 | 1 |
| 耐久力 | 50 |
| 防御力 | 6（正面2、側面1、背面0） |
| 近接攻撃 | 15、2秒ごと |
| 飛び道具の攻撃 | 20、4.2秒ごと、射程70m |
| 建物へのダメージ | 1（1発ごと） |
| 速度 | 5.5 |
| 視界 | 14 (70m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

銃兵はマスケット銃で、約4秒ごとに70m先まで20のダメージを与えます。[兵舎](../buildings/barracks-stone.md)で食料100、金15で訓練でき、[射石砲（研究）](../upgrades/gunpowder.md)、[火薬](../upgrades/celestial-gunpowder.md)、[大学](../buildings/university.md)のどれかが必要です。純粋な道（大天使像またはウィッカーマン）に進むと、ボタンは消えます。耐久力は50、正面の防御力は2です。

## 訓練・建設する場所 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **訓練する建物：** [兵舎](../buildings/barracks-stone.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- [射石砲（研究）](../upgrades/gunpowder.md)または[火薬](../upgrades/celestial-gunpowder.md)または建設：[大学](../buildings/university.md)
- 純粋な道では使えません。[大天使像](../buildings/michael-statue.md)または[ウィッカーマン](../buildings/wickerman.md)を建てるとボタンは消えます。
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
- [撃つ（銃弾）](../commands/fire-bullet.md)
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

## 能力 <!-- #abilities -->

- **[撃つ（銃弾）](../commands/fire-bullet.md)：** ダメージ20、3.4～5秒ごとに1発、射程70m。目標がはっきり見えていなければならず、壁や丘越しには撃てません。
- **銃弾は矢への防御力を貫く：** 矢をものともしない攻城兵器、聖職者、怪物にも、銃弾はダメージをすべて与えます。
- **弾薬：** 16発。毎秒約1ポイントずつひとりでに回復し、[補給馬車](supply-wagon.md)から25m以内（[兵站術](../upgrades/logistics.md)のあとは50m）では速くなります。
- **[散兵戦](../commands/skirmish-mode.md)：** 近づく敵から40mの距離まで下がります。
- [**荷車を引き取る**](../commands/take-cart.md)も使えます。
- [銃剣](../upgrades/upgrade-to-bayonet.md)を研究すると、銃兵はすべて[銃剣兵](gunner-bayonet.md)になります。

## 有利な相手 <!-- #strong-against -->

以下のダメージは、1撃または1発ごとの値です。研究、経験、高さ、隊形の補正は含みません。攻撃から、当たった面の防御力を引いた値です（[戦闘](../mechanics/combat.md)を参照）。

- **攻城兵器と聖職者：** 矢がまったく効かないマンゴネル、射石砲、司教にも、1発15を与えます。
- **軽装の部隊：** 弓兵に18、農民や投槍兵に19です。
- **鎧：** 矢よりよく通ります。騎士や[重装兵](pikeman.md)の正面に、矢なら3のところを8与えます。

## 不利な相手 <!-- #weak-against -->

- **弓兵：** ゲームの評価では、弓兵は銃兵に有利で、その逆ではありません。弓兵は遮蔽物越しに射てますが、銃兵には開けた視線が必要です。
- **重騎兵：** 騎士の一撃は27で、2撃で倒されます。重騎兵はどの射撃部隊にも有利と評価されています。
- **最も厚い鎧：** [太陽の戦士](pagan-pikeman.md)には2、[ベヒモス](behemoth.md)や[アバドン](abaddon.md)には1です。

## ヒント <!-- #tips -->

- 銃兵はもろい（耐久力50）ので、戦列の後ろに置きましょう。
- 兵器、聖職者、矢に強い怪物など、矢では傷つかない相手に使いましょう。
- 開けた場所に置きましょう。生け垣や尾根の陰からは撃ちません。
