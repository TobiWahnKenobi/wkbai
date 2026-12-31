---
title: 铁匠铺
order: 10
translation-of: f6dd90177e1f
---

# 铁匠铺

<!-- gen:icon -->
![铁匠铺](game:interface/icons/buildings/Blacksmith.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Blacksmith
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 200 木材、50 黄金 |
| 建造时间 | 60 秒 |
| 坚固度（结构完整度） | 500 |
| 修理费用 | 300 木材、100 黄金 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

铁匠铺为各类士兵研究更好的武器和护甲：重步兵、轻步兵、重骑兵和轻骑兵。每条线有三级；第二级需要主城达到第二级（城堡主楼），第三级需要主城达到第三级（城堡）。

## 效果 <!-- #what-it-does -->

- **研究：** 重步兵、轻步兵、重骑兵、轻骑兵的武器和护甲各有三级（见下方列表）。后面的级别要等你有了城堡主楼和城堡。
- **塔楼也受益：** 轻步兵的武器研究同样提高庄园、要塞、瞭望塔和城墙塔楼的箭矢伤害。

## 防御 <!-- #defence -->

- **坚固度：** 500。
- **弱点：** 士兵几乎伤不了它（每击 0.1）。要靠攻城器械、工兵和火（[攻城](../mechanics/siege.md#structural-damage)）。
- **火灾：** 每支命中的燃烧箭有 10% 的几率将它点燃。若无人理会，火势会越来越大，直到把建筑烧毁，还可能蔓延到 25 米内的其他建筑。派农民去[灭火](../commands/extinguish.md)。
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
- **可在此研究：** [重骑兵：马蹄铁](../upgrades/horse-shoe.md)、[重骑兵：马镫](../upgrades/stirrup.md)、[重骑兵：战马](../upgrades/warhorse.md)、[重骑兵：皮制马铠](../upgrades/heavy-cavalry-leather-barding.md)、[重骑兵：锁子马铠](../upgrades/heavy-cavalry-mail-barding.md)、[重骑兵：板制马铠](../upgrades/heavy-cavalry-plate-barding.md)、[重步兵：锁子甲](../upgrades/heavy-infantry-chainmail.md)、[重步兵：鳞甲](../upgrades/heavy-infantry-scalemail.md)、[重步兵：板甲](../upgrades/heavy-infantry-plate-armour.md)、[重步兵：大马士革钢](../upgrades/heavy-infantry-damascene-blade.md)、[重步兵：花纹焊接钢](../upgrades/heavy-infantry-pattern-welded-blade.md)、[重步兵：回火钢](../upgrades/heavy-infantry-tempered-steel-blade.md)、[轻骑兵：铁尖武器](../upgrades/light-cavalry-iron-tipped-weapon.md)、[轻骑兵：钢尖武器](../upgrades/light-cavalry-steel-tipped-weapon.md)、[轻骑兵：破甲武器](../upgrades/light-cavalry-armour-piercing-weapon.md)、[轻骑兵：绗缝软甲](../upgrades/light-cavalry-quilted-hauberk.md)、[轻骑兵：锁子马铠](../upgrades/light-cavalry-mail-barding.md)、[轻骑兵：板制马铠](../upgrades/light-cavalry-plate-barding.md)、[轻步兵：铁尖武器](../upgrades/light-infantry-iron-tipped-weapon.md)、[轻步兵：钢尖武器](../upgrades/light-infantry-steel-tipped-weapon.md)、[轻步兵：破甲武器](../upgrades/light-infantry-armour-piercing-weapon.md)、[轻步兵：皮甲](../upgrades/light-infantry-leather-armour.md)、[轻步兵：硬化皮甲](../upgrades/light-infantry-hardened-leather-armour.md)、[轻步兵：环甲](../upgrades/light-infantry-ringmail-armour.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- 没有自己的命令。
<!-- /gen:commands -->

## 提示 <!-- #tips -->

- 先升级你真正用得最多的兵种。
- 它需要行会大厅。
