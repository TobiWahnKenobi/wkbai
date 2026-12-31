---
title: 拾取资源袋（补给车）
order: 10
translation-of: a5edad57a50d
---

# 拾取资源袋（补给车）

## 作用 <!-- #role -->

[补给车](../units/supply-wagon.md)收集地上资源袋里的货物。右键点击资源袋；光标变为运送图标。

## 运作方式 <!-- #how-it-works -->

- **目标：** 里面还有东西的资源袋，且补给车还装得下。
- **载量：** 补给车最多装 800，远多于农民。
- **速度：** 每五分之一秒，袋中每种货物各拿 1 份。
- **然后：** 袋子空了就消失，补给车接着去 30 米内最近的资源袋，直到没有袋子或车已装满。它不会自行把货物运回家：用[运送资源](deliver-resources-to-deliverable-building.md)让它送到存放处。

## 提供者 <!-- #offered-by -->

<!-- gen:trained -->
- **提供者：** [补给车](../units/supply-wagon.md)
- 没有自己的按钮：右键点击目标即可下达（见[命令](../controls/orders.md#the-right-click)）。
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- 无：只要有该单位或建筑就能使用。
<!-- /gen:needs -->

