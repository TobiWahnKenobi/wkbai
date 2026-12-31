---
title: 海盗船
order: 10
translation-of: 84496ca1d322
---

# 海盗船

<!-- gen:icon -->
![海盗船](game:interface/icons/characters/unaligned_archer_boat.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Arrow Boat
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 100 食物、400 木材 |
| 食物消耗 | 3 |
| 生命值 | 300 |
| 护甲 | 10（正面 8、侧面 8、背面 8） |
| 近战攻击 | 20，每 2 秒一次 |
| 远程攻击 | 26，每 4 秒一次，射程 70 米 |
| 速度 | 8 |
| 视野 | 14（70 米） |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

海盗船是满载弓箭手的战船：300 点生命值，各面护甲 8，每次齐射三支弩箭，每支伤害 26。在[码头](../buildings/dock-wood.md)建造，费用 100 食物和 400 木材。它的弩箭永远用不完。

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

- **[燃烧箭齐射](../commands/arrow-boat-attack.md)：** 不下命令时，它每 4 秒向 70 米内最近的最多 3 个敌方单位射出 3 支弩箭。指定目标后，它每 5 秒把 3 支弩箭全部射向该目标。
- 它的弩箭算作箭矢：有箭矢护甲的目标只受四分之一伤害。
- **[修理（在码头）](../commands/docking.md)：** 在己方码头 25 米内，每秒修复 10 点生命值，每秒消耗 1 木材。

## 克制 <!-- #strong-against -->

下列伤害都是每击或每发的数值，不含研究、经验、高度和编队加成，即攻击力减去受击一侧的护甲（见[战斗](../mechanics/combat.md)）。

- **火船。** 火船只有 70 点生命值，三支弩箭每支造成 25 点：一次齐射就能击沉。
- **岸上的部队。** 每支弩箭对弓箭手造成 24 点，对骑士 14 点，一次三支。
- **从侧面攻击柯克船**（每支弩箭 16），以及一切没有护甲的目标。

## 惧怕 <!-- #weak-against -->

- **[加莱塞战船](bombard-boat.md)：** 22 点护甲让每支弩箭只剩 4 点伤害，而加莱塞战船每发炮弹能造成 42 点。
- **岸上的攻城器械和神职人员：** 它们有箭矢护甲。
- **成群的火船：** 如果没能先把它们击沉，每艘火船每支箭造成 22 点，每 2 秒三支。

## 提示 <!-- #tips -->

- 先肃清敌方船只和岸上部队，再让柯克船登陆。
- 用它猎杀火船；加莱塞战船留给你自己的加莱塞战船对付。
- 战斗间隙让它回码头修理。
