---
title: 兵营
order: 10
translation-of: d4eb925cfa12
---

# 兵营

<!-- gen:icon -->
![兵营](game:interface/icons/buildings/barracksstone.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Barracks Stone
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 200 木材 |
| 建造时间 | 50 秒 |
| 坚固度（结构完整度） | 600 |
| 修理费用 | 200 木材 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

兵营训练步兵：一开始是弓箭手和长矛兵，之后随着研究还有甲士、帝国长枪兵、帝国弓箭手和火枪手。它还解锁军械库、训练假人、瞭望塔和要塞。

## 效果 <!-- #what-it-does -->

- **训练**步兵，按队列逐个训练（见下方列表）。
- **补充弹药：** 你和盟友的弓箭手、火枪手、攻城器械等使用弹药的部队，只要在它 25 米内，约每 5 秒补充 10 点弹药；研究[后勤学](../upgrades/logistics.md)后为 50 米。
- **集结点：** 把集结点设在[训练假人](training-dummy.md)上，新兵一出来就开始操练。

## 防御 <!-- #defence -->

- **坚固度：** 600。
- **弱点：** 士兵几乎伤不了它（每击 0.1）。要靠攻城器械、工兵和火（[攻城](../mechanics/siege.md#structural-damage)）。
- **火灾：** 每支命中的燃烧箭有 2.5% 的几率将它点燃。若无人理会，火势会越来越大，直到把建筑烧毁，还可能蔓延到 25 米内的其他建筑。派农民去[灭火](../commands/extinguish.md)。
- **修理：** 农民可以[修理](../commands/repair.md)它，费用边修边付（[坚固度与修理](../mechanics/buildings-and-construction.md#strength-damage-and-repair)）。

## 建造者 <!-- #built-by -->

<!-- gen:trained -->
- **建造者：** [农民](../units/peasant.md)
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- 除费用外没有其他要求。
<!-- /gen:needs -->

## 后续 <!-- #leads-to -->

<!-- gen:leads -->
- **可训练：** [弓箭手](../units/archer.md)、[长矛兵](../units/spearman.md)、[甲士](../units/pikeman.md)、[帝国弓箭手](../units/celestial-archer.md)、[帝国长枪兵](../units/man-at-arms.md)、[火枪手](../units/gunner.md)、[刺刀火枪手](../units/gunner-bayonet.md)
- **建成后解锁：** [军械库](armoury-stone.md)、[要塞](fort-wood.md)、[训练假人](training-dummy.md)、[瞭望塔](watch-tower.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- 没有自己的命令。
<!-- /gen:commands -->

## 提示 <!-- #tips -->

- 尽早建造；几名弓箭手和长矛兵就能吓退最初的突袭。
- 建在弓箭手作战的地方：它会为他们补充箭矢。
- 在旁边放两三个训练假人，每个新兵都能攒些经验。
