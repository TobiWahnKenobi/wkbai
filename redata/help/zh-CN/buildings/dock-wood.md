---
title: 码头
order: 10
translation-of: 5dec0b20ba9e
---

# 码头

<!-- gen:icon -->
![码头](game:interface/icons/buildings/dock.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Dock Wood
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 200 木材 |
| 建造时间 | 20 秒 |
| 坚固度（结构完整度） | 600 |
| 修理费用 | 200 木材 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

码头建造船只：运送部队和物资的柯克船，以及各种战船（海盗船、火船、卡拉克帆船、加莱塞战船）。它还能开设海上或陆上补给线。

## 效果 <!-- #what-it-does -->

- **建造船只**（见下方列表；[船只](../mechanics/naval.md)）。
- **修理船只：** 受损的船在码头修复（[修理（在码头）](../commands/docking.md)）。
- **补给线：** 柯克船在码头之间运货，马车走陆路（[补给线](../mechanics/naval.md#supply-routes)）。
- **仅限没有AI将领的对局：** 只有没有 AI 参战时才提供码头（[码头](../mechanics/naval.md#docks-only-without-ai-generals)）。

## 防御 <!-- #defence -->

- **坚固度：** 600。
- **弱点：** 士兵几乎伤不了它（每击 0.1）。要靠攻城器械、工兵和火（[攻城](../mechanics/siege.md#structural-damage)）。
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
- **可训练：** [柯克船](../units/cog.md)、[火船](../units/fire-boat.md)、[海盗船](../units/arrow-boat.md)、[加莱塞战船](../units/bombard-boat.md)、[卡拉克帆船](../units/mangonel-boat.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [建立海上补给线](../commands/set-up-oversea-supply-route.md)
- [建立陆上补给线](../commands/set-up-overland-supply-route.md)
- [取消补给线](../commands/clear-supply-route.md)
<!-- /gen:commands -->

## 提示 <!-- #tips -->

- 只有带水域的地图才用得上。
- [建立海上补给线](../commands/set-up-oversea-supply-route.md)让柯克船从远方把物资运回家。
