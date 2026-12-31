---
title: 采集材料
order: 10
translation-of: 1f10e4cf3e27
---

# 采集材料

<!-- gen:icon -->
![采集材料](game:interface/icons/SIC_Chop_Wood.tga)
<!-- /gen:icon -->

## 作用 <!-- #role -->

派[农民](../units/peasant.md)砍伐木材，木材会成为你的材料。右键点击一棵树；光标变为伐木图标。

## 运作方式 <!-- #how-it-works -->

- **目标：** 一棵仍有木材、伐木工不足五人的树。
- **速度：** 每砍一下得 1 木材，每 2 秒砍一下。农民约 20 秒装满 10 份。
- **树会砍完：** 没有木材的树会消失。伐木工随后前往原地 25 米内最近的、还有空位的树。
- **运回：** 装满后，他走到你最近的[庄园](../buildings/manor.md)（或城堡主楼、城堡、宫殿）、[仓库](../buildings/warehouse-stone.md)或[村庄](../buildings/village-wood.md)，然后回来继续砍（[运送资源](deliver-resources-to-deliverable-building.md)）。
- **锯木厂：** 如果沿途 40 米内有你或盟友的[锯木厂](../buildings/sawmill.md)，他会在那里停留 6 秒，运送量翻倍（研究[高级锯木厂](../upgrades/advanced-sawmill.md)后为 ×2.5）。
- **休息日：** 每运送七趟，如果附近有教堂或五月柱，他会去一次（[教堂与五月柱](../mechanics/peasants-and-work.md#church-and-maypole)）。
- **限制：** 每棵树最多五名伐木工。被[附身](possess.md)的单位无法接受此命令。

## 提供者 <!-- #offered-by -->

<!-- gen:trained -->
- **提供者：** [农民](../units/peasant.md)
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- 无：只要有该单位或建筑就能使用。
<!-- /gen:needs -->

## 提示 <!-- #tips -->

- 靠近村庄或庄园的树林可以节省路程；在树林边建一座锯木厂，每趟运送量都会翻倍。
- 把建筑的集结点设在树上，新农民会直接去那里伐木。
