---
title: 仓库
order: 10
translation-of: b28e9ca4b5de
---

# 仓库

<!-- gen:icon -->
![仓库](game:interface/icons/buildings/warehousestone.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Warehouse Stone
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 200 木材 |
| 建造时间 | 20 秒 |
| 坚固度（结构完整度） | 800 |
| 修理费用 | 150 木材 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

仓库存放物资，训练商人和补给车。它需要行会大厅。

## 效果 <!-- #what-it-does -->

- **存放：** 农民和马车把物资送到这里，和庄园一样直接计入库存。在偏远的工作地点旁建一座仓库，可以少走许多路。
- **训练**商人和补给车。
- **损失：** 如果它被敌人摧毁，对方会夺走你的一部分库存，和庄园一样（[资源袋与损失](../mechanics/resources.md#sacks-and-losses)）。

## 防御 <!-- #defence -->

- **坚固度：** 800。
- **弱点：** 士兵几乎伤不了它（每击 0.1）。要靠攻城器械、工兵和火（[攻城](../mechanics/siege.md#structural-damage)）。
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
- **可训练：** [商人](../units/merchant.md)、[补给车](../units/supply-wagon.md)
- **可在此研究：** [后勤学](../upgrades/logistics.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- 没有自己的命令。
<!-- /gen:commands -->

## 提示 <!-- #tips -->

- 这里的补给车能为出征的军队提供口粮和弹药。
- 在这里研究[后勤学](../upgrades/logistics.md)。
- 从贸易站回来的商人可以在这里交货。
