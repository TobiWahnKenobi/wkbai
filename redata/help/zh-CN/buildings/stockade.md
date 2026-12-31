---
title: 木栅栏
order: 10
translation-of: e7ef95f71f2a
---

# 木栅栏

<!-- gen:icon -->
![木栅栏](game:interface/icons/buildings/Stockade.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Stockade
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 30 木材 |
| 建造时间 | 5 秒 |
| 坚固度（结构完整度） | 100 |
| 修理费用 | 30 木材 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

木栅栏是最初的城墙：一道木围墙，便宜（30 木材），建得快，但不结实（坚固度 100）。研究[升级为加固城墙](../upgrades/stockade-to-unaligned-wall.md)后，你就改建石墙了。

## 效果 <!-- #what-it-does -->

- **随城市扩展。** 每座新的城市建筑都会把木栅栏向外推，绕过自己（[放置建筑](../mechanics/buildings-and-construction.md#placing-a-building)）。
- **挡住去路：** 敌人只能破墙而入，或者从城门进来。
- 研究[升级为加固城墙](../upgrades/stockade-to-unaligned-wall.md)后**变成石墙**。

## 防御 <!-- #defence -->

- **坚固度：** 100。
- **弱点：** 士兵几乎伤不了它（每击 0.1）。要靠攻城器械、工兵和火（[攻城](../mechanics/siege.md#structural-damage)）。
- **火灾：** 每支命中的燃烧箭有 30% 的几率将它点燃。若无人理会，火势会越来越大，直到把建筑烧毁，还可能蔓延到 25 米内的其他建筑。派农民去[灭火](../commands/extinguish.md)。
- **修理：** 农民可以[修理](../commands/repair.md)它，费用边修边付（[坚固度与修理](../mechanics/buildings-and-construction.md#strength-damage-and-repair)）。

## 建造者 <!-- #built-by -->

<!-- gen:trained -->
- **建造者：** [农民](../units/peasant.md)
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- 除费用外没有其他要求。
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

- 按住右键拖动，铺出一条直线；拖离这条线就能转角（[铺设城墙](../controls/building-placement.md#laying-a-wall)）。
- 在墙上留一座[木栅栏大门](stockade-gatehouse-closed.md)，好让自己的单位通过。
- 它容易着火：赶在敌人有燃烧箭之前研究石墙。
