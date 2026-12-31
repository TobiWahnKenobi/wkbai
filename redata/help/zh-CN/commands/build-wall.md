---
title: 建造城墙
order: 10
translation-of: b79ccfaf240a
---

# 建造城墙

<!-- gen:icon -->
![建造城墙](game:interface/icons/sic_build_civic.tga)
<!-- /gen:icon -->

## 作用 <!-- #role -->

让农民或工兵继续建造你未完工的城墙。点击按钮后，他们会找到最近的在建城墙段或城门，一段接一段地建，直到附近全部完工。（城墙本身要用对应的建造按钮来布置，如[木栅栏](../buildings/stockade.md)。）

## 运作方式 <!-- #how-it-works -->

- **目标：** 50 米内最近的、建造者不足两人的未完工城墙段、转角或城门。每建完一段就重新查找，所以可能先去建更近的一段。
- **速度：** 每名建造者每秒完成固定的比例。一人建完一段[木栅栏](../buildings/stockade.md)或[木桩围栏](../buildings/palings.md)需要 5 秒，[加固城墙](../buildings/unaligned-wall.md)或[城垛墙](../buildings/technological-wall.md)需要 10 秒，[壁垒](../buildings/celestial-wall.md)需要 15 秒，任何城门都需要 20 秒。两人只需一半时间。
- **限制：** 每段最多两名建造者；其他人去建下一段。
- **费用：** 不再花费；城墙在放置时已付清。
- **结束：** 50 米内没有未完工的城墙段时，命令结束，工人原地待命。

## 提供者 <!-- #offered-by -->

<!-- gen:trained -->
- **提供者：** [农民](../units/peasant.md)、[工兵](../units/sapper.md)
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- 无：只要有该单位或建筑就能使用。
<!-- /gen:needs -->

