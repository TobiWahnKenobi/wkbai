---
title: 火箭发射车
order: 10
translation-of: a64f5d62baec
---

# 火箭发射车

<!-- gen:icon -->
![火箭发射车](game:interface/icons/characters/tech_missile_launcher.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Rocket Launcher
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 500 木材、500 黄金 |
| 建造时间 | 80 秒 |
| 食物消耗 | 2 |
| 生命值 | 400 |
| 护甲 | 5（正面 5、侧面 5、背面 5） |
| 近战攻击 | 20，每 6 秒一次 |
| 视野 | 16（80 米） |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

火箭发射车发射的火箭无视护甲。研究[火箭术](../upgrades/rocketry.md)后，由[工兵](sapper.md)花 80 秒建造，费用为 500 木材和 500 黄金。它的生命值是 400，护甲 5，造好时处于挂车状态：必须架设才能开火，架设后无法移动。

## 能力 <!-- #abilities -->

- **[发射火箭](../commands/fire-rocket.md)：** 射程从 25 米到 200 米。火箭对落点 10 米内的一切造成 150 点伤害，削减 250 点坚固度；对 30 米内的一切造成 60 点伤害，削减 80 点坚固度。直接命中的单位或建筑再受 150 和 250。护甲、研究和防箭能力都不起作用，己方和盟友的单位也会受伤。
- **弹药：** 满法力条可发射一枚火箭；法力条约 38 秒充满，在[补给车](supply-wagon.md)附近更快。
- **[挂车](../commands/limber.md)**（5 秒）：收起来，以速度 3 移动；**[架设](../commands/unlimber.md)** 则重新展开。挂车状态下不能开火。
- 架设后，箭矢对它只有四分之一的伤害。

## 克制 <!-- #strong-against -->

- **密集的编队：** 一枚火箭就能打垮一整队人。
- **重甲目标：** [大天使](michael.md)、巨型单位、战象和[亡灵军团](undead-legion.md)都要承受全部伤害。
- **建筑：** 直接命中的建筑损失 580 点坚固度。

## 惧怕 <!-- #weak-against -->

- **骑兵：** [骑士](knight.md)每击 24，而它打不到 25 米以内的目标，架设后也跑不了。
- **射速慢：** 每 38 秒才有一枚火箭。
- 目标附近的**己方部队**。

## 训练 / 建造地点 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **建造者：** [工兵](sapper.md)（该器械像建筑一样就地组装，完成后即可开动）
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- [火箭术](../upgrades/rocketry.md)
<!-- /gen:needs -->

## 后续 <!-- #leads-to -->

<!-- gen:leads -->
- 无：不解锁任何建筑、单位或研究。
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [占领](../commands/capture.md)
- [审讯](../commands/interrogate.md)
- [挂车](../commands/limber.md)
- [停止射击](../commands/hold-fire.md)
- [自由射击](../commands/fire-at-will.md)
- [发射火箭](../commands/fire-rocket.md)
- [停止](../commands/halt.md)
- [补充弹药](../commands/resupply.md)
- [护卫下一个选中的单位](../commands/guard.md)
- [架设](../commands/unlimber.md)
- [逃跑](../commands/run-away.md)
- [移动](../commands/move.md)
<!-- /gen:commands -->

## 提示 <!-- #tips -->

- 移动时[挂车](../commands/limber.md)，射击时[架设](../commands/unlimber.md)；事先想好它要停在哪里。
- 趁己方部队还没接敌，先向敌方编队开火，千万别往混战里打。
- 严密保护它：一旦架设，它就逃不掉了。
