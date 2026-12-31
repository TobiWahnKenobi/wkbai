---
title: 村庄
order: 10
translation-of: 1cc0c5d39027
---

# 村庄

<!-- gen:icon -->
![村庄](game:interface/icons/buildings/village.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Village Wood
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 300 木材 |
| 建造时间 | 30 秒 |
| 坚固度（结构完整度） | 400 |
| 修理费用 | 300 木材 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

村庄是远离庄园的农民小聚落。它训练农民和马车，收存附近采集的物资，再用马车运回家。大多数其他建筑都需要先有村庄。

## 效果 <!-- #what-it-does -->

- **存放：** 在附近干活的农民把物资送到这里，不必走回家。物资存在村庄自己的仓库里。
- **马车：** 村庄建成时，最近的庄园会免费派来一辆[马车](../units/cart.md)。马车每趟最多把 500 份物资运进你的库存（[搬运与交付](../mechanics/resources.md#carrying-and-delivering)）。
- **训练**农民和马车。
- **损失：** 如果被摧毁时还存有物资，物资会变成资源袋留在地上，谁的农民都能捡。
- **补给线：** [建立陆上补给线](../commands/set-up-overland-supply-route.md)为马车设定路线。

## 防御 <!-- #defence -->

- **坚固度：** 400。
- **弱点：** 士兵几乎伤不了它（每击 0.1）。要靠攻城器械、工兵和火（[攻城](../mechanics/siege.md#structural-damage)）。
- **火灾：** 每支命中的燃烧箭有 15% 的几率将它点燃。若无人理会，火势会越来越大，直到把建筑烧毁，还可能蔓延到 25 米内的其他建筑。派农民去[灭火](../commands/extinguish.md)。
- **修理：** 农民可以[修理](../commands/repair.md)它，费用边修边付（[坚固度与修理](../mechanics/buildings-and-construction.md#strength-damage-and-repair)）。

## 建造者 <!-- #built-by -->

<!-- gen:trained -->
- **建造者：** [农民](../units/peasant.md)
- **来源：** 建造[帝国城堡](castle-celestial.md)、建造[异教城堡](castle-pagan.md)、建造[文艺复兴城堡](castle-tech.md)、建造[帝国城堡主楼](keep-celestial.md)、建造[异教城堡主楼](keep-pagan.md)、建造[文艺复兴城堡主楼](keep-tech.md)、建造[庄园](manor.md)、建造[帝国宫殿](palace-celestial.md)、建造[异教宫殿](palace-pagan.md)、建造[文艺复兴宫殿](palace-tech.md)
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- 除费用外没有其他要求。
<!-- /gen:needs -->

## 后续 <!-- #leads-to -->

<!-- gen:leads -->
- **可训练：** [农民](../units/peasant.md)、[马车](../units/cart.md)
- **建成后解锁：** [兵营](barracks-stone.md)、[教堂](church-stone.md)、[码头](dock-wood.md)、[行会大厅](guildhall-stone.md)、[五月柱](maypole.md)、[商店](shop-stone.md)、[马厩](stables.md)、[普通农场](standard-farm.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [建立陆上补给线](../commands/set-up-overland-supply-route.md)
- [取消补给线](../commands/clear-supply-route.md)
<!-- /gen:commands -->

## 提示 <!-- #tips -->

- 把村庄建在良田、树林或矿场旁边，省去走路的时间。
- 马车把村庄的物资运进你的库存：保护好道路。
- 别让离家很远的村庄存得太满：它一旦陷落，里面的东西就归敌人了。
- 解锁农场、兵营、马厩、教堂、五月柱、行会大厅、商店和码头。
