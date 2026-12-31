---
title: 攻城锤
order: 10
translation-of: 85e87f687029
---

# 攻城锤

<!-- gen:icon -->
![攻城锤](game:interface/icons/characters/unaligned_battering_ram.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Battering Ram
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 200 木材 |
| 建造时间 | 40 秒 |
| 食物消耗 | 2 |
| 生命值 | 150 |
| 护甲 | 5（正面 15、侧面 15、背面 15） |
| 近战攻击 | 15，每 2 秒一次 |
| 对建筑的伤害 | 40 每击 |
| 速度 | 3.5 |
| 视野 | 2（10 米） |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

攻城锤用来撞破城门和城墙。由[工兵](sapper.md)就地建造，费用 200 木材，不需要操作人员。它有 150 点生命值，各面护甲 15，还有箭矢护甲；每 2 秒一击，对建筑伤害 40，最远可隔 10 米攻击。它行动缓慢（速度 3.5），爬不上超过 30° 的坡。

## 训练 / 建造地点 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **建造者：** [工兵](sapper.md)（该器械像建筑一样就地组装，完成后即可开动）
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
- [进入黑暗传送门](../commands/enter-dark-portal.md)
- [审讯](../commands/interrogate.md)
- [攻击](../commands/attack.md)
- [上船](../commands/board-vessel.md)
- [补充弹药](../commands/resupply.md)
- [护卫下一个选中的单位](../commands/guard.md)
- [逃跑](../commands/run-away.md)
- [移动](../commands/move.md)
<!-- /gen:commands -->

## 能力 <!-- #abilities -->

- **撞击：** 每击 40 点建筑伤害。对士兵只有 15 点。
- **箭矢护甲：** 箭矢和标枪只剩四分之一伤害，再扣掉 15 点护甲就等于零。
- 它可以由[柯克船](cog.md)运载，占 5 名士兵的位置。

## 克制 <!-- #strong-against -->

- **城门、城墙和建筑。** 这就是它唯一的用途。
- **弓箭手和标枪手：** 完全伤不了它。

## 惧怕 <!-- #weak-against -->

下列伤害都是每击或每发的数值，不含研究、经验、高度和编队加成，即攻击力减去受击一侧的护甲（见[战斗](../mechanics/combat.md)）。

- **一切能靠近它的士兵。** 骑士每击 14，[甲士](pikeman.md) 20，[帝国长枪兵](man-at-arms.md) 23，而它只有 150 点生命值。游戏判定所有士兵都擅长对付它。
- **火枪手**（每发 5）和攻城器械。

## 提示 <!-- #tips -->

- 派兵护送：它遇上士兵无法自保。
- 先把城墙上的弓箭手射下来；他们伤不了攻城锤，却会伤到护送的部队。
- 对付攻城锤，只管派近战部队出城：就连民兵也能把它磨垮。
