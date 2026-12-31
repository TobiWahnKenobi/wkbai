---
title: 军械库
order: 10
translation-of: 48c1c23307fa
---

# 军械库

<!-- gen:icon -->
![军械库](game:interface/icons/buildings/armoury.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Armoury Stone
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 300 木材、50 黄金 |
| 建造时间 | 70 秒 |
| 坚固度（结构完整度） | 800 |
| 修理费用 | 300 木材、50 黄金 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

军械库训练工兵，制造攻城器械（投石车、射石炮、炸药车，帝国路线还有帝国战象）。它需要兵营。

## 效果 <!-- #what-it-does -->

- **训练**工兵，制造攻城器械（见下方列表）。
- **研究：** [炸药地雷](../upgrades/explosive-mine.md)，让工兵能埋设[炸药地雷](explosive-mine.md)。
- **补充弹药：** 你和盟友的弓箭手、火枪手、攻城器械等使用弹药的部队，只要在它 25 米内，约每 5 秒补充 10 点弹药；研究[后勤学](../upgrades/logistics.md)后为 50 米。

## 防御 <!-- #defence -->

- **坚固度：** 800。
- **弱点：** 士兵几乎伤不了它（每击 0.1）。要靠攻城器械、工兵和火（[攻城](../mechanics/siege.md#structural-damage)）。
- **火灾：** 每支命中的燃烧箭有 5% 的几率将它点燃。若无人理会，火势会越来越大，直到把建筑烧毁，还可能蔓延到 25 米内的其他建筑。派农民去[灭火](../commands/extinguish.md)。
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
- **可训练：** [工兵](../units/sapper.md)、[投石车](../units/mangonel.md)、[射石炮](../units/bombard.md)、[帝国战象](../units/war-elephant.md)、[炸药车](../units/explosive-cart.md)
- **可在此研究：** [炸药地雷](../upgrades/explosive-mine.md)
- **建成后解锁：** [卡拉克帆船](../units/mangonel-boat.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [定位：工兵](../commands/sapper-locator.md)
<!-- /gen:commands -->

## 提示 <!-- #tips -->

- 在这里训练工兵，让他们在野外搭建攻城锤、攻城塔和重力抛石机。
- 停在它旁边的攻城器械会自动补充弹药。
- 在这里研究[炸药地雷](../upgrades/explosive-mine.md)。
