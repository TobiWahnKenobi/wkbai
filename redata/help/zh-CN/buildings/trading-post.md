---
title: 贸易站
order: 10
translation-of: a1f4debab25c
---

# 贸易站

<!-- gen:icon -->
![贸易站](game:interface/icons/buildings/trading_post.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Trading Post
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 175 木材 |
| 建造时间 | 20 秒 |
| 坚固度（结构完整度） | 500 |
| 修理费用 | 175 木材 |
| 视野 | 30 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

贸易站招募侦察骑兵、蛮族战士和万达瓦蛮族战士，并提供[共享视野](../upgrades/reconnaissance.md)研究。它看得很远（视野 30）。

## 效果 <!-- #what-it-does -->

- **贸易：** [商人](../units/merchant.md)在贸易站装货（每 2 秒 1 份，最多 10 份），再运到村庄、仓库或主城。每趟都能赚黄金：货物 × 距离 ÷ 400，加上距离 ÷ 50；如果贸易站属于敌人，再加 50。
- **贡品：** 只要拥有贸易站，你就能向其他玩家赠送食物、材料或黄金（[贡品](../mechanics/diplomacy.md#tributes)）。
- **瞭望：** 它看得很远（视野 30，约 150 米）。
- **招募**侦察骑兵、蛮族战士和万达瓦蛮族战士，并提供[共享视野](../upgrades/reconnaissance.md)研究。

## 防御 <!-- #defence -->

- **坚固度：** 500。
- **弱点：** 士兵几乎伤不了它（每击 0.1）。要靠攻城器械、工兵和火（[攻城](../mechanics/siege.md#structural-damage)）。
- **火灾：** 每支命中的燃烧箭有 15% 的几率将它点燃。若无人理会，火势会越来越大，直到把建筑烧毁，还可能蔓延到 25 米内的其他建筑。派农民去[灭火](../commands/extinguish.md)。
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
- **可训练：** [侦察骑兵](../units/scout.md)、[蛮族战士](../units/barbarian.md)、[万达瓦蛮族战士](../units/vandavar.md)
- **可在此研究：** [共享视野](../upgrades/reconnaissance.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [定位：侦察骑兵](../commands/scout-locator.md)
<!-- /gen:commands -->

## 提示 <!-- #tips -->

- 想早点派出侦察骑兵，这是个便宜的办法。
- 贸易站离商人的送货地点越远，每趟赚得越多：400 米时，满载一趟约值 18 黄金。
- 蛮族战士和万达瓦蛮族战士需要异教建筑（五月柱、圣林）。
