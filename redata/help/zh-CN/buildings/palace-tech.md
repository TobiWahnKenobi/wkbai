---
title: 文艺复兴宫殿
order: 10
translation-of: aca5bc6c2e5e
---

# 文艺复兴宫殿

<!-- gen:facts -->
```facts
blueprint: Palace_Tech
```

<!-- facts:static -->
| | |
|---|---|
| 坚固度（结构完整度） | 2000 |
| 远程攻击 | 15 每箭 |
| 修理费用 | 750 木材、150 黄金 |
| 视野 | 10 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

文艺复兴宫殿是主城的最后一级，建成大学、抄写室或秘术院后达到。它和城堡一样坚固，标志着你已走到这条路线的顶点。

## 效果 <!-- #what-it-does -->

- **自带弓箭手：** 里面住着四名弓箭手，约每 5 秒各射一箭。射程等于它的视野（10，约 50 米，在高处稍远一些）。它只瞄准敌方单位，从不射建筑：先打最近的，每两箭对付一个目标。每箭伤害 15，目标位置越低伤害越高（最多翻倍），铁匠铺的[轻步兵武器研究](../upgrades/light-infantry-iron-tipped-weapon.md)还能进一步提高伤害。
- **农民避难所：** 可容纳 50 人。[避难（敲钟）](../commands/ring-bell.md)让每个农民躲进 200 米内最近且有空位的己方建筑；[避难（召回农民）](../commands/recall-peasants.md)让他们回去接着干活。士兵不能奉命进入（只有阿托斯可以）。研究[弩](../upgrades/crossbow.md)后，里面的所有人都会射击，避难的农民也不例外。
- **存放物资：** 农民和马车把物资送到这里，直接计入你的库存。如果它被敌人摧毁，对方会夺走你的一部分库存（[资源袋与损失](../mechanics/resources.md#sacks-and-losses)）。
- **民兵：** [征召所有农民为民兵](../commands/conscript-all-peasants.md)让全体农民立刻武装起来；[遣散所有民兵](../commands/demob-all-militia.md)让他们回去干活。
- **补充弹药：** 你和盟友的弓箭手、火枪手、攻城器械等使用弹药的部队，只要在它 25 米内，约每 5 秒补充 10 点弹药；研究[后勤学](../upgrades/logistics.md)后为 50 米。
- **即将倒塌：** 坚固度低于 10% 时，里面的人全部跑出，毫发无伤。

## 防御 <!-- #defence -->

- **坚固度：** 2000。
- **弱点：** 士兵几乎伤不了它（每击 0.1）。要靠攻城器械、工兵和火（[攻城](../mechanics/siege.md#structural-damage)）。
- **火灾：** 每支命中的燃烧箭有 0.5% 的几率将它点燃。若无人理会，火势会越来越大，直到把建筑烧毁，还可能蔓延到 25 米内的其他建筑。派农民去[灭火](../commands/extinguish.md)。
- **修理：** 农民可以[修理](../commands/repair.md)它，费用边修边付（[坚固度与修理](../mechanics/buildings-and-construction.md#strength-damage-and-repair)）。

## 建造者 <!-- #built-by -->

<!-- gen:trained -->
- **来源：** 建造[秘术院](arcanum.md)、建造[抄写室](scriptorium.md)、建造[大学](university.md)
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- 除费用外没有其他要求。
<!-- /gen:needs -->

## 后续 <!-- #leads-to -->

<!-- gen:leads -->
- **可训练：** [农民](../units/peasant.md)、[马车](../units/cart.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [攻击（要塞）](../commands/fort-attack.md)
- [撤出驻军](../commands/ungarrison.md)
- [停止射击](../commands/hold-fire.md)
- [自由射击](../commands/fire-at-will.md)
- [避难（敲钟）](../commands/ring-bell.md)
- [避难（召回农民）](../commands/recall-peasants.md)
- [征召所有农民为民兵](../commands/conscript-all-peasants.md)
- [遣散所有民兵](../commands/demob-all-militia.md)
<!-- /gen:commands -->

## 提示 <!-- #tips -->

- 遭到突袭时，用[避难（敲钟）](../commands/ring-bell.md)让农民躲起来。
- 坚固度 2000，防火 99，它是最难攻下的建筑：只有攻城器械能把它打垮。
