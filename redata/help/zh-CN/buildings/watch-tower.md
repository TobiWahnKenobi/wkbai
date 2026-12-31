---
title: 瞭望塔
order: 10
translation-of: f804f876f2a9
---

# 瞭望塔

<!-- gen:icon -->
![瞭望塔](game:interface/icons/buildings/pagan_watchtower.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Watch Tower
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 400 木材 |
| 建造时间 | 15 秒 |
| 坚固度（结构完整度） | 150 |
| 远程攻击 | 18 每箭 |
| 修理费用 | 400 木材 |
| 视野 | 15 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

瞭望塔是一座独立的木制哨塔。它看得远，会向你报告敌情；里面有部队时，还会向敌人射击。它需要兵营，可以升级为[要塞](fort-wood.md)。

## 效果 <!-- #what-it-does -->

- **驻军：** 可容纳你的 5 个单位，步兵、骑兵、农民都行（攻城器械和马车除外）。选中他们，再右键点击它（[驻守](../commands/garrison.md)）。
- **射击：** 里面有人时才会射击。约每 5 秒，里面的弓箭手各射一箭，火枪手各开一枪（伤害 28）。其他部队只能躲在里面，不会射击；在大教堂研究[弩](../upgrades/crossbow.md)后，里面的所有人都会射击。
- **射程与伤害：** 射程等于它的视野（15，约 75 米，在高处稍远一些）。它只瞄准敌方单位，从不射建筑：先打最近的，每两发对付一个目标。每箭伤害 18，目标位置越低伤害越高（最多翻倍），铁匠铺的[轻步兵武器研究](../upgrades/light-infantry-iron-tipped-weapon.md)还能进一步提高伤害。
- **命令：** [攻击（要塞）](../commands/fort-attack.md)指定射程内的目标；[停止射击](../commands/hold-fire.md)让它停火，[自由射击](../commands/fire-at-will.md)让它重新开火。
- **撤出：** [撤出驻军](../commands/ungarrison.md)让所有人出来，在它周围 10 米处站成一圈；[撤出近战驻军](../commands/ungarrison-hand-to-hand-units.md)只让不会射击的人出来。坚固度低于 10% 时，里面的人全部跑出，毫发无伤。
- **补充弹药：** 你和盟友的弓箭手、火枪手、攻城器械等使用弹药的部队，只要在它 25 米内，约每 5 秒补充 10 点弹药；研究[后勤学](../upgrades/logistics.md)后为 50 米。
- **瞭望：** 发现敌人时，它会像侦察骑兵一样向你报警。
- **升级：** 在行会大厅完成[要塞（研究）](../upgrades/fort-wood.md)后，[将瞭望塔改建为要塞](../upgrades/upgrade-to-wooden-fort.md)把它变成[要塞](fort-wood.md)（可容 10 人，坚固度更高）。

## 防御 <!-- #defence -->

- **坚固度：** 150。作为据点很脆弱：攻城器械几发就能打垮它。
- **弱点：** 士兵几乎伤不了它（每击 0.1）。要靠攻城器械、工兵和火（[攻城](../mechanics/siege.md#structural-damage)）。
- **火灾：** 每支命中的燃烧箭有 7.5% 的几率将它点燃。若无人理会，火势会越来越大，直到把建筑烧毁，还可能蔓延到 25 米内的其他建筑。派农民去[灭火](../commands/extinguish.md)。
- **修理：** 农民可以[修理](../commands/repair.md)它，费用边修边付（[坚固度与修理](../mechanics/buildings-and-construction.md#strength-damage-and-repair)）。

## 建造者 <!-- #built-by -->

<!-- gen:trained -->
- **建造者：** [农民](../units/peasant.md)
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- 建造[兵营](barracks-stone.md)
<!-- /gen:needs -->

## 后续 <!-- #leads-to -->

<!-- gen:leads -->
- **可在此研究：** [将瞭望塔改建为要塞](../upgrades/upgrade-to-wooden-fort.md)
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

- 空的瞭望塔不会射击。派五名弓箭手进驻。
- 在通往外围村庄的每条路上各建一座：它的警报能为你争取时间。
- 建在高处：看得更远，射得更远，箭的伤害也更高。
- 在行会大厅完成要塞研究后，[将瞭望塔改建为要塞](../upgrades/upgrade-to-wooden-fort.md)。
