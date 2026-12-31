---
title: 商人
order: 10
translation-of: 5feb42ec389e
---

# 商人

<!-- gen:icon -->
![商人](game:interface/icons/characters/unaligned_merchant.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Merchant
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 100 食物、20 黄金 |
| 食物消耗 | 2 |
| 生命值 | 80 |
| 护甲 | 5（正面 5、侧面 3.75、背面 0.5） |
| 近战攻击 | 8，每 1.5 秒一次 |
| 速度 | 4 |
| 视野 | 5（25 米） |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

商人能把木材变成黄金。他在[仓库](../buildings/warehouse-stone.md)训练，费用为 100 食物和 20 黄金。他在[商店](../buildings/shop-stone.md)交易的收益比农民高一半，赚了钱就带回家。他的生命值是 80，没什么战斗力。

## 能力 <!-- #abilities -->

- **[在商店交易](../commands/shop.md)：** 在你自己的、没人占用的商店里，每轮交易（约 2.75 秒）消耗库存中的 1 木材，赚 0.42 黄金（农民赚 0.28）。商人最多带 20 黄金，约合 48 木材。
- **银行：** 回家路上，如果 60 米内有你的[银行](../buildings/bank.md)（或银行比村庄更近），他会顺路去一趟，所带黄金增加一半，达到 30。
- 木材用完或商店暂停交易时，他就停下来。

## 克制 <!-- #strong-against -->

- 没有：他只在自卫时才动手（每击 8）。

## 惧怕 <!-- #weak-against -->

- **一切敌人。** 袭扰部队和轻骑兵很快就能杀掉商人；见到[大天使](michael.md)、[亚巴顿](abaddon.md)和[贝希摩斯巨兽](behemoth.md)，他会逃跑。

## 训练 / 建造地点 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **训练地点：** [仓库](../buildings/warehouse-stone.md)
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- 除训练它的建筑和费用外，没有其他要求。
<!-- /gen:needs -->

## 后续 <!-- #leads-to -->

<!-- gen:leads -->
- 无：不解锁任何建筑、单位或研究。
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [占领](../commands/capture.md)
- [停止](../commands/halt.md)
- [审讯](../commands/interrogate.md)
- [将货物换成黄金](../commands/convert-goods-to-gold.md)
- [在商店交易](../commands/shop.md)
- [运送资源（到建筑）](../commands/deliver-resources-to-deliverable-building.md)
- [驻守](../commands/garrison.md)
- [上船](../commands/board-vessel.md)
- [补充弹药](../commands/resupply.md)
- [护卫下一个选中的单位](../commands/guard.md)
- [逃跑](../commands/run-away.md)
- [移动](../commands/move.md)
<!-- /gen:commands -->

## 提示 <!-- #tips -->

- 金矿采空后，只要木材有富余，商人就是稳定的黄金来源。
- 把银行建在商店旁边：每趟都能多赚一半。
- 让他们的路线短一些，避开敌方巡逻队。
