---
title: 农民与劳作
order: 20
translation-of: 945875f645de
---

# 农民与劳作 <!-- #peasants-and-their-work -->

城镇里的活都由[农民](../units/peasant.md)来干。一个农民花费 50 食物，此后不消耗食物，所以能养多少农民只受人口上限限制。

## 分配工作 <!-- #giving-work -->

选择农民，右键点击要他们干活的对象。光标会显示是什么工作：

| 右键点击 | 工作 | 做什么 |
|---|---|---|
| 农场 | [耕种](../commands/farm.md) | 耕田，把食物运回去 |
| 树木 | [采集材料](../commands/chop-tree.md) | 砍树，然后砍附近的下一棵 |
| 石矿 | [开采石料](../commands/mine.md) | 采石（每份石料 = 2 材料） |
| 金矿 | [开采黄金](../commands/mine-gold.md) | 采金 |
| 商店 | [在商店交易](../commands/shop.md) | 把材料换成黄金（[资源](resources.md#gold)） |
| 地基 | [建造](../commands/build.md) | 盖起建筑 |
| 受损的建筑 | [修理](../commands/repair.md) | 修理建筑，需要费用 |
| 着火的建筑 | [灭火](../commands/extinguish.md) | 把火扑灭 |
| 资源袋 | [拾取资源袋](../commands/peasant-pick-up-sack.md) | 把里面的物资运回去 |

- **一座农场一名农夫。** 派第二个农民去已有人的农场，他会另找一座空的。
- **建造完成后，** 建造者会接着去建 50 米内下一处未完成的地基；建好锯木厂的农民会去砍最近的树。
- **新农民**会走到建筑的集结点。如果把集结点设在树木、农场或矿上，他们一到就开始干活。
- **空闲的农民**站着打盹。空闲人数和用来选中他们的按钮在小地图上方的农民活动面板中（[农民活动](../ui/hud/peasant-activity.md)）。

## 干活的速度 <!-- #how-fast-they-work -->

- 斧、镐或锄每挥一下，背负量加 1（农夫按农场的土质为 0.5 至 1.5；见[农场与土地](resources.md#farms-and-the-ground)）。
- 背负量到 **10** 就满了，农民便走去交货，再走回来。缩短路程收益最大：在工作地点附近建[村庄](../buildings/village-wood.md)或[仓库](../buildings/warehouse-stone.md)。
- 交货路线 40 米内如果有[风车磨坊](../buildings/windmill.md)或[锯木厂](../buildings/sawmill.md)，农夫或伐木者的背负量翻倍（完成高级研究后为 ×2.5）。

## 教堂与五月柱 <!-- #church-and-maypole -->

每到第七次交货，就是安息日。交完货往回走时，如果 50 米内有你或盟友的礼拜场所，农民就会去一趟：

- **[教堂](../buildings/church-stone.md)：** 他会祈祷，之后能背 **12**，而不是 10。在教堂祈祷的次数越多（[祈祷](../commands/pray-at-church.md)），它的虔诚就越高，最多还能再加 3。
- **[五月柱](../buildings/maypole.md)：** 他会跳舞，之后耕种速度为 **1.5 倍**，但背负量仍是普通的 10。

加成持续到下一个安息日，届时再去一趟即可延续；找不到礼拜场所的农民则恢复普通水平。以最后一次为准：跳过舞再去祈祷，就会失去跳舞的加成，反过来也一样。

## 危险 <!-- #danger -->

- **惊慌。** 没在战斗的农民挨打后，会从攻击者身边跑开约 15 米，约 5 秒后回去干活。
- **反击。** 农民可以攻击，但很弱（每击伤害 5，生命值 80）。
- **民兵。** [征召农民为民兵](../commands/convert-to-militia.md)能让农民临时变成[民兵](../units/militia.md)参战，战后再变回来。主城可以一次征召所有农民（[征召所有农民为民兵](../commands/conscript-all-peasants.md)）。
- **躲避。** 农民可以[驻守](../commands/garrison.md)在庄园、城堡主楼、城堡或宫殿中（50 个位置）。

![农民在耕种、伐木和搬运，农民活动面板已打开](shot:mech-peasants-at-work)

> **wkbai.** 开启 wkbai 的昼夜或季节后，农民可以在夜间进屋睡觉，农夫则在屋内过冬：见[农民过夜与过冬](peasant-lodging.md)。
