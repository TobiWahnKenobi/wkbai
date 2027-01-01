---
title: 投槍兵
order: 10
translation-of: f811c36c6f5a
---

# 投槍兵

<!-- gen:icon -->
![投槍兵](game:interface/icons/characters/unaligned_javelineer.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Javelineer
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 食料90、木材20 |
| 食料消費 | 2 |
| 耐久力 | 90 |
| 防御力 | 7（正面1、側面0、背面0） |
| 近接攻撃 | 17、2秒ごと |
| 飛び道具の攻撃 | 13、4秒ごと、射程45m |
| 速度 | 13 |
| 視界 | 9 (45m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

投槍兵は騎乗して素早く戦う散兵で、速度13は通常のユニットで最速です。4秒ごとに攻撃13の投槍を45m先まで投げます。耐久力は90、防御力はほとんどありません（正面1）。[厩舎](../buildings/stables.md)で食料90、木材20で訓練できます。

## 訓練・建設する場所 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **訓練する建物：** [厩舎](../buildings/stables.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- 訓練する建物と費用のほかに条件はありません。
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- なし。建物、ユニット、研究を解放しません。
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [占領](../commands/capture.md)
- [荷車を引き取る](../commands/take-cart.md)
- [隊形に加わる](../commands/join-formation.md)
- [停止](../commands/halt.md)
- [射撃中止](../commands/hold-fire.md)
- [自由射撃](../commands/fire-at-will.md)
- [陣地固守（隊形）](../commands/hold-ground.md)
- [散兵戦](../commands/skirmish-mode.md)
- [闇の門に入る](../commands/enter-dark-portal.md)
- [尋問](../commands/interrogate.md)
- [投槍を投げる](../commands/fire-javelin.md)
- [駐留](../commands/garrison.md)
- [兵士を農民に戻す](../commands/military-unit-convert-to-peasant.md)
- [船に乗る](../commands/board-vessel.md)
- [整列](../commands/formation.md)
- [稽古](../commands/train.md)
- [弾薬を補充](../commands/resupply.md)
- [次に選ぶユニットを護衛](../commands/guard.md)
- [逃走](../commands/run-away.md)
- [移動](../commands/move.md)
<!-- /gen:commands -->

## 能力 <!-- #abilities -->

- **[投槍を投げる](../commands/fire-javelin.md)：** ダメージ13、4秒ごとに1本、射程45m。目標が見えないときは、遮蔽物を越えて山なりに投げます。
- **弾薬：** 投槍10本。毎秒約1ポイントずつひとりでに回復し、[補給馬車](supply-wagon.md)から25m以内（[兵站術](../upgrades/logistics.md)のあとは50m）では速くなります。
- **[散兵戦](../commands/skirmish-mode.md)：** 近づく敵から27mの距離を保ちます。
- [**荷車を引き取る**](../commands/take-cart.md)も使えます。
- 投槍は矢として扱われ、矢への防御力はダメージの4分の3を防ぎます。
- 待機中は[アバドン](abaddon.md)と[ベヒモス](behemoth.md)から逃げ出します。

## 有利な相手 <!-- #strong-against -->

以下のダメージは、1撃または1発ごとの値です。研究、経験、高さ、隊形の補正は含みません。攻撃から、当たった面の防御力を引いた値です（[戦闘](../mechanics/combat.md)を参照）。

- **足で振り切れる遅い部隊：** ゲームの評価では、重歩兵、重騎兵、攻城兵器に有利です。相手は追いつけず、こちらは背中を狙えます。投槍は[重装兵](pikeman.md)の背面にも騎士の背面にも12を与えます。
- **農民、弓兵、銃兵：** 投槍1本で11～12を与え、逃がしません。

## 不利な相手 <!-- #weak-against -->

- **正面の鎧：** 騎士やパイク兵の正面には1です。
- **撃ち返してくる弓兵と銃兵：** 矢は14、銃弾は19を与えてきます。
- **追いついてくるものすべて：** 騎士の一撃は28を与えます。精霊は投槍兵に有利と評価されています。
- **矢への防御力を持つ相手（兵器、聖職者、怪物）：** ほとんど効きません。

## ヒント <!-- #tips -->

- 足の速さで弓兵、農民、兵器を悩ませ、槍兵が来る前に走り去りましょう。
- 回り込んで側面と背面を狙いましょう。
- 隊形を組んだ戦列に突撃させてはいけません。
