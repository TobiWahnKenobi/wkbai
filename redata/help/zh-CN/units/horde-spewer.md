---
title: 蜘蛛恶魔
order: 10
translation-of: 9d6e5bdffd05
---

# 蜘蛛恶魔

<!-- gen:icon -->
![蜘蛛恶魔](game:interface/icons/characters/pagan_horde_spewer.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Horde Spewer
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 300 食物、25 黄金 |
| 食物消耗 | 3 |
| 生命值 | 500 |
| 护甲 | 10（正面 2、侧面 0、背面 0） |
| 远程攻击 | 30，每 4 秒一次，射程 30 米 |
| 速度 | 10 |
| 视野 | 6（30 米） |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

蜘蛛恶魔是出自[巨石阵](../buildings/henge.md)的快速异教怪物：速度 10，500 点生命值，喷出的酸液能灼伤面前的一切。它几乎没有护甲（正面 2，其余各面 0），也没有近战攻击。

## 训练 / 建造地点 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **训练地点：** [巨石阵](../buildings/henge.md)
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- 建造[柳条人](../buildings/wickerman.md)
- 仅限异教或中立阵营：建造[教堂](../buildings/church-stone.md)（帝国路线）后按钮消失。
<!-- /gen:needs -->

## 后续 <!-- #leads-to -->

<!-- gen:leads -->
- 无：不解锁任何建筑、单位或研究。
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [占领](../commands/capture.md)
- [停止](../commands/halt.md)
- [进入黑暗传送门](../commands/enter-dark-portal.md)
- [酸液喷射](../commands/spew-acid.md)
- [停止射击](../commands/hold-fire.md)
- [自由射击](../commands/fire-at-will.md)
- [补充弹药](../commands/resupply.md)
- [护卫下一个选中的单位](../commands/guard.md)
- [逃跑](../commands/run-away.md)
- [移动](../commands/move.md)
<!-- /gen:commands -->

## 能力 <!-- #abilities -->

- **[酸液喷射](../commands/spew-acid.md)：** 前方 45° 宽、35 米长的锥形范围内，所有敌方单位和建筑都受到 30 点伤害和 50 点建筑伤害。护甲不起作用。它在约 30 米处开始喷射。
- **酸液储量：** 法力条上限 150，开始时是满的。每次喷射消耗 25，所以满格可喷 6 次。它约每秒自行恢复 1 点，[补给车](supply-wagon.md)能加快恢复。
- **[停止射击](../commands/hold-fire.md) / [自由射击](../commands/fire-at-will.md)：** 关闭和开启自动喷射。
- **恶魔：** 圣焰对它伤害加倍，[驱除恶魔](../commands/exorcism.md)对它有效。绿生术不能把它变成树。

## 克制 <!-- #strong-against -->

下列伤害都是每击或每发的数值，不含研究、经验、高度和编队加成，即攻击力减去受击一侧的护甲（见[战斗](../mechanics/combat.md)）。

- **密集的部队。** 锥形范围内人人受伤 30 点，无视任何护甲：喷两次就能消灭一队弓箭手或火枪手（50 点生命值）。
- **重步兵、攻城器械和建筑。** 它的固定伤害无视他们的护甲，每次喷射 50 点建筑伤害对房屋和城墙也很有威胁。游戏判定它擅长对付重步兵、骑兵和攻城器械。

## 惧怕 <!-- #weak-against -->

- **元素：** 游戏判定它们擅长对付它，而你军队里的其他部队也奈何不了它们。
- **一切能靠近它的敌人。** 护甲只有 2，一支箭伤它 13 点，骑士每击 27。酸液用完后，它就无法还手。
- **[审判官](inquisitor.md)：** 圣焰每发 58 点，驱除恶魔最多 200 点。

## 提示 <!-- #tips -->

- 利用它的速度：冲进去，对着密集的编队或一队弓箭手喷一口，再冲出来。
- 留意法力条；不足 25 时它毫无还手之力。
- 对付它要把部队散开，趁它酸液用完时派骑兵出击。
