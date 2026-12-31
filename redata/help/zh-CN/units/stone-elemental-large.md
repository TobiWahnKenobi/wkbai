---
title: 石元素
order: 10
translation-of: 891e3292511f
---

# 石元素

<!-- gen:facts -->
```facts
blueprint: Stone Elemental Large
cost: none
```

<!-- facts:static -->
| | |
|---|---|
| 生命值 | 500 |
| 近战攻击 | 100，每 2 秒一次 |
| 对建筑的伤害 | 20 每击 |
| 速度 | 2 |
| 视野 | 5（25 米） |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

石元素是由[大德鲁伊](arch-druid.md)从石矿中唤醒的岩石巨人，需要先建成[秘术院](../buildings/arcanum.md)。体型最大时，它的生命值是 500，每击 100，四面护甲都是 30，但只能以速度 2 缓缓爬行。它是恶魔：不吃粮食，也无法治疗。

## 能力 <!-- #abilities -->

- **[唤醒石元素](../commands/awaken-stone-elemental.md)：** 大德鲁伊站在石矿旁，消耗与矿中石料等量的法力（10 到 200）。石矿随之耗尽。石元素的大小等于石料除以 200（至少五分之一）：小石矿唤醒的石元素也小，生命值更少，攻击更弱，但稍快一些。
- **受伤就会缩小：** 生命值在 200 或以上时，每次受伤都会让它变得更小、更弱，也更快。
- **持续时间：** 直到它被杀死，或唤醒它的大德鲁伊死亡；之后它会碎成可以开采的小石矿（每个 10 石料）。
- 它活着时，唤醒它的大德鲁伊法力恢复减慢三分之一；它死后恢复正常。
- 箭矢对它只有四分之一的伤害，它还能涉水而行。

## 克制 <!-- #strong-against -->

- **几乎一切近战单位。** 面对 30 点护甲，[骑士](knight.md)和[长矛兵](spearman.md)完全无法造成伤害，[甲士](pikeman.md)是 5。它打骑士每击 88。
- **投射物：** 箭矢和子弹造成 1 点伤害或毫无伤害；[投石车](mangonel.md)的石弹是 1。
- **建筑：** 它的攻击能砸毁城墙和塔楼。

## 惧怕 <!-- #weak-against -->

- **驱魔：** [教士](priest.md)会对它造成 100 点伤害。
- **火箭**（无视护甲）和[重力抛石机](trebuchet.md)的石弹（45）。
- **最重的攻击：** [大天使](michael.md) 45，[帝国战象](war-elephant.md) 20；受过祝福或升级的重步兵也能打穿它的护甲。
- **速度：** 只有 2，谁都能从它身边走开。

## 训练 / 建造地点 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **来源：** [唤醒石元素](../commands/awaken-stone-elemental.md)
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- 无其他条件：没有建筑训练它。
<!-- /gen:needs -->

## 后续 <!-- #leads-to -->

<!-- gen:leads -->
- 无：不解锁任何建筑、单位或研究。
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [停止](../commands/halt.md)
- [审讯](../commands/interrogate.md)
- [进入黑暗传送门](../commands/enter-dark-portal.md)
- [攻击](../commands/attack.md)
- [护卫下一个选中的单位](../commands/guard.md)
- [逃跑](../commands/run-away.md)
- [移动](../commands/move.md)
<!-- /gen:commands -->

## 提示 <!-- #tips -->

- 它走得极慢：要在敌人会过来交战的地方唤醒它，或在你想推倒的城墙旁边。
- 找最大的石矿：完整体型的石元素要坚韧得多。
- 保护好大德鲁伊：他一死，石元素就会崩碎。
