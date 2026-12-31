---
title: 火船
order: 10
translation-of: 7a6e6c8c6365
---

# 火船

<!-- gen:icon -->
![火船](game:interface/icons/characters/Fire_Boat.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Fire Boat
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 100 食物、200 木材 |
| 食物消耗 | 2 |
| 生命值 | 70 |
| 护甲 | 10（正面 1、侧面 1、背面 1） |
| 近战攻击 | 20，每 2 秒一次 |
| 远程攻击 | 30，每 2 秒一次，射程 35 米 |
| 对建筑的伤害 | 5 每发 |
| 速度 | 10 |
| 视野 | 7（35 米） |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

火船速度快（10）却很脆弱，只有 70 点生命值和 1 点护甲，会向船只和岸边倾泻燃烧箭：每 2 秒三支，每支伤害 30。在[码头](../buildings/dock-wood.md)建造，费用 100 食物和 200 木材。

## 训练 / 建造地点 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **训练地点：** [码头](../buildings/dock-wood.md)
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- 除训练它的建筑和费用外，没有其他要求。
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
- [燃烧箭齐射](../commands/arrow-boat-attack.md)
- [护卫下一个选中的单位](../commands/guard.md)
- [修理（在码头）](../commands/docking.md)
- [移动](../commands/move.md)
<!-- /gen:commands -->

## 能力 <!-- #abilities -->

- **[燃烧箭齐射](../commands/arrow-boat-attack.md)：** 每 2 秒向 35 米内的敌人射出 3 支燃烧箭：每支 30 点伤害和 5 点建筑伤害。它们不是普通箭矢，箭矢护甲挡不住。它们不会点燃建筑，但能引爆[炸药车](explosive-cart.md)。
- **[修理（在码头）](../commands/docking.md)：** 在己方码头 25 米内，每秒修复 10 点生命值，每秒消耗 1 木材。

## 克制 <!-- #strong-against -->

下列伤害都是每击或每发的数值，不含研究、经验、高度和编队加成，即攻击力减去受击一侧的护甲（见[战斗](../mechanics/combat.md)）。

- **近距离的船只。** 每支箭对[海盗船](arrow-boat.md)造成 22 点，对[柯克船](cog.md)侧舷 20 点，就连对[加莱塞战船](bombard-boat.md)也有 8 点，每 2 秒三支。
- **岸上的部队：** 包括有箭矢护甲的攻城器械和神职人员：对骑士正面 18，对投石车正面 25。

## 惧怕 <!-- #weak-against -->

- **海盗船。** 一次齐射三支弩箭（每支 25）就能把它击沉。
- **一切能还击的目标：** 70 点生命值只够挨两发加莱塞战船的炮弹或五支箭。
- **射程：** 只有 35 米，必须靠得很近。

## 提示 <!-- #tips -->

- 一次派出几艘：它们烧得快，沉得也快。
- 利用速度贴近加莱塞战船和柯克船，并避开海盗船。
