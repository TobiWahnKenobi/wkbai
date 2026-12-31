---
title: 建造
order: 10
translation-of: de00c4b31f3e
---

# 建造

<!-- gen:icon -->
![建造](game:interface/icons/sic_build_civic.tga)
<!-- /gen:icon -->

## 作用 <!-- #role -->

“建造”是在地基上建起建筑的工作。在 wkbai 中，你不用按“建造”按钮：建造者的建造菜单为每种可建的建筑各显示一个按钮。选一种，放置好（[放置建筑](../controls/building-placement.md)），选中的建造者就会走过去开工。

## 运作方式 <!-- #how-it-works -->

- **谁建什么：** [农民](../units/peasant.md)建造城镇建筑。只有[工兵](../units/sapper.md)能建造攻城器械和[炸药地雷](../buildings/explosive-mine.md)；只有[大女祭司](../units/high-priestess.md)能建造[巨石阵](../buildings/henge.md)。
- **作用距离：** 建造者可在距工地最多 6.5 米处施工。
- **进度：** 建造者的工作动画每挥动一次，就增加建筑坚固度的一个固定比例。这个比例由建筑的建造时间决定，所以大建筑需要的次数比小建筑多得多（[大教堂](../buildings/cathedral-stone.md)的工作量是[码头](../buildings/dock-wood.md)的十倍）。
- **多名建造者：** 他们的工作量直接相加。两人快一倍，三人快两倍，没有上限。
- **费用：** 放置地基时付清。施工不再花费资源。
- **施工时受损：** 如果工地在施工期间被击中，完工时坚固度就达不到最大值。这时它算作受损建筑，建造者转为[修理](repair.md)，这需要消耗资源。
- **完工后：** 框架变成建成的建筑，所有建造者停工。然后各自前往 50 米内最近的未完成地基；建造城墙的人则继续建下一段城墙（[建造城墙](build-wall.md)）。
- **限制：** 被[附身](possess.md)的单位不能建造。

> **wkbai.** 游戏数据集中也有一个普通的“建造”按钮；wkbai 的命令面板不显示它，只显示“建造<建筑>”的各个按钮。

## 提供者 <!-- #offered-by -->

<!-- gen:trained -->
- **提供者：** [农民](../units/peasant.md)、[大女祭司](../units/high-priestess.md)、[天文台](../buildings/observatory.md)、[工兵](../units/sapper.md)
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- 无：只要有该单位或建筑就能使用。
<!-- /gen:needs -->

