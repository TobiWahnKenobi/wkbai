---
title: 弓箭手
order: 10
translation-of: ece76fd146b8
---

# 弓箭手

<!-- gen:icon -->
![弓箭手](game:interface/icons/characters/unaligned_archer.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Archer
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 60 食物、20 木材 |
| 食物消耗 | 1 |
| 生命值 | 50 |
| 护甲 | 6（正面 2、侧面 1、背面 0） |
| 近战攻击 | 15，每 1.5 秒一次 |
| 远程攻击 | 15，每 3.2 秒一次，射程 70 米 |
| 速度 | 5.5 |
| 视野 | 14（70 米） |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

弓箭手是最基本的远程士兵：在[兵营](../buildings/barracks-stone.md)训练，费用 60 食物和 20 木材，不需要研究。他每 3.2 秒射出一支伤害 15 的箭，射程 70 米，但只有 50 点生命值，护甲正面 2、背面 0。

## 训练 / 建造地点 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **训练地点：** [兵营](../buildings/barracks-stone.md)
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
- [加入编队](../commands/join-formation.md)
- [停止](../commands/halt.md)
- [停止射击](../commands/hold-fire.md)
- [自由射击](../commands/fire-at-will.md)
- [坚守阵地（编队）](../commands/hold-ground.md)
- [游击骚扰](../commands/skirmish-mode.md)
- [进入黑暗传送门](../commands/enter-dark-portal.md)
- [审讯](../commands/interrogate.md)
- [补充弹药](../commands/resupply.md)
- [从攻城塔登墙](../commands/scale-siege-tower.md)
- [接管马车](../commands/take-cart.md)
- [射箭](../commands/fire-arrow.md)
- [吃腐肉](../commands/eat-carrion.md)
- [将士兵转为农民](../commands/military-unit-convert-to-peasant.md)
- [驻守](../commands/garrison.md)
- [上船](../commands/board-vessel.md)
- [列队](../commands/formation.md)
- [操练](../commands/train.md)
- [护卫下一个选中的单位](../commands/guard.md)
- [逃跑](../commands/run-away.md)
- [移动](../commands/move.md)
<!-- /gen:commands -->

## 能力 <!-- #abilities -->

- **[射箭](../commands/fire-arrow.md)：** 伤害 15，约每 3.2 秒一箭，射程 70 米。看不到目标时会越过城墙和山丘抛射，但准头较差。
- **弹药：** 6 支箭。弹药会自行恢复，约每秒 1 点；在[补给车](supply-wagon.md) 25 米内恢复更快（研究[后勤学](../upgrades/logistics.md)后为 50 米）。一支箭自行恢复约需 14 秒。
- **燃烧箭。** 研究[燃烧箭](../upgrades/flaming-arrow.md)后（在[行会大厅](../buildings/guildhall-stone.md)），弓箭手会自动用燃烧箭射击建筑、船只和炸药车。一支燃烧箭消耗两支箭的弹药。被击中的建筑可能起火，取决于它的防火能力；火势会蔓延到 25 米内的建筑。
- **[游击骚扰](../commands/skirmish-mode.md)：** 边射边退，与逼近的敌人保持 30 米距离。
- **[接管马车](../commands/take-cart.md)** 和 **[吃腐肉](../commands/eat-carrion.md)**（受伤的弓箭手可以吃羊肉）。

## 克制 <!-- #strong-against -->

下列伤害都是每击或每发的数值，不含研究、经验、高度和编队加成，即攻击力减去受击一侧的护甲（见[战斗](../mechanics/combat.md)）。

- **无甲部队。** 一箭对农民或标枪手造成 14 点伤害，对弓箭手或火枪手 13，对骑马女猎手 13。
- **火枪手：** 游戏判定弓箭手对火枪手的优势大于反过来的情况，而且弓箭手能越过掩体射击，火枪手不行。
- **从侧面或背后射击骑兵：** 射中骑士侧面 10，背面 14，正面只有 3。

## 惧怕 <!-- #weak-against -->

- **正面的护甲。** 骑士正面只受 3 点，[甲士](pikeman.md) 3 点，[帝国长枪兵](man-at-arms.md) 1 点。
- **一切有箭矢护甲的目标。** 攻城器械、神职人员、补给车、元素、贝希摩斯巨兽、亚巴顿和大天使只受四分之一的箭矢伤害：射在投石车正面等于零。
- **重骑兵。** 骑士两击就能杀死弓箭手（每击 27）；游戏判定各种重骑兵都擅长对付弓箭手。

## 提示 <!-- #tips -->

- 把弓箭手放在长矛兵或甲士身后，让他们越过前排射击。
- 瞄准侧面和背面；从正面射，有甲的部队几乎不痛不痒。
- 打持久战时，在他们附近放一辆补给车；6 支箭很快就用完了。
- 对付攻城器械要用火枪手或攻城器械，别用弓箭手。
