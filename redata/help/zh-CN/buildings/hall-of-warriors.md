---
title: 战士大厅
order: 10
translation-of: d8bf9687c1eb
---

# 战士大厅

<!-- gen:icon -->
![战士大厅](game:interface/icons/buildings/Pagan_Barracks.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Hall of Warriors
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 300 木材、50 黄金 |
| 建造时间 | 80 秒 |
| 坚固度（结构完整度） | 600 |
| 修理费用 | 400 木材、50 黄金 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

战士大厅训练异教步兵：黎明女战士、黎明女猎手和太阳战士，后来还有亡灵军团。它需要月亮神殿，帝国路线不提供。

## 效果 <!-- #what-it-does -->

- **训练**异教步兵（见下方列表）。
- **集结点：** 把集结点设在[训练假人](training-dummy.md)上，新战士一出来就开始操练。

## 防御 <!-- #defence -->

- **坚固度：** 600。
- **弱点：** 士兵几乎伤不了它（每击 0.1）。要靠攻城器械、工兵和火（[攻城](../mechanics/siege.md#structural-damage)）。
- **火灾：** 每支命中的燃烧箭有 5% 的几率将它点燃。若无人理会，火势会越来越大，直到把建筑烧毁，还可能蔓延到 25 米内的其他建筑。派农民去[灭火](../commands/extinguish.md)。
- **修理：** 农民可以[修理](../commands/repair.md)它，费用边修边付（[坚固度与修理](../mechanics/buildings-and-construction.md#strength-damage-and-repair)）。

## 建造者 <!-- #built-by -->

<!-- gen:trained -->
- **建造者：** [农民](../units/peasant.md)
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- 建造[月亮神殿](black-mass.md)
- 仅限异教或中立阵营：建造[教堂](church-stone.md)（帝国路线）后按钮消失。
<!-- /gen:needs -->

## 后续 <!-- #leads-to -->

<!-- gen:leads -->
- **可训练：** [黎明女战士](../units/pagan-spearwoman.md)、[黎明女猎手](../units/pagan-archer.md)、[太阳女猎手](../units/pagan-archer-upgrade.md)、[太阳战士](../units/pagan-pikeman.md)、[亡灵军团](../units/undead-legion.md)
- **建成后解锁：** [黎明女猎手](../units/pagan-archer.md)、[黎明女战士](../units/pagan-spearwoman.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- 没有自己的命令。
<!-- /gen:commands -->

## 提示 <!-- #tips -->

- 它需要月亮神殿：把神殿也保护好，你的城堡同样靠它而来。
