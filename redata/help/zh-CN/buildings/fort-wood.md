---
title: 要塞
order: 10
translation-of: 10908c932ed4
---

# 要塞

<!-- gen:icon -->
![要塞](game:interface/icons/buildings/Fortwood.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Fort Wood
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 700 木材、70 黄金 |
| 建造时间 | 40 秒 |
| 坚固度（结构完整度） | 400 |
| 远程攻击 | 15 每箭 |
| 修理费用 | 700 木材、70 黄金 |
| 视野 | 18 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

要塞是可容十人的木制据点。有驻军时，它会射击周围的敌人，还能为你的弓箭手补充弹药。它需要行会大厅的[要塞（研究）](../upgrades/fort-wood.md)和兵营，之后可以用石头重建为[圣堡](fort-stone.md)。

## 效果 <!-- #what-it-does -->

- **驻军：** 可容纳你的 10 个单位，步兵、骑兵、农民都行（攻城器械和马车除外）。选中他们，再右键点击它（[驻守](../commands/garrison.md)）。
- **射击：** 里面有人时才会射击。约每 5 秒，里面的弓箭手各射一箭，火枪手各开一枪（伤害 25）。其他部队只能躲在里面，不会射击；在大教堂研究[弩](../upgrades/crossbow.md)后，里面的所有人都会射击。
- **射程与伤害：** 射程等于它的视野（18，约 90 米，在高处稍远一些）。它只瞄准敌方单位，从不射建筑：先打最近的，每两发对付一个目标。每箭伤害 15，目标位置越低伤害越高（最多翻倍），铁匠铺的[轻步兵武器研究](../upgrades/light-infantry-iron-tipped-weapon.md)还能进一步提高伤害。
- **命令：** [攻击（要塞）](../commands/fort-attack.md)指定射程内的目标；[停止射击](../commands/hold-fire.md)让它停火，[自由射击](../commands/fire-at-will.md)让它重新开火。
- **撤出：** [撤出驻军](../commands/ungarrison.md)让所有人出来，在它周围 10 米处站成一圈；[撤出近战驻军](../commands/ungarrison-hand-to-hand-units.md)只让不会射击的人出来。坚固度低于 10% 时，里面的人全部跑出，毫发无伤。
- **补充弹药：** 你和盟友的弓箭手、火枪手、攻城器械等使用弹药的部队，只要在它 25 米内，约每 5 秒补充 10 点弹药；研究[后勤学](../upgrades/logistics.md)后为 50 米。
- **升级：** 研究[上帝之盾](../upgrades/masonry.md)后可[升级为圣堡](../upgrades/upgrade-to-stone-fort.md)：可容 20 人，坚固度 900。

## 防御 <!-- #defence -->

- **坚固度：** 400。
- **弱点：** 士兵几乎伤不了它（每击 0.1）。要靠攻城器械、工兵和火（[攻城](../mechanics/siege.md#structural-damage)）。
- **火灾：** 每支命中的燃烧箭有 7.5% 的几率将它点燃。若无人理会，火势会越来越大，直到把建筑烧毁，还可能蔓延到 25 米内的其他建筑。派农民去[灭火](../commands/extinguish.md)。
- **修理：** 农民可以[修理](../commands/repair.md)它，费用边修边付（[坚固度与修理](../mechanics/buildings-and-construction.md#strength-damage-and-repair)）。

## 建造者 <!-- #built-by -->

<!-- gen:trained -->
- **建造者：** [农民](../units/peasant.md)
- **来源：** [将瞭望塔改建为要塞](../upgrades/upgrade-to-wooden-fort.md)
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- [要塞（研究）](../upgrades/fort-wood.md)
- 建造[兵营](barracks-stone.md)
<!-- /gen:needs -->

## 后续 <!-- #leads-to -->

<!-- gen:leads -->
- **可在此研究：** [升级为圣堡](../upgrades/upgrade-to-stone-fort.md)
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

- 让弓箭手或火枪手进驻：其他部队只能躲在里面（直到研究弩）。
- 十名弓箭手，就是每 5 秒十支箭射向五个目标。
- 在它旁边作战的弓箭手和攻城器械，弹药会不断得到补充。
- 研究[上帝之盾](../upgrades/masonry.md)后，[升级为圣堡](../upgrades/upgrade-to-stone-fort.md)。
