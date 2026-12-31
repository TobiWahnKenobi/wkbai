---
title: 龙骑兵
order: 10
translation-of: b80021e41b3e
---

# 龙骑兵

<!-- gen:icon -->
![龙骑兵](game:interface/icons/characters/tech_mounted_gunner.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Mounted Hand Gunner
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 100 食物、20 黄金 |
| 食物消耗 | 1 |
| 生命值 | 120 |
| 护甲 | 7（正面 1、侧面 0、背面 0） |
| 近战攻击 | 22，每 2 秒一次 |
| 远程攻击 | 20，每 4 秒一次，射程 75 米 |
| 速度 | 12 |
| 视野 | 15（75 米） |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

龙骑兵是带火枪的骑兵：速度 12，生命值 120，每 4 秒射击一次，伤害 20，射程 75 米，在[马厩](../buildings/stables.md)训练，费用为 100 食物和 20 黄金。他需要[火药](../upgrades/celestial-gunpowder.md)，异教路线无法训练。他是轻骑兵，几乎没有护甲（正面 1，其余没有）。

## 能力 <!-- #abilities -->

- **[开火（子弹）](../commands/fire-bullet.md)：** 满法力条可射 13 发；法力条每秒约恢复 1 点，在[补给车](supply-wagon.md)附近更快。他需要看得见目标，不会隔着山丘或城墙开火。
- **子弹不同于箭矢：** 不怕箭矢的单位（攻城器械、教士、大天使）会受到子弹的全部伤害，只减去自身护甲。
- **[游击骚扰](../commands/skirmish-mode.md)：** 敌方重步兵、重骑兵或作战的攻城巨兽进入约 37 米内时，他会策马退到远处继续射击。在编队中，或前方不远处有己方的木桩围栏或重步兵时，他不会后退。[坚守阵地（编队）](../commands/hold-ground.md)可关闭这种行为。
- **[跟随下一个选中的单位](../commands/follow.md)：** 让他一直跟在另一个单位旁边。

## 克制 <!-- #strong-against -->

- **缓慢的重步兵：** 轻骑兵的理想目标。正面打[长矛兵](spearman.md)每发 12，背面 19，而长矛兵追不上他。
- **攻城器械和教士：** 打[投石车](mangonel.md)每发 15，换成弓箭手则毫无作用。
- **轻装步兵：** 打[弓箭手](archer.md)每发 18。

## 惧怕 <!-- #weak-against -->

- **重骑兵：** [骑士](knight.md)每击 28，五击就能杀死他。
- **任何近战：** 他自己的一击有 22，但护甲只有 1，贴身战必败。
- **弓箭手：** [弓箭手](archer.md)每箭 14。
- 山丘、城墙和树林会挡住他的视线。

## 训练 / 建造地点 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **训练地点：** [马厩](../buildings/stables.md)
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- [火药](../upgrades/celestial-gunpowder.md)
- 仅限帝国或中立阵营：建造[五月柱](../buildings/maypole.md)（异教路线）后按钮消失。
<!-- /gen:needs -->

## 后续 <!-- #leads-to -->

<!-- gen:leads -->
- 无：不解锁任何建筑、单位或研究。
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [占领](../commands/capture.md)
- [接管马车](../commands/take-cart.md)
- [加入编队](../commands/join-formation.md)
- [停止](../commands/halt.md)
- [停止射击](../commands/hold-fire.md)
- [自由射击](../commands/fire-at-will.md)
- [坚守阵地（编队）](../commands/hold-ground.md)
- [游击骚扰](../commands/skirmish-mode.md)
- [跟随下一个选中的单位](../commands/follow.md)
- [审讯](../commands/interrogate.md)
- [开火（子弹）](../commands/fire-bullet.md)
- [将士兵转为农民](../commands/military-unit-convert-to-peasant.md)
- [驻守](../commands/garrison.md)
- [上船](../commands/board-vessel.md)
- [列队](../commands/formation.md)
- [补充弹药](../commands/resupply.md)
- [护卫下一个选中的单位](../commands/guard.md)
- [逃跑](../commands/run-away.md)
- [操练](../commands/train.md)
- [移动](../commands/move.md)
<!-- /gen:commands -->

## 提示 <!-- #tips -->

- 冲上去，开火，撤走：他适合袭扰，不适合列阵。让游击骚扰保持开启，他会自己避开重装部队。
- 射击敌方的攻城器械和神职人员，弓箭手几乎伤不了它们。
- 让己方长矛兵待在他附近，抵挡骑兵。
