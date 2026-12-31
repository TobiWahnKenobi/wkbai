---
title: 酒馆
order: 10
translation-of: e369d7f7075f
---

# 酒馆

<!-- gen:icon -->
![酒馆](game:interface/icons/buildings/tavern.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Tavern Wood
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 300 木材 |
| 建造时间 | 20 秒 |
| 坚固度（结构完整度） | 200 |
| 修理费用 | 300 木材 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

酒馆招募雇佣兵（只花黄金，不消耗食物）和间谍。它需要商店。

## 效果 <!-- #what-it-does -->

- **招募**雇佣兵和间谍（见下方列表）。雇佣兵不吃食物。
- **外交：** 只要拥有酒馆，你就能打开“全局外交”窗口，查看所有玩家之间的关系（[外交](../mechanics/diplomacy.md#the-windows)）。

## 防御 <!-- #defence -->

- **坚固度：** 200。
- **弱点：** 士兵几乎伤不了它（每击 0.1）。要靠攻城器械、工兵和火（[攻城](../mechanics/siege.md#structural-damage)）。
- **火灾：** 每支命中的燃烧箭有 15% 的几率将它点燃。若无人理会，火势会越来越大，直到把建筑烧毁，还可能蔓延到 25 米内的其他建筑。派农民去[灭火](../commands/extinguish.md)。
- **修理：** 农民可以[修理](../commands/repair.md)它，费用边修边付（[坚固度与修理](../mechanics/buildings-and-construction.md#strength-damage-and-repair)）。

## 建造者 <!-- #built-by -->

<!-- gen:trained -->
- **建造者：** [农民](../units/peasant.md)
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- 建造[商店](shop-stone.md)
<!-- /gen:needs -->

## 后续 <!-- #leads-to -->

<!-- gen:leads -->
- **可训练：** [雇佣兵](../units/mercenary.md)、[间谍](../units/spy.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [定位：间谍](../commands/spy-locator.md)
<!-- /gen:commands -->

## 提示 <!-- #tips -->

- 农场养不起更多士兵时，就招募雇佣兵。
