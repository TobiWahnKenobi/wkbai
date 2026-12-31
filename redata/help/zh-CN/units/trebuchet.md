---
title: 重力抛石机
order: 10
translation-of: a4452e819bf2
---

# 重力抛石机

<!-- gen:icon -->
![重力抛石机](game:interface/icons/characters/unaligned_trebuchet.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Trebuchet
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 200 食物、500 木材 |
| 建造时间 | 40 秒 |
| 食物消耗 | 2 |
| 生命值 | 300 |
| 护甲 | 5（正面 5、侧面 5、背面 5） |
| 近战攻击 | 5，每 2 秒一次 |
| 远程攻击 | 75，每 12 秒一次，射程 160 米 |
| 对建筑的伤害 | 65 每发 |
| 速度 | 2 |
| 视野 | 12（60 米） |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

重力抛石机是巨大的投石器械：约每 12 秒投出一发石弹，伤害 75（对建筑 65），射程从 20 米到 160 米。在[天文台](../buildings/observatory.md)研究[重力抛石机](../upgrades/trebuchet.md)后，由[工兵](sapper.md)建造，费用为 200 食物和 500 木材，需要 40 秒。这样建造的重力抛石机生命值是 400（表中的 300 属于游戏数据里的另一个版本），四面护甲都是 5，而且**无法移动**。

![重力抛石机正在轰击敌方塔楼](shot:gamedata-trebuchet)

## 能力 <!-- #abilities -->

- **[开火（重力抛石机）](../commands/fire-trebuchet.md)：** 目标在射程外时，它不会靠过去；20 米以内的目标也不会射击。每发石弹还会波及落点 8 米内的所有单位，包括你和盟友的部队：伤害为石弹的十分之一，再减去各自的护甲。
- **弹药：** 满法力条可投四发石弹；法力条每秒约恢复 1 点，在[补给车](supply-wagon.md)附近快得多。所以投完头四发后，大约每 33 秒才有一发。
- **[希腊火](../upgrades/greek-fire.md)和[爆破弹](../upgrades/grapeshot.md)：** 完成这些研究后，它改投火罐或爆破弹，每次耗尽满法力条。希腊火会点燃 10 米内的建筑。
- 箭矢对它只有四分之一的伤害。
- 删除重力抛石机可以收回一半的木材和食物，受损时更少。

## 克制 <!-- #strong-against -->

- **塔楼、要塞和城墙：** 它的 160 米射程比它们更远。
- **其他攻城器械：** 游戏判定这是攻城武器的首选目标。
- **密集的部队：** 正面打[长矛兵](spearman.md)每发 67，打[帝国长枪兵](man-at-arms.md) 60。

## 惧怕 <!-- #weak-against -->

- **骑兵：** [骑士](knight.md)每击 24，它既跑不了，也无法近距离还击。
- **火枪手：** 子弹每发 15。
- **火箭发射车**（200 米）射程比它更远，敌方的重力抛石机则与它相当。

## 训练 / 建造地点 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **建造者：** [工兵](sapper.md)（该器械像建筑一样就地组装，完成后即可开动）
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- [重力抛石机](../upgrades/trebuchet.md)
<!-- /gen:needs -->

## 后续 <!-- #leads-to -->

<!-- gen:leads -->
- 无：不解锁任何建筑、单位或研究。
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [占领](../commands/capture.md)
- [停止](../commands/halt.md)
- [进入黑暗传送门](../commands/enter-dark-portal.md)
- [停止射击](../commands/hold-fire.md)
- [自由射击](../commands/fire-at-will.md)
- [开火（重力抛石机）](../commands/fire-trebuchet.md)
<!-- /gen:commands -->

## 提示 <!-- #tips -->

- 凭借射程，它能在塔楼和要塞够不着的地方摧毁它们。
- 建成后无法移动：让工兵直接建在你要用它的地方，离目标不超过 160 米。
- 留些长矛兵陪着它；面对骑兵，它毫无还手之力。
