---
title: 卡拉克帆船
order: 10
translation-of: bbc892ecab4a
---

# 卡拉克帆船

<!-- gen:icon -->
![卡拉克帆船](game:interface/icons/characters/unaligned_Mangonel_Boat.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Mangonel Boat
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 600 木材、70 黄金 |
| 食物消耗 | 3 |
| 生命值 | 600 |
| 护甲 | 15（正面 19、侧面 19、背面 19） |
| 近战攻击 | 20，每 2 秒一次 |
| 远程攻击 | 35，每 8 秒一次，射程 150 米 |
| 对建筑的伤害 | 25 每发 |
| 速度 | 6 |
| 视野 | 20（100 米） |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

卡拉克帆船是装有投石机的战船：生命值 600，四面护甲都是 19，约每 8 秒投出一发石弹，伤害 35（对建筑 25），射程从 15 米到 150 米。它在[码头](../buildings/dock-wood.md)建造，费用为 600 木材和 70 黄金。它不能载人。

## 能力 <!-- #abilities -->

- **[开火（投石车）](../commands/fire-mangonel.md)：** 石弹永远用不完。每发石弹还会波及落点 8 米内的所有单位，包括你和盟友的部队：伤害为石弹的十分之一，再减去各自的护甲。
- **[修理（在码头）](../commands/docking.md)：** 受损的卡拉克帆船停靠你或盟友的码头，每秒修复 10 点生命值，每次耗费 1 木材，直到完好如初。

## 克制 <!-- #strong-against -->

- **岸边的建筑和部队：** 能从 150 米外开火，多数塔楼够不着它。
- **岸上的弓箭手：** 箭矢很难穿透 19 点护甲。

## 惧怕 <!-- #weak-against -->

- **近处的敌方火力：** 15 米以内的目标它打不到。
- 它不善于贴身接战：近战一击只有 20。

## 训练 / 建造地点 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **训练地点：** [码头](../buildings/dock-wood.md)
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- 建造[秘术院](../buildings/arcanum.md)或建造[军械库](../buildings/armoury-stone.md)
<!-- /gen:needs -->

## 后续 <!-- #leads-to -->

<!-- gen:leads -->
- 无：不解锁任何建筑、单位或研究。
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [停止](../commands/halt.md)
- [停止射击](../commands/hold-fire.md)
- [自由射击](../commands/fire-at-will.md)
- [开火（投石车）](../commands/fire-mangonel.md)
- [护卫下一个选中的单位](../commands/guard.md)
- [修理（在码头）](../commands/docking.md)
- [移动](../commands/move.md)
<!-- /gen:commands -->

## 提示 <!-- #tips -->

- 用它在敌方射程之外轰击岸边的建筑。
- 两次进攻之间，把它开回码头修理。
- 己方部队在滩头作战时，当心溅射伤害。
