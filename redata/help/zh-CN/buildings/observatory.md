---
title: 天文台
order: 10
translation-of: 45328e26ec7a
---

# 天文台

<!-- gen:icon -->
![天文台](game:interface/icons/buildings/observatory.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Observatory
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 300 木材、300 黄金 |
| 建造时间 | 140 秒 |
| 坚固度（结构完整度） | 1000 |
| 修理费用 | 300 木材、300 黄金 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

天文台既能远望，又能谋划大工程：它研究[重力抛石机](../upgrades/trebuchet.md)和[望远镜](../upgrades/telescope.md)，还能设置观察点，揭示远方的土地。它让城堡主楼升为文艺复兴城堡，并解锁许多后期建筑和单位。

## 效果 <!-- #what-it-does -->

- **研究：** [重力抛石机](../upgrades/trebuchet.md)和[望远镜](../upgrades/telescope.md)。
- **观察点：** 它每 1.9 秒蓄力 2 点，上限 100（约 95 秒）。充满后，你可以用观察点按钮选择地图上任意一点：你会看到周围约 40 米，持续约 20 秒，视野逐渐缩小。随后重新蓄力。研究进行时不能使用。
- **文艺复兴城堡：** 建成后，你的城堡主楼升为文艺复兴城堡。

## 防御 <!-- #defence -->

- **坚固度：** 1000。
- **弱点：** 士兵几乎伤不了它（每击 0.1）。要靠攻城器械、工兵和火（[攻城](../mechanics/siege.md#structural-damage)）。
- **火灾：** 每支命中的燃烧箭有 5% 的几率将它点燃。若无人理会，火势会越来越大，直到把建筑烧毁，还可能蔓延到 25 米内的其他建筑。派农民去[灭火](../commands/extinguish.md)。
- **修理：** 农民可以[修理](../commands/repair.md)它，费用边修边付（[坚固度与修理](../mechanics/buildings-and-construction.md#strength-damage-and-repair)）。

## 建造者 <!-- #built-by -->

<!-- gen:trained -->
- **建造者：** [农民](../units/peasant.md)
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- 建造[锯木厂](sawmill.md)或建造[风车磨坊](windmill.md)
<!-- /gen:needs -->

## 后续 <!-- #leads-to -->

<!-- gen:leads -->
- **可在此研究：** [重力抛石机](../upgrades/trebuchet.md)、[望远镜](../upgrades/telescope.md)
- **建成后解锁：** [炸药车](../units/explosive-cart.md)、[秘术院](arcanum.md)、[银行](bank.md)、[抄写室](scriptorium.md)、[大学](university.md)、[升级为城垛墙](../upgrades/unaligned-wall-to-technological-wall.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [建造](../commands/build.md)
<!-- /gen:commands -->

## 提示 <!-- #tips -->

- 进攻前先看看敌人的城镇：[观察点](observation-point.md)会告诉你那里有什么。
- 有了天文台，就能建造银行、大学、抄写室（还需要大教堂）和秘术院（还需要月亮神殿）。
