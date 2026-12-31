---
title: 教堂
order: 10
translation-of: 154c2afb317b
---

# 教堂

<!-- gen:icon -->
![教堂](game:interface/icons/buildings/church_stone.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Church Stone
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 250 木材 |
| 建造时间 | 40 秒 |
| 坚固度（结构完整度） | 500 |
| 修理费用 | 275 木材 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

教堂是第一座帝国建筑：它训练教士，农民和士兵可以在里面避难。建造它就走上了帝国路线：不再提供异教的建筑和单位。

## 效果 <!-- #what-it-does -->

- **祈祷。** 农民每送七次货就休息一次；回去的路上，他会到 50 米内你或盟友的教堂祈祷，此后每次搬运 12 份，而不是 10 份（[教堂与五月柱](../mechanics/peasants-and-work.md#church-and-maypole)）。选中它会显示这 50 米的范围。
- **虔诚。** 用[祈祷](../commands/pray-at-church.md)派一名[教士](../units/priest.md)、[主教](../units/bishop.md)或[审判官](../units/inquisitor.md)驻在这里：之后来祈祷的农民分别能搬 13、14 或 15 份。
- **避难：** 可容纳 20 个己方单位。他们不会从里面射击。敲钟时，如果它是最近且有空位的建筑，农民会跑进来。
- **训练**教士。

## 防御 <!-- #defence -->

- **坚固度：** 500。
- **弱点：** 士兵几乎伤不了它（每击 0.1）。要靠攻城器械、工兵和火（[攻城](../mechanics/siege.md#structural-damage)）。
- **火灾：** 每支命中的燃烧箭有 7.5% 的几率将它点燃。若无人理会，火势会越来越大，直到把建筑烧毁，还可能蔓延到 25 米内的其他建筑。派农民去[灭火](../commands/extinguish.md)。
- **修理：** 农民可以[修理](../commands/repair.md)它，费用边修边付（[坚固度与修理](../mechanics/buildings-and-construction.md#strength-damage-and-repair)）。

## 建造者 <!-- #built-by -->

<!-- gen:trained -->
- **建造者：** [农民](../units/peasant.md)
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- 建造[村庄](village-wood.md)
- 仅限帝国或中立阵营：建造[五月柱](maypole.md)（异教路线）后按钮消失。
<!-- /gen:needs -->

## 后续 <!-- #leads-to -->

<!-- gen:leads -->
- **可训练：** [教士](../units/priest.md)
- **建成后解锁：** [修道院](monastery.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [撤出驻军](../commands/ungarrison.md)
- [撤出近战驻军](../commands/ungarrison-hand-to-hand-units.md)
- [定位：教士](../commands/priest-locator.md)
<!-- /gen:commands -->

## 提示 <!-- #tips -->

- 建造前想清楚：它会在本局余下的时间里关闭异教路线。
- 建在农民干活的地方附近，让他们休息日正好路过。
- 有主教在那里祈祷，每个来访的农民每趟就能多搬两份物资。
- 解锁修道院。
