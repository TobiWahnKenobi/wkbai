---
title: 船只
order: 115
translation-of: 2d65ccaad1b8
---

# 船只 <!-- #ships -->

## 没有AI将领时才有码头 <!-- #docks-only-without-ai-generals -->

只有**没有AI将领参战**时，建造菜单中才会出现[码头](../buildings/dock-wood.md)：也就是全是真人的多人对局，或地图上只有你一人的遭遇战。原版的 AI 不会用船，所以有它参战时，游戏数据集就去掉了船只。建造码头需要[村庄](../buildings/village-wood.md)。

> wkbai：它的 AI 会自己使用船只（[海上的 AI](ai-opponents.md#the-ai-at-sea)）；但你的码头按钮仍遵循游戏数据集的规则。

## 船只种类 <!-- #boats -->

码头可以建造：

| 船只 | 用途 |
|---|---|
| [柯克船](../units/cog.md) | 运送部队，跑补给线 |
| [海盗船](../units/arrow-boat.md) | 向船只和岸上发射弩箭 |
| [火船](../units/fire-boat.md) | 战船，射击方式与海盗船相同 |
| [卡拉克帆船](../units/mangonel-boat.md) | 投掷石弹（需要军械库或秘术院） |
| [加莱塞战船](../units/bombard-boat.md) | 发射炮弹（有大教堂或月亮神殿时不可用） |

- 船只只能在水上航行，不受地面减速影响。
- 受损的船只在码头修理（[修理（在码头）](../commands/docking.md)）。
- 在大厅开启潮汐后，船只在不足 0.8 米深的水中会搁浅，直到涨潮（[船只搁浅](tides.md#boats-aground)）。

## 航行与风 <!-- #sailing-and-the-wind -->

在大厅开启[风](../ui/frontend/skirmish/wind.md)及其**对游戏的影响**后（wkbai 自己的功能），船速会随航向与风向的关系而变。这些船装有横帆和船桨，所以顺风最快，顶风最慢：

| 航向 | 风速 8 米/秒 | 风速 16 米/秒或以上 |
|---|---|---|
| 顺风 | +25% | +50% |
| 侧风 | +12% | +24% |
| 逆风 | −35% | −65% |

船速最低不会低于正常速度的 35%，最高不超过 160%。[风向计](../ui/hud/top-bar.md#wind-gauge)显示风往哪里吹：箭头指向风的去向。不论是否开启季节，这一点都有效。

> wkbai：原版没有风，船只朝哪个方向航行速度都一样。

## 运送部队 <!-- #carrying-troops -->

- 一艘柯克船的**载重为 40**。各种乘客占用的载重：步兵和农民 1，多数骑兵 2，马车、补给车、攻城锤、射石炮和火箭发射车 5，少数大型单位 3 或 4，最大的生物 10 至 15。
- 选择部队，右键点击柯克船（[上船](../commands/board-vessel.md)），或让柯克船[去接他们](../commands/pick-up-passenger.md)。它会驶到离他们最近的岸边。
- [下船](../commands/unload-passengers.md)会让他们在最近的可立足处上岸。
- 乘客仍计入人口，也照样消耗食物。柯克船沉没时，他们会一同丧命。

## 补给线 <!-- #supply-routes -->

柯克船可以在码头之间运货（[建立海上补给线](../commands/set-up-oversea-supply-route.md)），就像马车在陆上运货（[建立陆上补给线](../commands/set-up-overland-supply-route.md)）。用[取消补给线](../commands/clear-supply-route.md)可以结束运输。

![柯克船在码头搭载甲士](shot:mech-naval-cog)
