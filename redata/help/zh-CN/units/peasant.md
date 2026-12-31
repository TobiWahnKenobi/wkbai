---
title: 农民
order: 10
translation-of: cd5a37419540
---

# 农民

<!-- gen:icon -->
![农民](game:interface/icons/characters/unaligned_peasant.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Peasant
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 50 食物 |
| 生命值 | 80 |
| 护甲 | 5（正面 1、侧面 0、背面 0） |
| 近战攻击 | 5，每 2 秒一次 |
| 速度 | 4 |
| 视野 | 7（35 米） |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

农民是城镇的劳动力。他们采集食物、木材、石料和黄金，运到存放点（每次 10 单位），建造所有建筑，并修理受损的建筑。每人只要 50 食物，很便宜，也没有食物消耗；但他们生命值只有 80，护甲正面 1、其余没有，每击 5，遇到任何士兵都会很快丧命。

![农民在伐木和耕种](shot:gamedata-peasants-at-work)

## 能力 <!-- #abilities -->

- **[征召农民为民兵](../commands/convert-to-militia.md)：** 农民走到最近的庄园或村庄，变成[民兵](militia.md)，不花任何资源。
- **[灭火](../commands/extinguish.md)：** 农民会扑灭你着火的建筑，每座最多两人；他会选 70 米内最近的火，扑灭后接着修理那座建筑。
- **[修理（单位）](../commands/repair-character.md)：** 修理你的攻城器械、马车和船只，每次修复 3 点生命值，耗费 1 木材。
- **[献祭柳条人](../commands/wickerman-sacrifice.md)：** 需要祭品的异教仪式进行时，农民会跳舞至死；每人使仪式进度增加 10。
- **惊慌：** 农民受伤时，如果没有攻击命令在身，就会从攻击者身边跑开 15 米。
- **法术威胁：** 敌方[魅魔](succubus.md)可以附身农民，把他变成异端者；他一布道，附近的农民就会停下工作。[教士](priest.md)用[焚烧异端](../commands/burn-heretic.md)可以了结此事。

## 克制 <!-- #strong-against -->

- 没有。农民只在自卫时才动手。

## 惧怕 <!-- #weak-against -->

- **一切敌人。** 最要命的是轻骑兵和袭扰部队：[万达瓦蛮族战士](vandavar.md)四击就能杀死一个，农民如果带着货物，货物还会落入袭击者手中。
- 农民一见到[大天使](michael.md)、[亚巴顿](abaddon.md)和[贝希摩斯巨兽](behemoth.md)就逃。

## 训练 / 建造地点 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **训练地点：** [帝国城堡](../buildings/castle-celestial.md)、[帝国城堡主楼](../buildings/keep-celestial.md)、[帝国宫殿](../buildings/palace-celestial.md)、[庄园](../buildings/manor.md)、[异教城堡](../buildings/castle-pagan.md)、[异教城堡主楼](../buildings/keep-pagan.md)、[异教宫殿](../buildings/palace-pagan.md)、[文艺复兴城堡](../buildings/castle-tech.md)、[文艺复兴城堡主楼](../buildings/keep-tech.md)、[文艺复兴宫殿](../buildings/palace-tech.md)、[村庄](../buildings/village-wood.md)
- **来源：** [恢复为农民](../commands/convert-to-peasant.md)
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- 除训练它的建筑和费用外，没有其他要求。
<!-- /gen:needs -->

## 后续 <!-- #leads-to -->

<!-- gen:leads -->
- **可建造：** [庄园](../buildings/manor.md)、[仓库](../buildings/warehouse-stone.md)、[村庄](../buildings/village-wood.md)、[普通农场](../buildings/standard-farm.md)、[商店](../buildings/shop-stone.md)、[银行](../buildings/bank.md)、[兵营](../buildings/barracks-stone.md)、[训练假人](../buildings/training-dummy.md)、[马厩](../buildings/stables.md)、[军械库](../buildings/armoury-stone.md)、[码头](../buildings/dock-wood.md)、[贸易站](../buildings/trading-post.md)、[酒馆](../buildings/tavern-wood.md)、[战士大厅](../buildings/hall-of-warriors.md)、[铁匠铺](../buildings/blacksmith.md)、[五月柱](../buildings/maypole.md)、[行会大厅](../buildings/guildhall-stone.md)、[教堂](../buildings/church-stone.md)、[圣林](../buildings/temple.md)、[风车磨坊](../buildings/windmill.md)、[锯木厂](../buildings/sawmill.md)、[修道院](../buildings/monastery.md)、[月亮神殿](../buildings/black-mass.md)、[天文台](../buildings/observatory.md)、[大教堂](../buildings/cathedral-stone.md)、[柳条人](../buildings/wickerman.md)、[秘术院](../buildings/arcanum.md)、[大学](../buildings/university.md)、[抄写室](../buildings/scriptorium.md)、[大天使雕像](../buildings/michael-statue.md)、[瞭望塔](../buildings/watch-tower.md)、[要塞](../buildings/fort-wood.md)、[圣堡](../buildings/fort-stone.md)、[木栅栏大门](../buildings/stockade-gatehouse-closed.md)、[加固城门](../buildings/unaligned-gatehouse-closed.md)、[城垛城门](../buildings/technological-gatehouse-closed.md)、[壁垒城门](../buildings/celestial-gatehouse-closed.md)、[木栅栏](../buildings/stockade.md)、[加固城墙](../buildings/unaligned-wall.md)、[城垛墙](../buildings/technological-wall.md)、[壁垒](../buildings/celestial-wall.md)
- **可转变为或召唤：** [民兵](militia.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [占领](../commands/capture.md)
- [停止](../commands/halt.md)
- [灭火](../commands/extinguish.md)
- [进入黑暗传送门](../commands/enter-dark-portal.md)
- [审讯](../commands/interrogate.md)
- [攻击](../commands/attack.md)
- [修理（单位）](../commands/repair-character.md)
- [完成建造](../commands/finish-building.md)
- [接管马车](../commands/take-cart.md)
- [征召农民为民兵](../commands/convert-to-militia.md)
- [采集材料](../commands/chop-tree.md)
- [开采石料](../commands/mine.md)
- [开采黄金](../commands/mine-gold.md)
- [耕种](../commands/farm.md)
- [在商店交易](../commands/shop.md)
- [拾取资源袋（农民）](../commands/peasant-pick-up-sack.md)
- [运送资源（到建筑）](../commands/deliver-resources-to-deliverable-building.md)
- [驻守](../commands/garrison.md)
- [上船](../commands/board-vessel.md)
- [献祭柳条人](../commands/wickerman-sacrifice.md)
- [建造](../commands/build.md)
- [修理](../commands/repair.md)
- [完成城墙](../commands/finish-wall.md)
- [补充弹药](../commands/resupply.md)
- [护卫下一个选中的单位](../commands/guard.md)
- [移动](../commands/move.md)
<!-- /gen:commands -->

## 提示 <!-- #tips -->

- 开局时让庄园和村庄不停地训练农民：劳力越多，以后样样都多。
- 袭扰部队来时，[敲响庄园的钟](../commands/ring-bell.md)让农民躲避，或用[征召农民为民兵](../commands/convert-to-militia.md)把他们武装起来；赤手空拳的农民逢战必败。
- 所有城镇建筑都由农民建造；攻城器械和陷阱则由[工兵](sapper.md)建造。
- 对付异教徒时，在田地附近留一名教士，识破被附身的农民。
