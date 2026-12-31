---
title: 刺刀火枪手
order: 10
translation-of: a1362943de18
---

# 刺刀火枪手

<!-- gen:icon -->
![刺刀火枪手](game:interface/icons/characters/tech_gunner.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Gunner Bayonet
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 100 食物、15 黄金 |
| 食物消耗 | 1 |
| 生命值 | 80 |
| 护甲 | 6（正面 10、侧面 5、背面 2） |
| 近战攻击 | 35，每 3 秒一次 |
| 对建筑的伤害 | 1 每发 |
| 速度 | 4.5 |
| 视野 | 14（70 米） |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

研究[刺刀](../upgrades/upgrade-to-bayonet.md)后（在[抄写室](../buildings/scriptorium.md)或[大学](../buildings/university.md)，180 秒），每名[火枪手](gunner.md)都会变成刺刀火枪手。他射击与火枪手一样，但生命值是 80 而非 50，正面护甲 5。装上刺刀后，他就成了重步兵：不能射击，但能近战，每 3 秒一击，伤害 35，正面护甲 10。

## 训练 / 建造地点 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **训练地点：** [兵营](../buildings/barracks-stone.md)
- **来源：** [火枪手](gunner.md)、[刺刀](../upgrades/upgrade-to-bayonet.md)
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- [刺刀](../upgrades/upgrade-to-bayonet.md)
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
- [自由攻击](../commands/aggression.md)
- [坚守阵地](../commands/passivity.md)
- [进入黑暗传送门](../commands/enter-dark-portal.md)
- [审讯](../commands/interrogate.md)
- [攻击](../commands/attack.md)
- [驻守](../commands/garrison.md)
- [将士兵转为农民](../commands/military-unit-convert-to-peasant.md)
- [上船](../commands/board-vessel.md)
- [列队](../commands/formation.md)
- [卸下刺刀](../commands/convert-to-gunner.md)
- [操练](../commands/train.md)
- [从攻城塔登墙](../commands/scale-siege-tower.md)
- [补充弹药](../commands/resupply.md)
- [护卫下一个选中的单位](../commands/guard.md)
- [逃跑](../commands/run-away.md)
- [移动](../commands/move.md)
- [停止射击](../commands/hold-fire.md)
- [自由射击](../commands/fire-at-will.md)
- [坚守阵地（编队）](../commands/hold-ground.md)
- [游击骚扰](../commands/skirmish-mode.md)
- [开火（子弹）](../commands/fire-bullet.md)
- [装上刺刀](../commands/convert-to-bayonet.md)
<!-- /gen:commands -->

## 能力 <!-- #abilities -->

- **火枪（未装刺刀）：** [开火（子弹）](../commands/fire-bullet.md)，伤害 20，约每 4 秒一发，射程 70 米，16 发弹药，需要视线畅通。子弹穿透箭矢护甲。
- **[装上刺刀](../commands/convert-to-bayonet.md)：** 此后他作为重步兵作战，不能再开火。
- **[卸下刺刀](../commands/convert-to-gunner.md)：** 取下刺刀，恢复射击。
- 每次切换所需的时间，与士兵的装填动作一样长。

## 克制 <!-- #strong-against -->

下列伤害都是每击或每发的数值，不含研究、经验、高度和编队加成，即攻击力减去受击一侧的护甲（见[战斗](../mechanics/combat.md)）。

- **重骑兵（装上刺刀时）。** 对骑士正面每击 23，而骑士只能还他 19。游戏判定他擅长对付重骑兵；重骑兵从正面攻击列阵的他，打出一击后就会脱离。
- **攻城器械和神职人员（用火枪时）：** 与普通火枪手一样，每发子弹 15 点，而箭矢毫无作用。

## 惧怕 <!-- #weak-against -->

- **投射物（装上刺刀时）。** 他再也无法还击；游戏判定弓箭手和骑马弓手擅长对付他。
- **轻骑兵：** 标枪手和骑马弓手会与他保持距离。
- **长时间近战中的真正重步兵：** [甲士](pikeman.md)每击伤他 25 点。

## 提示 <!-- #tips -->

- 敌人逼近时先射击，骑兵冲到近前就装上刺刀，别让火枪手被白白踩倒。
- 骑兵走后再卸下刺刀：火枪手的子弹比刀刃更有价值。
