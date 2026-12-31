---
title: 圣堡
order: 10
translation-of: efe8843ca555
---

# 圣堡

<!-- gen:icon -->
![圣堡](game:interface/icons/buildings/Fortstone.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Fort Stone
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 1000 木材、150 黄金 |
| 建造时间 | 60 秒 |
| 坚固度（结构完整度） | 900 |
| 远程攻击 | 20 每箭 |
| 修理费用 | 1000 木材、150 黄金 |
| 视野 | 23 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

圣堡是最坚固的独立据点：坚固度 900，可容 20 人，射程在所有建筑中最远（视野 23）。它需要[上帝之盾](../upgrades/masonry.md)，异教路线不提供。

## 效果 <!-- #what-it-does -->

- **驻军：** 可容纳你的 20 个单位，步兵、骑兵、农民都行（攻城器械和马车除外）。选中他们，再右键点击它（[驻守](../commands/garrison.md)）。
- **射击：** 里面有人时才会射击。约每 5 秒，里面的弓箭手各射一箭，火枪手各开一枪（伤害 30）。其他部队只能躲在里面，不会射击；在大教堂研究[弩](../upgrades/crossbow.md)后，里面的所有人都会射击。
- **射程与伤害：** 射程等于它的视野（23，约 115 米，在高处稍远一些）。它只瞄准敌方单位，从不射建筑：先打最近的，每两发对付一个目标。每箭伤害 20，目标位置越低伤害越高（最多翻倍），铁匠铺的[轻步兵武器研究](../upgrades/light-infantry-iron-tipped-weapon.md)还能进一步提高伤害。
- **命令：** [攻击（要塞）](../commands/fort-attack.md)指定射程内的目标；[停止射击](../commands/hold-fire.md)让它停火，[自由射击](../commands/fire-at-will.md)让它重新开火。
- **撤出：** [撤出驻军](../commands/ungarrison.md)让所有人出来，在它周围 10 米处站成一圈；[撤出近战驻军](../commands/ungarrison-hand-to-hand-units.md)只让不会射击的人出来。坚固度低于 10% 时，里面的人全部跑出，毫发无伤。
- **补充弹药：** 你和盟友的弓箭手、火枪手、攻城器械等使用弹药的部队，只要在它 25 米内，约每 5 秒补充 10 点弹药；研究[后勤学](../upgrades/logistics.md)后为 50 米。

## 防御 <!-- #defence -->

- **坚固度：** 900。
- **弱点：** 士兵几乎伤不了它（每击 0.1）。要靠攻城器械、工兵和火（[攻城](../mechanics/siege.md#structural-damage)）。
- **火灾：** 每支命中的燃烧箭有 1% 的几率将它点燃。若无人理会，火势会越来越大，直到把建筑烧毁，还可能蔓延到 25 米内的其他建筑。派农民去[灭火](../commands/extinguish.md)。
- **修理：** 农民可以[修理](../commands/repair.md)它，费用边修边付（[坚固度与修理](../mechanics/buildings-and-construction.md#strength-damage-and-repair)）。

## 建造者 <!-- #built-by -->

<!-- gen:trained -->
- **建造者：** [农民](../units/peasant.md)
- **来源：** [升级为圣堡](../upgrades/upgrade-to-stone-fort.md)
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- [上帝之盾](../upgrades/masonry.md)
- [要塞（研究）](../upgrades/fort-wood.md)
- 仅限帝国或中立阵营：建造[五月柱](maypole.md)（异教路线）后按钮消失。
<!-- /gen:needs -->

## 后续 <!-- #leads-to -->

<!-- gen:leads -->
- 没有新内容：不训练单位，也不提供研究。
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [攻击（要塞）](../commands/fort-attack.md)
- [撤出驻军](../commands/ungarrison.md)
- [撤出近战驻军](../commands/ungarrison-hand-to-hand-units.md)
- [停止射击](../commands/hold-fire.md)
- [自由射击](../commands/fire-at-will.md)
<!-- /gen:commands -->

## 提示 <!-- #tips -->

- 用弓箭手或火枪手填满它：二十名射手每 5 秒就是二十发。
- 研究[弩](../upgrades/crossbow.md)后，不只是弓箭手，里面的所有人都会射击。
- 建在军队集结的地方：它会为他们补充弹药。
