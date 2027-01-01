---
title: 弓兵
order: 10
translation-of: ece76fd146b8
---

# 弓兵

<!-- gen:icon -->
![弓兵](game:interface/icons/characters/unaligned_archer.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Archer
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 食料60、木材20 |
| 食料消費 | 1 |
| 耐久力 | 50 |
| 防御力 | 6（正面2、側面1、背面0） |
| 近接攻撃 | 15、1.5秒ごと |
| 飛び道具の攻撃 | 15、3.2秒ごと、射程70m |
| 速度 | 5.5 |
| 視界 | 14 (70m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

弓兵は基本の射撃兵です。[兵舎](../buildings/barracks-stone.md)で食料60、木材20で訓練でき、研究はいりません。3.2秒ごとに攻撃15の矢を70m先まで放ちますが、耐久力は50、防御力は正面2、背面0しかありません。

## 訓練・建設する場所 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **訓練する建物：** [兵舎](../buildings/barracks-stone.md)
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
- [隊形に加わる](../commands/join-formation.md)
- [停止](../commands/halt.md)
- [射撃中止](../commands/hold-fire.md)
- [自由射撃](../commands/fire-at-will.md)
- [陣地固守（隊形）](../commands/hold-ground.md)
- [散兵戦](../commands/skirmish-mode.md)
- [闇の門に入る](../commands/enter-dark-portal.md)
- [尋問](../commands/interrogate.md)
- [弾薬を補充](../commands/resupply.md)
- [攻城塔から城壁に登る](../commands/scale-siege-tower.md)
- [荷車を引き取る](../commands/take-cart.md)
- [矢を射る](../commands/fire-arrow.md)
- [死肉を食う](../commands/eat-carrion.md)
- [兵士を農民に戻す](../commands/military-unit-convert-to-peasant.md)
- [駐留](../commands/garrison.md)
- [船に乗る](../commands/board-vessel.md)
- [整列](../commands/formation.md)
- [稽古](../commands/train.md)
- [次に選ぶユニットを護衛](../commands/guard.md)
- [逃走](../commands/run-away.md)
- [移動](../commands/move.md)
<!-- /gen:commands -->

## 能力 <!-- #abilities -->

- **[矢を射る](../commands/fire-arrow.md)：** ダメージ15、約3.2秒ごとに1本、射程70m。目標が直接見えないときは、壁や丘を越えて山なりに射ます。その場合、命中率は下がります。
- **弾薬：** 矢6本。毎秒約1ポイントずつひとりでに回復し、[補給馬車](supply-wagon.md)から25m以内（[兵站術](../upgrades/logistics.md)のあとは50m）では速くなります。補給なしだと、矢1本に約14秒かかります。
- **火矢：** [火矢](../upgrades/flaming-arrow.md)を研究すると（[ギルド会館](../buildings/guildhall-stone.md)）、建物、船、爆薬荷車には自動で火矢を放ちます。火矢1本で矢2本ぶんの弾薬を使います。当たった建物は、耐火性によっては燃え出し、火は25m以内の建物に広がります。
- **[散兵戦](../commands/skirmish-mode.md)：** 近づく敵から30mの距離まで、射ながら下がります。
- [**荷車を引き取る**](../commands/take-cart.md)と[**死肉を食う**](../commands/eat-carrion.md)も使えます（負傷した弓兵は羊の肉を食べられます）。

## 有利な相手 <!-- #strong-against -->

以下のダメージは、1撃または1発ごとの値です。研究、経験、高さ、隊形の補正は含みません。攻撃から、当たった面の防御力を引いた値です（[戦闘](../mechanics/combat.md)を参照）。

- **鎧のない部隊：** 矢1本で農民や投槍兵に14、弓兵や銃兵に13、騎乗の女狩人に13を与えます。
- **銃兵：** ゲームの評価では、弓兵は銃兵に有利で、その逆ではありません。弓兵は遮蔽物越しに射てますが、銃兵にはできません。
- **側面や背後からの騎兵：** 騎士の側面には10、背面には14です。正面には3しか通りません。

## 不利な相手 <!-- #weak-against -->

- **正面の鎧：** 騎士の正面には3、[重装兵](pikeman.md)には3、[帝国パイク兵](man-at-arms.md)には1です。
- **矢への防御力を持つ相手：** 攻城兵器、聖職者、補給馬車、精霊、ベヒモス、アバドン、大天使が受ける矢のダメージは4分の1です。マンゴネルの正面には何も通りません。
- **重騎兵：** 騎士は弓兵を2撃（1撃27）で倒します。どの重騎兵も、弓兵に有利と評価されています。

## ヒント <!-- #tips -->

- 弓兵は槍兵や重装兵の後ろに置き、戦列越しに射させましょう。
- 側面と背面を狙いましょう。鎧を着た部隊は、正面からの矢をほとんど気にしません。
- 長い戦いでは補給馬車を近くに置きましょう。矢6本はすぐに尽きます。
- 攻城兵器には弓兵ではなく、銃兵や兵器を当てましょう。
