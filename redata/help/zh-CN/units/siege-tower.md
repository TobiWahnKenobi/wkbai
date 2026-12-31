---
title: 攻城塔
order: 10
translation-of: cb16bbfa7590
---

# 攻城塔

<!-- gen:icon -->
![攻城塔](game:interface/icons/characters/unaligned_Seige_tower.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Siege Tower
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 200 木材 |
| 建造时间 | 30 秒 |
| 食物消耗 | 1 |
| 生命值 | 600 |
| 护甲 | 5（正面 15、侧面 15、背面 15） |
| 近战攻击 | 5，每 2 秒一次 |
| 速度 | 3.5 |
| 视野 | 5（25 米） |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

攻城塔能把步兵送过城墙。由[工兵](sapper.md)花 30 秒建造。它的生命值是 600，关闭时四面护甲都是 15，箭矢对它只有四分之一的伤害。

## 能力 <!-- #abilities -->

- **[将攻城塔靠上城墙](../commands/siege-tower-dock-with-wall.md)：** 指向一段木栅栏或石墙。攻城塔会开过去，打开并面向城墙。如果那一段已有别的攻城塔，它就选 25 米内最近的空闲墙段。
- **打开时**，它不能移动，四面护甲都降到 5。
- **[从攻城塔登墙](../commands/scale-siege-tower.md)：** 步兵逐个爬上打开的攻城塔，在塔前约 10 米处、城墙的另一侧落地。弓箭手、女猎手、火枪手、长矛兵、甲士、黎明女战士、雇佣兵、蛮族战士、工兵和侦察骑兵都能攀登，骑兵不能。只有攻城塔主人的部队才能使用。
- **[关闭攻城塔](../commands/close-siege-tower.md)：** 合上之后，它又能移动。

## 克制 <!-- #strong-against -->

- **城墙：** 不必攻破，就能让部队越过去。

## 惧怕 <!-- #weak-against -->

- **打开时受到的任何攻击**（护甲 5）。
- **重型攻城器械：** 重力抛石机的石弹、火箭和地雷。
- 它自己没有像样的攻击（每击 5）。

## 训练 / 建造地点 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **建造者：** [工兵](sapper.md)（该器械像建筑一样就地组装，完成后即可开动）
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
- [占领](../commands/capture.md)
- [停止](../commands/halt.md)
- [将攻城塔靠上城墙](../commands/siege-tower-dock-with-wall.md)
- [审讯](../commands/interrogate.md)
- [攻击](../commands/attack.md)
- [上船](../commands/board-vessel.md)
- [补充弹药](../commands/resupply.md)
- [逃跑](../commands/run-away.md)
- [移动](../commands/move.md)
- [关闭攻城塔](../commands/close-siege-tower.md)
<!-- /gen:commands -->

## 提示 <!-- #tips -->

- 送人过去之前，先用远程部队肃清墙上的守军。
- 让攀登的士兵一个接一个过去，在城墙另一侧集合后再开战。
- 部队一过完就[关闭攻城塔](../commands/close-siege-tower.md)，恢复它的护甲。
