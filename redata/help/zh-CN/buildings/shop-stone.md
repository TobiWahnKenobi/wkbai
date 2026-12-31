---
title: 商店
order: 10
translation-of: a5531b0b04ec
---

# 商店

<!-- gen:icon -->
![商店](game:interface/icons/buildings/shops.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Shop Stone
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 100 木材 |
| 建造时间 | 20 秒 |
| 坚固度（结构完整度） | 300 |
| 修理费用 | 100 木材 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

商店把物资换成黄金。农民和商人都可以去那里交易。

## 效果 <!-- #what-it-does -->

- **一名店主。** 同一时间只有一个农民在那里交易（[在商店交易](../commands/shop.md)）；再派去的人会去找空闲的商店。
- **材料换黄金。** 每次交易从库存中取走 1 份材料，换得 0.28 黄金（[黄金](../mechanics/resources.md#gold)）。由[商人](../units/merchant.md)当店主，收入再多一半。
- **银行。** 店主途经的路线 60 米内有[银行](bank.md)时，所得黄金为 1.5 倍。选中商店会显示你的银行。
- 材料用完，交易就停止。

## 防御 <!-- #defence -->

- **坚固度：** 300。
- **弱点：** 士兵几乎伤不了它（每击 0.1）。要靠攻城器械、工兵和火（[攻城](../mechanics/siege.md#structural-damage)）。
- **火灾：** 每支命中的燃烧箭有 5% 的几率将它点燃。若无人理会，火势会越来越大，直到把建筑烧毁，还可能蔓延到 25 米内的其他建筑。派农民去[灭火](../commands/extinguish.md)。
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
- **建成后解锁：** [酒馆](tavern-wood.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [暂停商店交易](../commands/pause-shopping.md)
- [恢复商店交易](../commands/continue-shopping.md)
<!-- /gen:commands -->

## 提示 <!-- #tips -->

- 需要留着材料时，用[暂停商店交易](../commands/pause-shopping.md)和[恢复商店交易](../commands/continue-shopping.md)来停止和重新开始交易。
- 围着一座银行建几家商店。
- 商店解锁酒馆。
