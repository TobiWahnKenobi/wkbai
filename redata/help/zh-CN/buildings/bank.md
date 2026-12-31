---
title: 银行
order: 10
translation-of: 485136cd4ac9
---

# 银行

<!-- gen:icon -->
![银行](game:interface/icons/buildings/Bank.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Bank
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 600 木材 |
| 建造时间 | 60 秒 |
| 坚固度（结构完整度） | 300 |
| 修理费用 | 600 木材 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

银行是文艺复兴一方的后期经济建筑。造价 600 木材，需要天文台；一旦走上纯粹路线（大天使雕像或柳条人），就不能再建。

## 效果 <!-- #what-it-does -->

- **商店赚更多黄金。** 店主从它 60 米内经过，交易所得的黄金变为 1.5 倍（[黄金](../mechanics/resources.md#gold)）。选中它会显示这 60 米的范围。
- 它单独建没有用处：周围得有商店。

## 防御 <!-- #defence -->

- **坚固度：** 300。
- **弱点：** 士兵几乎伤不了它（每击 0.1）。要靠攻城器械、工兵和火（[攻城](../mechanics/siege.md#structural-damage)）。
- **火灾：** 每支命中的燃烧箭有 7.5% 的几率将它点燃。若无人理会，火势会越来越大，直到把建筑烧毁，还可能蔓延到 25 米内的其他建筑。派农民去[灭火](../commands/extinguish.md)。
- **修理：** 农民可以[修理](../commands/repair.md)它，费用边修边付（[坚固度与修理](../mechanics/buildings-and-construction.md#strength-damage-and-repair)）。

## 建造者 <!-- #built-by -->

<!-- gen:trained -->
- **建造者：** [农民](../units/peasant.md)
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- 建造[天文台](observatory.md)
- 纯粹路线不可用：建造[大天使雕像](michael-statue.md)或[柳条人](wickerman.md)后按钮消失。
<!-- /gen:needs -->

## 后续 <!-- #leads-to -->

<!-- gen:leads -->
- 没有新内容：不训练单位，也不提供研究。
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- 没有自己的命令。
<!-- /gen:commands -->

## 提示 <!-- #tips -->

- 它很脆弱（坚固度 300）：建在城墙里面。
- 把它放在中间，四周围上一圈商店。
