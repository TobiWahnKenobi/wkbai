---
title: 投石车
order: 10
translation-of: 092c78d3f829
---

# 投石车

<!-- gen:icon -->
![投石车](game:interface/icons/characters/tech_mangonel.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Mangonel
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 200 食物、200 木材 |
| 食物消耗 | 2 |
| 生命值 | 200 |
| 护甲 | 5（正面 5、侧面 3.75、背面 0.5） |
| 近战攻击 | 30，每 2 秒一次 |
| 远程攻击 | 30，每 7 秒一次，射程 90 米 |
| 对建筑的伤害 | 40 每发 |
| 速度 | 3.7 |
| 视野 | 12（60 米） |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

投石车是最早能训练的投石器械，不需要研究：生命值 200，约每 7 秒投出一发石弹，伤害 30（对建筑 40），射程从 15 米到 90 米。它在[军械库](../buildings/armoury-stone.md)训练，费用为 200 食物和 200 木材。它不能进入森林和岩石地带。

## 能力 <!-- #abilities -->

- **[开火（投石车）](../commands/fire-mangonel.md)：** 目标在射程外时，它会自己靠近。每发石弹还会波及落点 8 米内的所有单位，包括你和盟友的部队：伤害为石弹的十分之一，再减去各自的护甲。
- **弹药：** 满法力条可投三发石弹；法力条每秒约恢复 1 点，在[补给车](supply-wagon.md)附近快得多。所以投完头三发后，大约每 19 秒才有一发。
- **箭矢**对它只有四分之一的伤害；敌人贴近时，它甚至会挥出 30 点伤害的一击。

## 克制 <!-- #strong-against -->

- **其他攻城器械：** 游戏判定这是攻城武器的最佳目标，包括攻城锤、重力抛石机、火箭发射车和攻城塔。
- **塔楼和城墙：** 每发削减 40 点坚固度，而且多数塔楼打不到它。
- **密集的步兵：** 正面打[长矛兵](spearman.md)每发 22，还会溅射到旁边的人。
- **弓箭手：** 他们的箭几乎伤不了它。

## 惧怕 <!-- #weak-against -->

- **骑兵：** [骑士](knight.md)每击 24（它正面护甲 5，背面几乎没有），而它打不到 15 米以内的目标。
- **火枪手和龙骑兵：** 子弹每发 15。
- **自己人：** 溅射会伤到在目标附近作战的己方部队。

## 训练 / 建造地点 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **训练地点：** [军械库](../buildings/armoury-stone.md)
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
- [占领](../commands/capture.md)
- [停止](../commands/halt.md)
- [停止射击](../commands/hold-fire.md)
- [审讯](../commands/interrogate.md)
- [自由射击](../commands/fire-at-will.md)
- [开火（投石车）](../commands/fire-mangonel.md)
- [攻击](../commands/attack.md)
- [上船](../commands/board-vessel.md)
- [补充弹药](../commands/resupply.md)
- [护卫下一个选中的单位](../commands/guard.md)
- [逃跑](../commands/run-away.md)
- [移动](../commands/move.md)
<!-- /gen:commands -->

## 提示 <!-- #tips -->

- 把它放在部队后面：15 米以内的目标它打不到。
- 头三发要打最要紧的目标；之后射速就慢下来，直到补给车为它补充弹药。
- 派长矛兵护着它，防备骑兵。
