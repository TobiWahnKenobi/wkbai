---
title: 炸药车
order: 10
translation-of: d9694f37b101
---

# 炸药车

<!-- gen:icon -->
![炸药车](game:interface/icons/characters/Tech_Explosive_Cart.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Explosive Cart
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 200 食物、50 黄金 |
| 食物消耗 | 3 |
| 生命值 | 200 |
| 护甲 | 5（正面 5、侧面 3.75、背面 0.5） |
| 近战攻击 | 10，每 2 秒一次 |
| 速度 | 5 |
| 视野 | 7（35 米） |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

炸药车是一枚会走的炸弹：把它开到目标旁边，然后[引爆](../commands/trigger-explosives.md)。在[军械库](../buildings/armoury-stone.md)制造，费用 200 食物和 50 黄金，需要[天文台](../buildings/observatory.md)。它有 200 点生命值和箭矢护甲，但不能攻击。

## 训练 / 建造地点 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **训练地点：** [军械库](../buildings/armoury-stone.md)
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- 建造[天文台](../buildings/observatory.md)
<!-- /gen:needs -->

## 后续 <!-- #leads-to -->

<!-- gen:leads -->
- 无：不解锁任何建筑、单位或研究。
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [引爆](../commands/trigger-explosives.md)
- [上船](../commands/board-vessel.md)
- [补充弹药](../commands/resupply.md)
- [护卫下一个选中的单位](../commands/guard.md)
- [逃跑](../commands/run-away.md)
- [移动](../commands/move.md)
<!-- /gen:commands -->

## 能力 <!-- #abilities -->

- **[引爆](../commands/trigger-explosives.md)：** 点燃 30 秒的引信，法力条显示倒计时。引信燃烧期间，炸药车的速度从 5 提高到 8。随后它爆炸，就此消失。
- **爆炸** 波及 30 米内的所有单位和建筑，包括你自己的，无视任何护甲：紧挨着它的最多失去 480 点生命值和 300 点坚固度，越远越少，到 30 米处为零。选中它时显示的圆圈只有 20 米。
- **燃烧箭：** 弓箭手或火船的燃烧箭有三分之二的几率让它当场爆炸，不管引信点没点燃。
- **在船上：** 如果它在[柯克船](cog.md)上爆炸，柯克船也会被毁。
- **箭矢护甲：** 箭矢和标枪只剩四分之一伤害。

## 克制 <!-- #strong-against -->

- **城门、城墙和建筑：** 爆炸中心 300 点建筑伤害。
- **密集的编队：** 爆炸中心 480 点伤害，除了最庞大的怪物，什么都活不下来。

## 惧怕 <!-- #weak-against -->

下列伤害都是每击或每发的数值，不含研究、经验、高度和编队加成，即攻击力减去受击一侧的护甲（见[战斗](../mechanics/combat.md)）。

- **半路被截。** 骑士每击 24，它又无法还手。
- **燃烧箭：** 可能让它在你自己的部队中间爆炸。

## 提示 <!-- #tips -->

- 在它到达目标前约 30 秒点燃引信，并让自己的部队离它 30 米以上。
- 用它炸城门和密集的编队。
- 让它远离有燃烧箭的敌方弓箭手。
