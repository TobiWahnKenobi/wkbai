---
title: 灭火
order: 10
translation-of: 18debb2faf1c
---

# 灭火

<!-- gen:icon -->
![灭火](game:interface/icons/sic_Extinguish.tga)
<!-- /gen:icon -->

## 作用 <!-- #role -->

派[农民](../units/peasant.md)扑灭建筑的火灾。右键点击着火的建筑；光标变为灭火图标。

## 运作方式 <!-- #how-it-works -->

- **目标：** 你或盟友的一座着火的建筑。
- **火势：** 火起初很小，约每 3 秒烧掉 3 点坚固度。每次都可能增加 1.5，最高 27；建筑的防火性能越好，火势增长越少（[火灾](../mechanics/buildings-and-construction.md#fire)）。
- **效果：** 农民每泼一次水，火势减 1。降到零时，火就灭了。
- **多名农民：** 他们的泼水效果相加，所以大火需要很多人。
- **之后：** 参与灭火的每名农民会前往 70 米内最近的、灭火农民不足两人的你或盟友的着火建筑。如果没有别的火灾，他们会开始[修理](repair.md)你在 50 米内最近的受损建筑。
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

- 尽早行动：刚起的火只需泼几次水，烧到最旺时要 27 次。
