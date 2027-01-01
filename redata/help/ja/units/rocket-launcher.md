---
title: ロケット発射台
order: 10
translation-of: a64f5d62baec
---

# ロケット発射台

<!-- gen:icon -->
![ロケット発射台](game:interface/icons/characters/tech_missile_launcher.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Rocket Launcher
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 木材500、金500 |
| 建設時間 | 80秒 |
| 食料消費 | 2 |
| 耐久力 | 400 |
| 防御力 | 5（正面5、側面5、背面5） |
| 近接攻撃 | 20、6秒ごと |
| 視界 | 16 (80m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

ロケット発射台は、防御力を無視するロケットを撃ちます。[ロケット術](../upgrades/rocketry.md)の研究後、[工兵](sapper.md)が木材500と金500を使って80秒で作ります。耐久力400、防御力5。完成したときは牽引準備の状態です。撃つには設置が必要で、設置中は移動できません。

## 能力 <!-- #abilities -->

- **[ロケットを発射](../commands/fire-rocket.md)：** 射程は25mから200mです。着弾点から10m以内のすべてに耐久力150と強度250、30m以内のすべてに耐久力60と強度80のダメージを与えます。直撃したユニットや建物には、さらに150と250が加わります。防御力、研究、矢への強さは関係なく、自軍と同盟軍も巻き込みます。
- **弾薬：** 満タンのマナバーでロケット1発です。バーは約38秒で満タンに戻り、[補給馬車](supply-wagon.md)の近くではもっと速くなります。
- **[牽引準備](../commands/limber.md)**（5秒）：たたんで速度3で移動できるようにします。**[設置](../commands/unlimber.md)：** 再び撃てるようにします。牽引準備の状態では撃てません。
- 設置中は、矢のダメージを4分の1しか受けません。

## 有利な相手 <!-- #strong-against -->

- **密集した隊形：** ロケット1発で、ひとかたまりの部隊を壊滅させられます。
- **防御力の高い目標：** [大天使](michael.md)、巨人、戦象、[アンデッド軍団](undead-legion.md)にも、ダメージがそのまま通ります。
- **建物：** 直撃した建物の強度を580削ります。

## 不利な相手 <!-- #weak-against -->

- **騎兵：** [騎士](knight.md)の一撃は24です。25mより近い相手は撃てず、設置中は逃げられません。
- **発射の遅さ：** 38秒に1発です。
- **目標の近くの味方。**

## 訓練・建設する場所 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **建設するユニット：** [工兵](sapper.md)（この兵器は建物のようにその場で組み立てられ、完成すると動きだします）
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- [ロケット術](../upgrades/rocketry.md)
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- なし。建物、ユニット、研究を解放しません。
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [占領](../commands/capture.md)
- [尋問](../commands/interrogate.md)
- [牽引準備](../commands/limber.md)
- [射撃中止](../commands/hold-fire.md)
- [自由射撃](../commands/fire-at-will.md)
- [ロケットを発射](../commands/fire-rocket.md)
- [停止](../commands/halt.md)
- [弾薬を補充](../commands/resupply.md)
- [次に選ぶユニットを護衛](../commands/guard.md)
- [設置](../commands/unlimber.md)
- [逃走](../commands/run-away.md)
- [移動](../commands/move.md)
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- 移動するときは[牽引準備](../commands/limber.md)、撃つときは[設置](../commands/unlimber.md)です。どこに置くかを前もって決めておきましょう。
- 自軍が近づく前に敵の隊形へ撃ち込み、乱戦には決して撃たないようにしましょう。
- 設置すると逃げられないので、しっかり護衛しましょう。
