---
title: 火枪手
order: 10
translation-of: 45b44ca213fc
---

# 火枪手

<!-- gen:icon -->
![火枪手](game:interface/icons/characters/tech_gunner.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Gunner
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 100 食物、15 黄金 |
| 食物消耗 | 1 |
| 生命值 | 50 |
| 护甲 | 6（正面 2、侧面 1、背面 0） |
| 近战攻击 | 15，每 2 秒一次 |
| 远程攻击 | 20，每 4.2 秒一次，射程 70 米 |
| 对建筑的伤害 | 1 每发 |
| 速度 | 5.5 |
| 视野 | 14（70 米） |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

火枪手用火枪射击，伤害 20，约每 4 秒一发，射程 70 米。在[兵营](../buildings/barracks-stone.md)训练，费用 100 食物和 15 黄金，需要[射石炮（研究）](../upgrades/gunpowder.md)、[火药](../upgrades/celestial-gunpowder.md)或[大学](../buildings/university.md)。一旦走上纯粹的路线（大天使雕像或柳条人），就不再提供。他有 50 点生命值，正面护甲 2。

## 训练 / 建造地点 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **训练地点：** [兵营](../buildings/barracks-stone.md)
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- [射石炮（研究）](../upgrades/gunpowder.md)或[火药](../upgrades/celestial-gunpowder.md)或建造[大学](../buildings/university.md)
- 纯粹路线不可用：建造[大天使雕像](../buildings/michael-statue.md)或[柳条人](../buildings/wickerman.md)后按钮消失。
<!-- /gen:needs -->

## 后续 <!-- #leads-to -->

<!-- gen:leads -->
- 无：不解锁任何建筑、单位或研究。
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [占领](../commands/capture.md)
- [加入编队](../commands/join-formation.md)
- [停止](../commands/halt.md)
- [停止射击](../commands/hold-fire.md)
- [自由射击](../commands/fire-at-will.md)
- [坚守阵地（编队）](../commands/hold-ground.md)
- [游击骚扰](../commands/skirmish-mode.md)
- [接管马车](../commands/take-cart.md)
- [进入黑暗传送门](../commands/enter-dark-portal.md)
- [审讯](../commands/interrogate.md)
- [开火（子弹）](../commands/fire-bullet.md)
- [将士兵转为农民](../commands/military-unit-convert-to-peasant.md)
- [驻守](../commands/garrison.md)
- [上船](../commands/board-vessel.md)
- [列队](../commands/formation.md)
- [操练](../commands/train.md)
- [从攻城塔登墙](../commands/scale-siege-tower.md)
- [补充弹药](../commands/resupply.md)
- [护卫下一个选中的单位](../commands/guard.md)
- [逃跑](../commands/run-away.md)
- [移动](../commands/move.md)
<!-- /gen:commands -->

## 能力 <!-- #abilities -->

- **[开火（子弹）](../commands/fire-bullet.md)：** 伤害 20，每 3.4–5 秒一发，射程 70 米。需要视线畅通：他不会隔着城墙或山丘开火。
- **子弹穿透箭矢护甲。** 不怕箭矢的攻城器械、神职人员和怪物，都要承受子弹的全部伤害。
- **弹药：** 16 发。弹药会自行恢复，约每秒 1 点；在[补给车](supply-wagon.md) 25 米内恢复更快（研究[后勤学](../upgrades/logistics.md)后为 50 米）。
- **[游击骚扰](../commands/skirmish-mode.md)：** 后退，与逼近的敌人保持 40 米距离。
- **[接管马车](../commands/take-cart.md)。**
- 研究[刺刀](../upgrades/upgrade-to-bayonet.md)后，每名火枪手都会变成[刺刀火枪手](gunner-bayonet.md)。

## 克制 <!-- #strong-against -->

下列伤害都是每击或每发的数值，不含研究、经验、高度和编队加成，即攻击力减去受击一侧的护甲（见[战斗](../mechanics/combat.md)）。

- **攻城器械和神职人员。** 每发子弹对投石车、射石炮或主教造成 15 点，而箭矢对他们毫无作用。
- **轻装部队：** 对弓箭手 18，对农民或标枪手 19。
- **有甲目标，比箭矢有效：** 对骑士或[甲士](pikeman.md)正面 8 点，箭矢只有 3 点。

## 惧怕 <!-- #weak-against -->

- **弓箭手：** 游戏判定弓箭手对火枪手的优势大于反过来的情况，而且弓箭手能越过掩体射击，火枪手却需要视线畅通。
- **重骑兵。** 骑士每击 27：两击毙命。游戏判定重骑兵擅长对付所有远程部队。
- **最厚的护甲：** 对[太阳战士](pagan-pikeman.md) 2 点，对[贝希摩斯巨兽](behemoth.md)或[亚巴顿](abaddon.md) 1 点。

## 提示 <!-- #tips -->

- 火枪手很脆弱（50 点生命值）：让他们待在战线后方。
- 用他们对付箭矢伤不了的目标：攻城器械、神职人员和有箭矢护甲的怪物。
- 给他们开阔的地形；躲在树篱或山脊后面，他们不会开火。
