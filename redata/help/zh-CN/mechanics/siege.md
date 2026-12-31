---
title: 攻城
order: 110
translation-of: 9c3900930f2a
---

# 攻城 <!-- #siege -->

建筑和城墙很结实。剑或矛每击只造成 **0.1** 点建筑伤害，没有攻城器械的军队光拆一座房子就要花很久。要攻破城镇，得用对工具。

## 建筑伤害 <!-- #structural-damage -->

对建筑的伤害与对单位的伤害分开计算。游戏数据集中的一些例子：

| 攻击者 | 建筑伤害 |
|---|---|
| 士兵、农民 | 每击 0.1 |
| [工兵](../units/sapper.md) | 每击 20 |
| [攻城锤](../units/battering-ram.md)、[弗摩尔巨怪](../units/rock-thrower.md) | 每击 40 |
| [投石车](../units/mangonel.md)石弹 | 40 |
| [射石炮](../units/bombard.md)炮弹 | 50 |
| [重力抛石机](../units/trebuchet.md)石弹 | 65 |
| [火箭发射车](../units/rocket-launcher.md) | 每击 135，火箭在落点附近 250 |
| [帝国战象](../units/war-elephant.md)、大型元素 | 80 至 100 |
| [大天使](../units/michael.md)、[亚巴顿](../units/abaddon.md) | 150 |

火也会持续造成伤害（[建筑与建造](buildings-and-construction.md#fire)）。

## 攻城器械 <!-- #siege-engines -->

- **射程。** 攻城器械射得很远（投石车 90 米，射石炮 150 米，重力抛石机 160 米，火箭 200 米），但打不到近处的目标：投石车为 15 米内，重力抛石机和射石炮为 20 米内，火箭为 25 米内。
- **架设。** 重力抛石机就地建造，之后不能移动。火箭发射车要先收起（[挂车](../commands/limber.md)，5 秒）才能移动，[架设](../commands/unlimber.md)好才能射击。投石车和射石炮可以直接射击。
- **溅射。** 石弹会伤及落点 8 米内的所有人，包括你自己的部队（[战斗](combat.md#splash-and-friendly-fire)）。建筑被击中时，正在建造和修理它的人也会受伤。
- **希腊火**（重力抛石机的研究）会点燃 10 米内的建筑。
- **弹药**会用完；[补给车](../units/supply-wagon.md)可以补充。
- **保护好它们。** 攻城器械行动缓慢，近身时很脆弱。无人护卫的器械，轻骑兵和近战部队很快就能解决。

## 翻越和突破城墙 <!-- #getting-over-and-through-walls -->

- **[攻城塔](../units/siege-tower.md)：** 推到城墙边后，里面的部队可以[从塔上登墙](../commands/scale-siege-tower.md)，再从另一侧下来。
- **[工兵](../units/sapper.md)** 在城墙和建筑下埋设[炸药地雷](../buildings/explosive-mine.md)（在军械库研究）并引爆。敌方工兵可以[拆除炸药](../commands/defuse-mine.md)。
- **[间谍](../units/spy.md)** 可以点燃建筑（[纵火](../commands/arson.md)），也能[炸开城门](../commands/blow-open-gates.md)。
- **道路受阻：** 士兵被敌方城墙或建筑挡住、到不了目标时，会攻击挡路的城墙或建筑。弓箭手和火枪手会朝它射击。

## 防守 <!-- #defending -->

- **城墙**随城市而来。行会大厅的研究会把木栅栏变成石墙，再变成文艺复兴和帝国的城墙（[升级为加固城墙](../upgrades/stockade-to-unaligned-wall.md)、[升级为城垛墙](../upgrades/unaligned-wall-to-technological-wall.md)、[升级为壁垒](../upgrades/technological-wall-to-celestial-wall.md)）。
- **城门**让你的部队出去，把敌人挡在墙外。在它的面板上打开和关闭。
- **塔楼和要塞**有驻军时会射击（[驻军](buildings-and-construction.md#garrisons)）。建筑坚固度降到 10% 以下时，驻军会被赶出来，但不会受伤。
- **修理**城墙用农民（[修理城墙](../commands/repair-wall.md)），受到攻击时也可以修。

![重力抛石机和投石车轰击石墙，甲士在旁护卫](shot:mech-siege-trebuchet)

> **wkbai.** 原版和 wkbai 的墙顶都不能行走：攻城塔里的部队会直接落到墙后的地面上。
