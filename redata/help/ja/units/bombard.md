---
title: 射石砲
order: 10
translation-of: 0060df1fe37a
---

# 射石砲

<!-- gen:icon -->
![射石砲](game:interface/icons/characters/tech_bombard.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Bombard
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 食料100、木材100、金50 |
| 食料消費 | 2 |
| 耐久力 | 100 |
| 防御力 | 5（正面5、側面3.5、背面0.5） |
| 飛び道具の攻撃 | 45、10秒ごと、射程150m |
| 建物へのダメージ | 50（1発ごと） |
| 速度 | 3.7 |
| 視界 | 12 (60m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

射石砲は初期の大砲です。約10秒ごとに45（建物には50）のダメージを、20mから約150mの距離に与えます。[射石砲（研究）](../upgrades/gunpowder.md)が必要で、純粋な道に進むとボタンは消えます。耐久力は100、防御力は正面5、後ろはほぼなく、最初は射撃中止の状態です。

## 訓練・建設する場所 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **訓練する建物：** [武器庫](../buildings/armoury-stone.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- [射石砲（研究）](../upgrades/gunpowder.md)
- 純粋な道では使えません。[大天使像](../buildings/michael-statue.md)または[ウィッカーマン](../buildings/wickerman.md)を建てるとボタンは消えます。
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- なし。建物、ユニット、研究を解放しません。
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [占領](../commands/capture.md)
- [停止](../commands/halt.md)
- [射撃中止](../commands/hold-fire.md)
- [尋問](../commands/interrogate.md)
- [自由射撃](../commands/fire-at-will.md)
- [撃つ（射石砲）](../commands/fire-bombard.md)
- [船に乗る](../commands/board-vessel.md)
- [弾薬を補充](../commands/resupply.md)
- [次に選ぶユニットを護衛](../commands/guard.md)
- [逃走](../commands/run-away.md)
- [移動](../commands/move.md)
<!-- /gen:commands -->

## 能力 <!-- #abilities -->

- **[撃つ（射石砲）](../commands/fire-bombard.md)：** ダメージ45、建物へのダメージ50、8～12秒ごとに1発。約140m以内の目標は自分で選び、最大150mから撃ちます。20mより近い相手には当てられません。着弾点から8m以内のユニットは、味方も含めて10分の1のダメージを受けます。
- **弾薬：** 3発。毎秒約1ポイントずつひとりでに回復し、[補給馬車](supply-wagon.md)から25m以内（[兵站術](../upgrades/logistics.md)のあとは50m）では速くなります。補給なしだと、1発に約43秒かかります。
- **[射撃中止](../commands/hold-fire.md)：** 最初は射撃を止めています。[自由射撃](../commands/fire-at-will.md)を命じるか、目標を指示しましょう。
- **矢への防御力：** 矢と投槍のダメージは4分の1になります。30°より急な坂は登れません。

## 有利な相手 <!-- #strong-against -->

以下のダメージは、1撃または1発ごとの値です。研究、経験、高さ、隊形の補正は含みません。攻撃から、当たった面の防御力を引いた値です（[戦闘](../mechanics/combat.md)を参照）。

- **塔、砦、建物：** 相手の射程の外から、建物に1発50を与えます。
- **頑丈な目標：** 弾は騎士に33、[帝国パイク兵](man-at-arms.md)に30を与えます。矢がまったく効かない[ベヒモス](behemoth.md)や[アバドン](abaddon.md)にも20通ります。
- **弓兵：** 正面からの矢は何も通りません。

## 不利な相手 <!-- #weak-against -->

- **騎兵と、近づいてくるものすべて：** 20m以内には撃てません。騎士の一撃は24で、射石砲の耐久力は100です。どの騎兵も歩兵も、射石砲に有利と評価されています。
- **銃兵：** 1発15を与えます。

## ヒント <!-- #tips -->

- 安全な距離から塔や砦を砲撃しましょう。
- [補給馬車](supply-wagon.md)を連れていきましょう。3発はすぐになくなり、ひとりでに回復するのは遅いです。
- 騎兵に備えて、パイク兵や槍兵で守りましょう。
