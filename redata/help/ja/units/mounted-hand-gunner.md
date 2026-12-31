---
title: 竜騎兵
order: 10
translation-of: b80021e41b3e
---

# 竜騎兵

<!-- gen:icon -->
![竜騎兵](game:interface/icons/characters/tech_mounted_gunner.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Mounted Hand Gunner
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 食料100、金20 |
| 食料消費 | 1 |
| 耐久力 | 120 |
| 防御力 | 7（正面1、側面0、背面0） |
| 近接攻撃 | 22、2秒ごと |
| 飛び道具の攻撃 | 20、4秒ごと、射程75m |
| 速度 | 12 |
| 視界 | 15 (75m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

竜騎兵は、銃を持った騎兵です。速度12、耐久力120。4秒ごとに20の銃弾を75m先まで撃ちます。[厩舎](../buildings/stables.md)で訓練し、費用は食料100と金20です。[火薬](../upgrades/celestial-gunpowder.md)が必要で、異教の道では訓練できません。軽騎兵で、防御力はほとんどありません（正面1、ほかは0）。

## 能力 <!-- #abilities -->

- **[撃つ（銃弾）](../commands/fire-bullet.md)：** 満タンのマナバーで13発撃てます。バーは1秒に約1ずつ回復し、[補給馬車](supply-wagon.md)の近くでは速くなります。目標が直接見えている必要があり、丘や城壁越しには撃ちません。
- **銃弾は矢とは別物：** 矢がほとんど効かないユニット（攻城兵器、司祭、大天使）も、銃弾なら防御力を引いただけのダメージをそのまま受けます。
- **[散兵戦](../commands/skirmish-mode.md)：** 敵の重歩兵、重騎兵、戦う攻城獣が約37m以内に来ると、反対側へ走って離れ、撃ち続けます。隊形を組んでいるときや、すぐ前に自軍の杭柵か重歩兵がいるときは離れません。[陣地固守（隊形）](../commands/hold-ground.md)でこの動きを止められます。
- **[次に選ぶユニットを追従](../commands/follow.md)：** ほかのユニットのそばに付いていきます。

## 有利な相手 <!-- #strong-against -->

- **足の遅い重歩兵：** 軽騎兵にとって理想の目標と評価されています。[槍兵](spearman.md)の正面には1発12、背面には19。槍兵は追いつけません。
- **攻城兵器と司祭：** 弓兵ではまったく効かない[マンゴネル](mangonel.md)にも、1発15を与えます。
- **軽装の歩兵：** [弓兵](archer.md)に1発18です。

## 不利な相手 <!-- #weak-against -->

- **重騎兵：** [騎士](knight.md)の一撃は28で、五撃で倒されます。
- **近接戦すべて：** 自分の一撃は22ですが、防御力が1なので、接近戦では必ず負けます。
- **弓兵：** [弓兵](archer.md)の矢は1発14です。
- 視界を遮る丘、城壁、森。

## 訓練・建設する場所 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **訓練する建物：** [厩舎](../buildings/stables.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- [火薬](../upgrades/celestial-gunpowder.md)
- 帝国または中立の陣営のみ。[メイポール](../buildings/maypole.md)を建てる（異教の道）とボタンは消えます。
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
- [次に選ぶユニットを追従](../commands/follow.md)
- [尋問](../commands/interrogate.md)
- [撃つ（銃弾）](../commands/fire-bullet.md)
- [兵士を農民に戻す](../commands/military-unit-convert-to-peasant.md)
- [駐留](../commands/garrison.md)
- [船に乗る](../commands/board-vessel.md)
- [整列](../commands/formation.md)
- [弾薬を補充](../commands/resupply.md)
- [次に選ぶユニットを護衛](../commands/guard.md)
- [逃走](../commands/run-away.md)
- [稽古](../commands/train.md)
- [移動](../commands/move.md)
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- 駆け込んで撃ち、駆け去る。戦列に並べず、襲撃に使いましょう。散兵戦をオンにしておけば、重装の部隊から自分で離れます。
- 弓兵ではほとんど傷つけられない、敵の攻城兵器と聖職者を撃ちましょう。
- 騎兵を追い払えるように、近くに槍兵を置きましょう。
