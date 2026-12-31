---
title: 间谍
order: 10
translation-of: 878aab0f2c28
---

# 间谍

<!-- gen:icon -->
![间谍](game:interface/icons/characters/unaligned_spy.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Spy
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 100 食物、50 黄金 |
| 食物消耗 | 1 |
| 生命值 | 120 |
| 护甲 | 5（正面 5、侧面 3.75、背面 0.5） |
| 近战攻击 | 15，每 2 秒一次 |
| 速度 | 3 |
| 视野 | 10（50 米） |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

间谍在敌后活动。他扮成农民四处走动，藏进马车，放火烧建筑，炸开城门，还能把敌方农民拉到你这边。他在[酒馆](../buildings/tavern-wood.md)训练，费用为 100 食物和 50 黄金，生命值 120，能看到 50 米远，但打起来不比农民强多少（每击 15，护甲 5）。

## 能力 <!-- #abilities -->

- **伪装：** 在敌人眼里，间谍总是农民的模样，敌方士兵不会主动攻击他。被敌方的[教士](priest.md)或主教（25 米）、审判官（70 米）、大女祭司（30 米）、大德鲁伊（35 米）或间谍（50 米）看见，他就会暴露，随后人人都会攻击他。等他看不到这些人了，就会重新伪装。侦察骑兵和塔楼识不破他。详见[伪装与间谍](../mechanics/disguises-and-spies.md)。
- **[登上马车](../commands/enter-cart.md)：** 间谍藏进马车，一辆只能藏一人，神不知鬼不觉地随车同行。马车卸货或被毁时，他就会出来。每 4 秒你能瞥见一次马车的位置。
- **[炸开城门](../commands/blow-open-gates.md)：** 在敌方城门旁待 10 秒，就能直接将它摧毁。
- **[刺探步兵](../commands/spy-on-infantry.md)：** 在敌方兵营或战士大厅旁待 5 秒，该玩家的所有步兵就会在地图上短暂显示。
- **[纵火](../commands/arson.md)：** 在敌方建筑旁待 15 秒，把它点燃。
- **[神圣传教](../commands/start-mission.md)：** 你建成[修道院](../buildings/monastery.md)后，每 20 秒，25 米内最近的敌方农民会过来与间谍一起祈祷，然后走到你的修道院，变成你的[弓箭手](archer.md)、[侍从骑兵](mounted-spearman.md)或[长矛兵](spearman.md)（前提是没达到人口上限）。[停止感化敌方农民](../commands/stop-mission.md)可结束传教。

## 克制 <!-- #strong-against -->

- **城门和建筑：** 靠的是手段，不是刀剑。
- **敌方农民：** 传教能把他们变成你的士兵。

## 惧怕 <!-- #weak-against -->

- **神职人员和施法者：** 先被他们识破，接着任何士兵都能要他的命。
- 正面交手，他几乎谁也打不过。

## 训练 / 建造地点 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **训练地点：** [酒馆](../buildings/tavern-wood.md)
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- 除训练它的建筑和费用外，没有其他要求。
<!-- /gen:needs -->

## 后续 <!-- #leads-to -->

<!-- gen:leads -->
- **可转变为或召唤：** [弓箭手](archer.md)、[侍从骑兵](mounted-spearman.md)、[长矛兵](spearman.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [占领](../commands/capture.md)
- [接管马车](../commands/take-cart.md)
- [登上马车](../commands/enter-cart.md)
- [停止](../commands/halt.md)
- [炸开城门](../commands/blow-open-gates.md)
- [刺探步兵](../commands/spy-on-infantry.md)
- [审讯](../commands/interrogate.md)
- [纵火](../commands/arson.md)
- [攻击](../commands/attack.md)
- [上船](../commands/board-vessel.md)
- [驻守](../commands/garrison.md)
- [补充弹药](../commands/resupply.md)
- [逃跑](../commands/run-away.md)
- [移动](../commands/move.md)
- [神圣传教](../commands/start-mission.md)
- [停止感化敌方农民](../commands/stop-mission.md)
<!-- /gen:commands -->

## 提示 <!-- #tips -->

- 大军兵临城下时，正好用[炸开城门](../commands/blow-open-gates.md)打开敌方城门。
- 藏在马车里混进敌方城镇，等它卸货时溜出来。
- 派间谍进去之前，先看看有没有敌方教士：被看见一眼就会暴露。
- 你自己的教士和间谍也能识破敌方间谍；在兵营和城门附近留一个。
