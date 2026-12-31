---
title: 行会大厅
order: 10
translation-of: f769ea00f5da
---

# 行会大厅

<!-- gen:icon -->
![行会大厅](game:interface/icons/buildings/guildhallstone.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Guildhall Stone
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 200 木材 |
| 建造时间 | 20 秒 |
| 坚固度（结构完整度） | 600 |
| 修理费用 | 300 木材 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

行会大厅是城镇钻研技艺的地方。它研究农业改良、木制要塞、燃烧箭和城墙升级，并解锁铁匠铺、仓库、风车磨坊和锯木厂。

## 效果 <!-- #what-it-does -->

- **研究：** 农业（每个耕种的农民供养更多）、要塞、燃烧箭和三种城墙升级（见下方列表）。
- **解锁**铁匠铺、仓库、风车磨坊和锯木厂。

## 防御 <!-- #defence -->

- **坚固度：** 600。
- **弱点：** 士兵几乎伤不了它（每击 0.1）。要靠攻城器械、工兵和火（[攻城](../mechanics/siege.md#structural-damage)）。
- **火灾：** 每支命中的燃烧箭有 2.5% 的几率将它点燃。若无人理会，火势会越来越大，直到把建筑烧毁，还可能蔓延到 25 米内的其他建筑。派农民去[灭火](../commands/extinguish.md)。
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
- **可在此研究：** [马具](../upgrades/horse-harness.md)、[重犁](../upgrades/heavy-plough.md)、[轮作](../upgrades/crop-rotation.md)、[要塞（研究）](../upgrades/fort-wood.md)、[燃烧箭](../upgrades/flaming-arrow.md)、[升级为加固城墙](../upgrades/stockade-to-unaligned-wall.md)、[升级为城垛墙](../upgrades/unaligned-wall-to-technological-wall.md)、[升级为壁垒](../upgrades/technological-wall-to-celestial-wall.md)
- **建成后解锁：** [铁匠铺](blacksmith.md)、[锯木厂](sawmill.md)、[仓库](warehouse-stone.md)、[风车磨坊](windmill.md)、[升级为加固城墙](../upgrades/stockade-to-unaligned-wall.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- 没有自己的命令。
<!-- /gen:commands -->

## 提示 <!-- #tips -->

- 尽早建造：后来的经济建筑几乎都需要它。
- 城墙研究有先后顺序：先[升级为加固城墙](../upgrades/stockade-to-unaligned-wall.md)，再[升级为城垛墙](../upgrades/unaligned-wall-to-technological-wall.md)，最后[升级为壁垒](../upgrades/technological-wall-to-celestial-wall.md)。
