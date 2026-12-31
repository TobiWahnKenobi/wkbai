---
title: 锯木厂
order: 10
translation-of: ab7a6f89d118
---

# 锯木厂

<!-- gen:icon -->
![锯木厂](game:interface/icons/buildings/Sawmill.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Sawmill
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 300 木材、25 黄金 |
| 建造时间 | 50 秒 |
| 坚固度（结构完整度） | 400 |
| 修理费用 | 300 木材、25 黄金 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

锯木厂提高木材产量，并且和风车磨坊一样，让庄园升为文艺复兴城堡主楼。

## 效果 <!-- #what-it-does -->

- **木材翻倍。** 伐木的农民在送货途中从它 40 米内经过，所载木材翻倍；研究[高级锯木厂](../upgrades/advanced-sawmill.md)后为 ×2.5。选中它会显示这 40 米的范围。农民会先绕到锯木厂，这要花些时间，所以总采集量约增加四分之一（锯木厂离存放点 30 米时）。
- **文艺复兴城堡主楼：** 你建成的第一座风车磨坊或锯木厂，会让庄园升为文艺复兴城堡主楼。
- 建造它的农民完工后，会直接去砍最近的树。

## 防御 <!-- #defence -->

- **坚固度：** 400。
- **弱点：** 士兵几乎伤不了它（每击 0.1）。要靠攻城器械、工兵和火（[攻城](../mechanics/siege.md#structural-damage)）。
- **火灾：** 每支命中的燃烧箭有 15% 的几率将它点燃。若无人理会，火势会越来越大，直到把建筑烧毁，还可能蔓延到 25 米内的其他建筑。派农民去[灭火](../commands/extinguish.md)。
- **修理：** 农民可以[修理](../commands/repair.md)它，费用边修边付（[坚固度与修理](../mechanics/buildings-and-construction.md#strength-damage-and-repair)）。

## 建造者 <!-- #built-by -->

<!-- gen:trained -->
- **建造者：** [农民](../units/peasant.md)
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- 建造[行会大厅](guildhall-stone.md)
<!-- /gen:needs -->

## 后续 <!-- #leads-to -->

<!-- gen:leads -->
- **建成后解锁：** [天文台](observatory.md)、[要塞（研究）](../upgrades/fort-wood.md)、[重骑兵：锁子马铠](../upgrades/heavy-cavalry-mail-barding.md)、[重步兵：锁子甲](../upgrades/heavy-infantry-chainmail.md)、[重步兵：花纹焊接钢](../upgrades/heavy-infantry-pattern-welded-blade.md)、[马具](../upgrades/horse-harness.md)、[轻骑兵：锁子马铠](../upgrades/light-cavalry-mail-barding.md)、[轻骑兵：钢尖武器](../upgrades/light-cavalry-steel-tipped-weapon.md)、[轻步兵：硬化皮甲](../upgrades/light-infantry-hardened-leather-armour.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- 没有自己的命令。
<!-- /gen:commands -->

## 提示 <!-- #tips -->

- 想要更多木材，就在大学研究[高级锯木厂](../upgrades/advanced-sawmill.md)。
- 建在树林和伐木农民送货的地点之间。
