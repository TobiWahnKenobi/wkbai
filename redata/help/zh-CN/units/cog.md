---
title: 柯克船
order: 10
translation-of: 11258b803fbc
---

# 柯克船

<!-- gen:icon -->
![柯克船](game:interface/icons/characters/unaligned_cog.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Cog
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 25 食物、150 木材、10 黄金 |
| 食物消耗 | 1 |
| 生命值 | 700 |
| 护甲 | 5（正面 25、侧面 10、背面 5） |
| 近战攻击 | 20，每 2 秒一次 |
| 速度 | 6 |
| 视野 | 15（75 米） |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

柯克船是运输船：载着部队、马车和攻城器械渡水，也能在码头之间运货。它有 700 点生命值，护甲船头 25、侧舷 10、船尾 5，没有武器。在[码头](../buildings/dock-wood.md)建造，费用 25 食物、150 木材和 10 黄金。

## 训练 / 建造地点 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **训练地点：** [码头](../buildings/dock-wood.md)
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- 除训练它的建筑和费用外，没有其他要求。
<!-- /gen:needs -->

## 后续 <!-- #leads-to -->

<!-- gen:leads -->
- 无：不解锁任何建筑、单位或研究。
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [停止](../commands/halt.md)
- [运送资源（柯克船，目的码头）](../commands/cog-set-up-drop-off-dock.md)
- [修理（在码头）](../commands/docking.md)
- [搭载下一个选中的单位](../commands/pick-up-passenger.md)
- [下船](../commands/unload-passengers.md)
- [护卫下一个选中的单位](../commands/guard.md)
- [移动](../commands/move.md)
<!-- /gen:commands -->

## 能力 <!-- #abilities -->

- **乘客。** 它能载 40：士兵或骑兵各算 1，马车算 3，攻城锤、射石炮或炸药车各算 5。其他船只、大天使和亚巴顿不能登船。
  - **[上船](../commands/board-vessel.md)**（对单位下令）或 **[搭载下一个选中的单位](../commands/pick-up-passenger.md)**（对柯克船下令）：单位在 6 米内登船；柯克船会等待最远 40 米外的登船者。
  - **[下船](../commands/unload-passengers.md)：** 每名乘客都被放到最近的陆地上。柯克船必须紧靠部队能行走的陆地。
  - **沉没。** 柯克船在海上沉没时，船上所有人都会淹死；在岸边沉没时，他们会被送上岸。
- **[运送资源（柯克船，目的码头）](../commands/cog-set-up-drop-off-dock.md)：** 海上补给线。柯克船在你的码头等到有 50 或更多货物，装上最多 500，运往该码头的海外目的码头（或最近的、有道路通往宫殿的己方码头），如此往复。
- **[修理（在码头）](../commands/docking.md)：** 在己方码头 25 米内，每秒修复 10 点生命值，每秒消耗 1 木材。

## 克制 <!-- #strong-against -->

- 无：它没有攻击能力。

## 惧怕 <!-- #weak-against -->

下列伤害都是每击或每发的数值，不含研究、经验、高度和编队加成，即攻击力减去受击一侧的护甲（见[战斗](../mechanics/combat.md)）。

- **战船。** [加莱塞战船](bombard-boat.md)的炮弹对船头造成 25 点，对侧舷 40 点；[火船](fire-boat.md)每支箭对侧舷造成 20 点，每 2 秒三支。
- **船上的炸药车：** 一旦爆炸，柯克船就会被毁。

## 提示 <!-- #tips -->

- 先用战船肃清水面，再派出满载的柯克船。
- 让船头对着敌人：正面护甲 25，侧面只有 10。
- 在平坦开阔的岸边登陆，否则部队下不了船。
