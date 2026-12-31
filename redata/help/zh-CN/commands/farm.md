---
title: 耕种
order: 10
translation-of: 074c7a771161
---

# 耕种

<!-- gen:icon -->
![耕种](game:interface/icons/sic_farm.tga)
<!-- /gen:icon -->

## 作用 <!-- #role -->

派[农民](../units/peasant.md)耕种农田，生产食物。右键点击农场；光标变为食物图标。农夫还会提高你的食物供养，它决定你能养活多大的军队。

## 运作方式 <!-- #how-it-works -->

- **目标：** 你或盟友的一座无人耕种的农场。每座农场一名农夫：如果已有人，他会寻找能到达的、你最近的空闲农场，找不到就放弃。
- **产量：** 每锄一下，按农场的土地增加食物：肥沃农场 1.5，[普通农场](../buildings/standard-farm.md) 1，贫瘠农场 0.5。装满为 10。
- **风车磨坊：** 如果回程沿途 40 米内有你或盟友的[风车磨坊](../buildings/windmill.md)，他会在那里停留 6 秒，运送量翻倍（研究[高级风车磨坊](../upgrades/advanced-windmill.md)后为 ×2.5）。
- **五月柱：** 农夫在休息日（每运送七趟）到 50 米内的[五月柱](../buildings/maypole.md)跳舞后，耕种速度从此变为 1.5 倍（研究[贝尔坦节](../upgrades/festival-of-beltane.md)后为 1.8 倍，[萨温节](../upgrades/festival-of-samhain.md)后 2.2 倍，[女神的祝福](../upgrades/sacrifice-for-fertility.md)后 2.5 倍）。如果改去教堂祈祷，则会失去此加成（[教堂与五月柱](../mechanics/peasants-and-work.md#church-and-maypole)）。
- **食物供养：** 每名农夫在耕种期间供养军队 4 点食物消耗（研究[重犁](../upgrades/heavy-plough.md)后为 6，[马具](../upgrades/horse-harness.md)后 10，[轮作](../upgrades/crop-rotation.md)后 15）。见[食物、人口与维持消耗](../mechanics/population-and-food.md)。
- **运送时的维持消耗：** 每次运送的食物有一部分用来养活军队，其比例等于军队维持消耗占食物供养的比例（[维持消耗惩罚](../mechanics/population-and-food.md#the-upkeep-penalty)）。
- **限制：** 被[附身](possess.md)的单位无法接受此命令。

## 提供者 <!-- #offered-by -->

<!-- gen:trained -->
- **提供者：** [农民](../units/peasant.md)
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- 无：只要有该单位或建筑就能使用。
<!-- /gen:needs -->

## 提示 <!-- #tips -->

- 农场建成后，其中一名建造者会自动开始耕种。
- 农夫的供养作用比食物产出更重要：扩充军队之前，先保证有足够的农夫在耕种。
- 肥沃土地的食物产量是贫瘠土地的三倍；把农场建在好地上（[农场与土地](../mechanics/resources.md#farms-and-the-ground)）。
