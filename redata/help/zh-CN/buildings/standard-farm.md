---
title: 普通农场
order: 10
translation-of: 4dd7492659b8
---

# 普通农场

<!-- gen:icon -->
![普通农场](game:interface/icons/buildings/farms.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Standard Farm
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 50 木材 |
| 建造时间 | 15 秒 |
| 坚固度（结构完整度） | 100 |
| 修理费用 | 50 木材 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

农场是食物的来源。农民在田里耕种；每个士兵都要吃饭，所以耕种的农民有多少，决定了你能养多大的军队。肥沃的土地产量高，贫瘠的土地产量低。

## 效果 <!-- #what-it-does -->

- **一个农民。** 一座农场同时只能由一个农民耕种；第二个会去最近的空闲农场。
- **土地决定产量。** 建在肥沃的土地上，它就是肥沃农场（每锄一次 1.5 食物）；建在贫瘠的土地上，就是贫瘠农场（0.5）（[农场与土地](../mechanics/resources.md#farms-and-the-ground)）。
- **食物供养。** 每个耕种的农民可供养军队 4 点维持消耗，完成农业研究后更多（[食物供养](../mechanics/population-and-food.md#the-food-support)）。
- **磨坊。** 农民回家的路 40 米内有[风车磨坊](windmill.md)时，所载食物翻倍。选中农场会显示风车磨坊的作用范围。
- **箭矢可以飞越**：农场挡不住投射物。

## 防御 <!-- #defence -->

- **坚固度：** 100。农田容易烧毁，也容易重建。
- **弱点：** 士兵几乎伤不了它（每击 0.1）。要靠攻城器械、工兵和火（[攻城](../mechanics/siege.md#structural-damage)）。
- **火灾：** 每支命中的燃烧箭有 20% 的几率将它点燃。若无人理会，火势会越来越大，直到把建筑烧毁，还可能蔓延到 25 米内的其他建筑。派农民去[灭火](../commands/extinguish.md)。
- **修理：** 农民可以[修理](../commands/repair.md)它，费用边修边付（[坚固度与修理](../mechanics/buildings-and-construction.md#strength-damage-and-repair)）。

## 建造者 <!-- #built-by -->

<!-- gen:trained -->
- **建造者：** [农民](../units/peasant.md)
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- 建造[村庄](village-wood.md)
<!-- /gen:needs -->

## 后续 <!-- #leads-to -->

<!-- gen:leads -->
- 没有新内容：不训练单位，也不提供研究。
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- 没有自己的命令。
<!-- /gen:commands -->

## 提示 <!-- #tips -->

- 留意食物消耗：如果新单位会让食物入不敷出，游戏会拒绝训练或发出警告。
- 行会大厅的农业研究（[重犁](../upgrades/heavy-plough.md)、[马具](../upgrades/horse-harness.md)、[轮作](../upgrades/crop-rotation.md)）让每个农民供养更多。
