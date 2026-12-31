---
title: 在商店交易
order: 10
translation-of: 7fc8b2089f16
---

# 在商店交易

<!-- gen:icon -->
![在商店交易](game:interface/icons/sic_shop.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
<!-- facts:static -->
| | |
|---|---|
| 费用 | 2 木材 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

让[农民](../units/peasant.md)或[商人](../units/merchant.md)经营[商店](../buildings/shop-stone.md)，把你的材料换成黄金。右键点击你一家没有店主的商店；光标变为商店图标。

## 运作方式 <!-- #how-it-works -->

- **目标：** 你一家没有店主的商店。每家商店一名店主：如果已经有人，他就去你最近的没有店主的商店；一家也没有就作罢。
- **交易：** 店主每 2.75 秒从你的库存中取 1 材料，换得 0.28 黄金（商人为 0.42 黄金）。
- **载量：** 农民带满为 10 黄金，约 36 次交易（100 秒）；商人能带 20。然后他把黄金送到你最近的主城或[仓库](../buildings/warehouse-stone.md)，或途中你的一座[村庄](../buildings/village-wood.md)，再回来。
- **银行：** 如果 60 米内（或比最近的村庄更近处）有你或盟友的[银行](../buildings/bank.md)，他会先去那里，黄金按 1.5 倍计算。
- **材料用完：** 你的材料用完后，店主在店里等待，每 5 秒查看一次。
- **暂停：** 商店[暂停](pause-shopping.md)期间，店主等待，不消耗任何东西。
- **限制：** 被[附身](possess.md)的单位无法接受此命令。

## 提供者 <!-- #offered-by -->

<!-- gen:trained -->
- **提供者：** [农民](../units/peasant.md)、[商人](../units/merchant.md)
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- 无：只要有该单位或建筑就能使用。
<!-- /gen:needs -->

## 提示 <!-- #tips -->

- 商店建成后，建造者中会有一人自动成为店主。
- 用同样的材料，商人比农民多赚一半；商店旁边有银行，还能再翻上去。
