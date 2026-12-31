---
title: 城垛塔楼
order: 10
translation-of: 5b070c719b1c
---

# 城垛塔楼

<!-- gen:facts -->
```facts
blueprint: Technological Tower Stone
```

<!-- facts:static -->
| | |
|---|---|
| 坚固度（结构完整度） | 700 |
| 远程攻击 | 15 每箭 |
| 视野 | 19 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

城垛塔楼由一段城垛墙改建而成（[将城墙改建为城垛塔楼](../upgrades/upgrade-to-technological-tower.md)）：坚固度 700，里面的部队可以向外射击。

## 效果 <!-- #what-it-does -->

- **驻军：** 可容纳你的 5 个单位，步兵、骑兵、农民都行（攻城器械和马车除外）。选中他们，再右键点击它（[驻守](../commands/garrison.md)）。
- **射击：** 里面有人时才会射击。约每 5 秒，里面的弓箭手各射一箭。其他部队只能躲在里面，不会射击；在大教堂研究[弩](../upgrades/crossbow.md)后，里面的所有人都会射击。
- **射程与伤害：** 射程等于它的视野（19，约 95 米，在高处稍远一些）。它只瞄准敌方单位，从不射建筑：先打最近的，每两箭对付一个目标。每箭伤害 15，目标位置越低伤害越高（最多翻倍），铁匠铺的[轻步兵武器研究](../upgrades/light-infantry-iron-tipped-weapon.md)还能进一步提高伤害。
- **命令：** [攻击（要塞）](../commands/fort-attack.md)指定射程内的目标；[停止射击](../commands/hold-fire.md)让它停火，[自由射击](../commands/fire-at-will.md)让它重新开火。
- **撤出：** [撤出驻军](../commands/ungarrison.md)让所有人出来，在它周围 10 米处站成一圈。坚固度低于 10% 时，里面的人全部跑出，毫发无伤。
- **由城墙改建：** 塔楼是在某段城墙上通过研究改建而成的，和周围的城墙一样能挡住去路。

## 防御 <!-- #defence -->

- **坚固度：** 700。
- **弱点：** 士兵几乎伤不了它（每击 0.1）。要靠攻城器械、工兵和火（[攻城](../mechanics/siege.md#structural-damage)）。
- **火灾：** 防火。燃烧箭点不着它，但间谍纵火、希腊火和闪电仍能让它起火。
- **修理：** 农民可以[修理](../commands/repair.md)它，费用边修边付（[坚固度与修理](../mechanics/buildings-and-construction.md#strength-damage-and-repair)）。

## 建造者 <!-- #built-by -->

<!-- gen:trained -->
- **来源：** [将城墙改建为城垛塔楼](../upgrades/upgrade-to-technological-tower.md)、[升级为城垛墙](../upgrades/unaligned-wall-to-technological-wall.md)
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- 除费用外没有其他要求。
<!-- /gen:needs -->

## 后续 <!-- #leads-to -->

<!-- gen:leads -->
- 没有新内容：不训练单位，也不提供研究。
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [攻击（要塞）](../commands/fort-attack.md)
- [撤出驻军](../commands/ungarrison.md)
- [停止射击](../commands/hold-fire.md)
- [自由射击](../commands/fire-at-will.md)
<!-- /gen:commands -->

## 提示 <!-- #tips -->

- 空塔楼不会射击：每座派五名弓箭手进驻。
- 在转角和城门旁建塔楼，进攻者总在那里扎堆。
