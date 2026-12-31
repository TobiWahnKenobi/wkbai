---
title: 工兵
order: 10
translation-of: 873e65f8e7b7
---

# 工兵

<!-- gen:icon -->
![工兵](game:interface/icons/characters/unaligned_sapper.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Sapper
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 150 食物、25 黄金 |
| 食物消耗 | 1 |
| 生命值 | 100 |
| 护甲 | 5（正面 5、侧面 3.75、背面 0.5） |
| 近战攻击 | 15，每 2 秒一次 |
| 对建筑的伤害 | 20 每击 |
| 速度 | 4 |
| 视野 | 5（25 米） |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

工兵是军队的工程师。他负责建造攻城器械（[攻城锤](battering-ram.md)、[攻城塔](siege-tower.md)、[重力抛石机](trebuchet.md)、[火箭发射车](rocket-launcher.md)）、木制的[木桩围栏](../buildings/palings.md)、[训练假人](../buildings/training-dummy.md)和炸药地雷，还能在野外修理器械。他在[军械库](../buildings/armoury-stone.md)训练，费用为 150 食物和 25 黄金，生命值 100；他自己每击对建筑造成 20 点坚固度伤害。

## 能力 <!-- #abilities -->

- **炸药地雷：** 研究[炸药地雷](../upgrades/explosive-mine.md)（在军械库，100 黄金）后，每名工兵可以埋设一枚[地雷](../buildings/explosive-mine.md)，不花资源，只要半秒。埋下新的，旧的就会消失；工兵死了，地雷也随之消失。
- **[引爆地雷](../commands/detonate-mine.md)：** 工兵点燃通向地雷的引线。爆炸不分敌我，波及 30 米内的所有单位和建筑，中心处最多造成 480 点伤害，削减 300 点坚固度，越远越少。之后工兵可以再埋一枚。
- **[拆除炸药](../commands/defuse-mine.md)：** 在任意地雷旁待 5 秒，就能把它拆除。
- **[修理（单位）](../commands/repair-character.md)：** 修理攻城器械、马车和船只，每次修复 3 点生命值，耗费 1 木材。
- **[修理（工兵）](../commands/sapper-repair.md)：** 加快己方木桩围栏的建造。
- **木桩围栏**（20 木材，建造 5 秒）是任何单位都过不去的栅栏。前方有木桩围栏时，你的弓箭手不会因敌人靠近而后退。

## 克制 <!-- #strong-against -->

- **城墙和建筑：** 靠他建造的器械和地雷。
- **密集的部队：** 只要他们踏上地雷。

## 惧怕 <!-- #weak-against -->

- **任何士兵：** 他只有 100 点生命值和 5 点护甲。
- 地雷附近的**己方部队：** 爆炸不会放过任何人。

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
- **可建造：** [炸药地雷](../buildings/explosive-mine.md)、[训练假人](../buildings/training-dummy.md)、[木桩围栏](../buildings/palings.md)、[攻城锤](battering-ram.md)、[攻城塔](siege-tower.md)、[重力抛石机](trebuchet.md)、[火箭发射车](rocket-launcher.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [占领](../commands/capture.md)
- [引爆地雷](../commands/detonate-mine.md)
- [拆除炸药](../commands/defuse-mine.md)
- [停止](../commands/halt.md)
- [进入黑暗传送门](../commands/enter-dark-portal.md)
- [修理（单位）](../commands/repair-character.md)
- [审讯](../commands/interrogate.md)
- [攻击](../commands/attack.md)
- [从攻城塔登墙](../commands/scale-siege-tower.md)
- [建造](../commands/build.md)
- [接管马车](../commands/take-cart.md)
- [修理（工兵）](../commands/sapper-repair.md)
- [完成建造](../commands/finish-building.md)
- [完成城墙](../commands/finish-wall.md)
- [修理城墙](../commands/repair-wall.md)
- [将士兵转为农民](../commands/military-unit-convert-to-peasant.md)
- [驻守](../commands/garrison.md)
- [上船](../commands/board-vessel.md)
- [补充弹药](../commands/resupply.md)
- [护卫下一个选中的单位](../commands/guard.md)
- [逃跑](../commands/run-away.md)
- [移动](../commands/move.md)
<!-- /gen:commands -->

## 提示 <!-- #tips -->

- 让工兵随军同行：攻城器械就地建造，离你要攻破的城墙越近越好。
- 把地雷埋在城门口或狭窄的隘口，让部下退到 30 米以外，等敌人踏上去再引爆。
- 用木桩围栏把弓箭手围起来，骑兵就冲不到他们跟前。
