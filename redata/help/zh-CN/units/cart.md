---
title: 马车
order: 10
translation-of: 8244ef2a7335
---

# 马车

<!-- gen:icon -->
![马车](game:interface/icons/characters/unaligned_cart.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Cart
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 50 食物、50 木材 |
| 生命值 | 400 |
| 护甲 | 5（正面 5、侧面 3.5、背面 0.5） |
| 近战攻击 | 15，每 2 秒一次 |
| 速度 | 5 |
| 视野 | 5（25 米） |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

马车用来运货：食物、木材和黄金合计最多 500，从村庄或码头运入你的库存，或送到接收货物的建筑。它有 400 点生命值，正面护甲 5，但每击 15 的伤害算不上真正的自卫。

## 训练 / 建造地点 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **训练地点：** [帝国城堡](../buildings/castle-celestial.md)、[帝国城堡主楼](../buildings/keep-celestial.md)、[帝国宫殿](../buildings/palace-celestial.md)、[庄园](../buildings/manor.md)、[异教城堡](../buildings/castle-pagan.md)、[异教城堡主楼](../buildings/keep-pagan.md)、[异教宫殿](../buildings/palace-pagan.md)、[文艺复兴城堡](../buildings/castle-tech.md)、[文艺复兴城堡主楼](../buildings/keep-tech.md)、[文艺复兴宫殿](../buildings/palace-tech.md)、[村庄](../buildings/village-wood.md)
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
- [审讯](../commands/interrogate.md)
- [上船](../commands/board-vessel.md)
- [补充弹药](../commands/resupply.md)
- [将村庄资源运入库存](../commands/transport-resources-from-village-to-global-stocks.md)
- [运送资源（马车，返回村庄）](../commands/cart-deliver-resources-to-deliverable-building-and-return-to-village.md)
- [运送资源（到建筑）](../commands/deliver-resources-to-deliverable-building.md)
- [护卫下一个选中的单位](../commands/guard.md)
- [逃跑](../commands/run-away.md)
- [移动](../commands/move.md)
<!-- /gen:commands -->

## 能力 <!-- #abilities -->

- **[将村庄资源运入库存](../commands/transport-resources-from-village-to-global-stocks.md)：** 右键点击村庄或码头。马车会等到那里至少有 50 货物，装车后运往村庄补给线的目的地，或最近的宫殿、仓库或村庄，然后返回。它会一直往返，直到你下达别的命令。
- **[运送资源（到建筑）](../commands/deliver-resources-to-deliverable-building.md)** 和 **[运送资源（马车，返回村庄）](../commands/cart-deliver-resources-to-deliverable-building-and-return-to-village.md)：** 把货物送到接收货物的建筑。
- **失去车夫。** 马车的生命值降到四分之一（100）时，车夫会被杀死。马车停下，货物还在，只剩 40 点生命值。凡是能[接管马车](../commands/take-cart.md)的士兵（弓箭手、火枪手、标枪手、蛮族战士、骑士等）都可以跳上去：马车连同货物归他的玩家所有，生命值全满。
- 它可以由[柯克船](cog.md)运载，占 3 名士兵的位置。

## 克制 <!-- #strong-against -->

- 无：它只管运输。

## 惧怕 <!-- #weak-against -->

- **掠袭者。** 骑兵、蛮族战士和标枪手很快就能杀死车夫；一支箭伤它 10 点。

## 提示 <!-- #tips -->

- 离庄园较远的村庄需要马车把货物运回来：守好两地之间的道路。
- 敌方马车失去车夫时，派弓箭手或骑兵去接管，连车带货一起拿下。
- 不要把马车单独留在前线附近。
