---
title: 加莱塞战船
order: 10
translation-of: 83ff6c0c5633
---

# 加莱塞战船

<!-- gen:icon -->
![加莱塞战船](game:interface/icons/characters/unaligned_bombard_boat.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Bombard Boat
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 800 木材、100 黄金 |
| 食物消耗 | 4 |
| 生命值 | 700 |
| 护甲 | 30（正面 22、侧面 22、背面 22） |
| 近战攻击 | 20，每 2 秒一次 |
| 远程攻击 | 50，每 10 秒一次，射程 150 米 |
| 对建筑的伤害 | 35 每发 |
| 速度 | 5 |
| 视野 | 20（100 米） |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

加莱塞战船是最重型的战船：700 点生命值，各面护甲 22，舰炮每 10 秒发射一枚伤害 50（对建筑 35）的炮弹，射程约 150 米。费用 800 木材和 100 黄金。它的炮弹永远用不完。

## 训练 / 建造地点 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **训练地点：** [码头](../buildings/dock-wood.md)
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- [射石炮（研究）](../upgrades/gunpowder.md)
<!-- /gen:needs -->

## 后续 <!-- #leads-to -->

<!-- gen:leads -->
- 无：不解锁任何建筑、单位或研究。
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [停止](../commands/halt.md)
- [停止射击](../commands/hold-fire.md)
- [自由射击](../commands/fire-at-will.md)
- [开火（射石炮）](../commands/fire-bombard.md)
- [护卫下一个选中的单位](../commands/guard.md)
- [修理（在码头）](../commands/docking.md)
- [移动](../commands/move.md)
<!-- /gen:commands -->

## 能力 <!-- #abilities -->

- **[开火（射石炮）](../commands/fire-bombard.md)：** 50 点伤害和 35 点建筑伤害，每 10 秒一发。弹着点 8 米内的所有单位，包括你自己的，都受十分之一伤害。与陆上的射石炮不同，它没有最小射程，也没有弹药限制。
- **[修理（在码头）](../commands/docking.md)：** 在己方码头 25 米内，每秒修复 10 点生命值，每秒消耗 1 木材。

## 克制 <!-- #strong-against -->

下列伤害都是每击或每发的数值，不含研究、经验、高度和编队加成，即攻击力减去受击一侧的护甲（见[战斗](../mechanics/combat.md)）。

- **其他船只。** 每发炮弹对[海盗船](arrow-boat.md)造成 42 点，对[柯克船](cog.md)船头 25 点、侧舷 40 点；[火船](fire-boat.md)两发就沉。
- **沿海城镇和岸上的部队：** 可以在它们远远够不着的地方开火。

## 惧怕 <!-- #weak-against -->

- **成群的火船。** 每支箭穿过护甲后仍有 8 点，每 2 秒三支，而且火船速度很快。
- **射速缓慢。** 每 10 秒才一发，很容易打不中移动目标。

## 提示 <!-- #tips -->

- 它称霸水面，能从沿海城镇够不着的地方炮轰它们。
- 让海盗船与它同行，在火船逼近之前将其击沉。
