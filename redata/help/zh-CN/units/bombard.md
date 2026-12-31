---
title: 射石炮
order: 10
translation-of: 0060df1fe37a
---

# 射石炮

<!-- gen:icon -->
![射石炮](game:interface/icons/characters/tech_bombard.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Bombard
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 100 食物、100 木材、50 黄金 |
| 食物消耗 | 2 |
| 生命值 | 100 |
| 护甲 | 5（正面 5、侧面 3.5、背面 0.5） |
| 远程攻击 | 45，每 10 秒一次，射程 150 米 |
| 对建筑的伤害 | 50 每发 |
| 速度 | 3.7 |
| 视野 | 12（60 米） |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

射石炮是早期的火炮：伤害 45（对建筑 50），大约每 10 秒一发，射程从 20 米到约 150 米。它需要[射石炮（研究）](../upgrades/gunpowder.md)，一旦走上纯粹的路线就不再提供。它只有 100 点生命值，正面护甲 5，背面几乎没有护甲，并且一开始就处于停止射击状态。

## 训练 / 建造地点 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **训练地点：** [军械库](../buildings/armoury-stone.md)
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- [射石炮（研究）](../upgrades/gunpowder.md)
- 纯粹路线不可用：建造[大天使雕像](../buildings/michael-statue.md)或[柳条人](../buildings/wickerman.md)后按钮消失。
<!-- /gen:needs -->

## 后续 <!-- #leads-to -->

<!-- gen:leads -->
- 无：不解锁任何建筑、单位或研究。
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [占领](../commands/capture.md)
- [停止](../commands/halt.md)
- [停止射击](../commands/hold-fire.md)
- [审讯](../commands/interrogate.md)
- [自由射击](../commands/fire-at-will.md)
- [开火（射石炮）](../commands/fire-bombard.md)
- [上船](../commands/board-vessel.md)
- [补充弹药](../commands/resupply.md)
- [护卫下一个选中的单位](../commands/guard.md)
- [逃跑](../commands/run-away.md)
- [移动](../commands/move.md)
<!-- /gen:commands -->

## 能力 <!-- #abilities -->

- **[开火（射石炮）](../commands/fire-bombard.md)：** 45 点伤害和 50 点建筑伤害，每 8–12 秒一发。它会自动选择约 140 米内的目标，开火距离最远 150 米。打不到 20 米以内的目标。弹着点 8 米内的所有单位，包括你自己的，都受十分之一伤害。
- **弹药：** 3 发。弹药会自行恢复，约每秒 1 点；在[补给车](supply-wagon.md) 25 米内恢复更快（研究[后勤学](../upgrades/logistics.md)后为 50 米）。一发炮弹自行恢复约需 43 秒。
- **[停止射击](../commands/hold-fire.md)：** 它一开始不会开火；要对它下达[自由射击](../commands/fire-at-will.md)，或给它指定目标。
- **箭矢护甲：** 箭矢和标枪只剩四分之一伤害。它爬不上超过 30° 的坡。

## 克制 <!-- #strong-against -->

下列伤害都是每击或每发的数值，不含研究、经验、高度和编队加成，即攻击力减去受击一侧的护甲（见[战斗](../mechanics/combat.md)）。

- **塔楼、要塞和建筑：** 每发 50 点建筑伤害，而且能在它们的射程之外开火。
- **重甲目标。** 一发炮弹对骑士造成 33 点，对[帝国长枪兵](man-at-arms.md) 30 点，对箭矢毫无作用的[贝希摩斯巨兽](behemoth.md)或[亚巴顿](abaddon.md)仍有 20 点。
- **弓箭手：** 正面射来的箭伤不了它。

## 惧怕 <!-- #weak-against -->

- **骑兵和一切靠近它的敌人。** 20 米以内它无法开火；骑士每击 24，而它只有 100 点生命值。游戏判定各种骑兵和步兵都擅长对付它。
- **火枪手：** 每发子弹 15 点。

## 提示 <!-- #tips -->

- 从安全距离轰击塔楼和要塞。
- 带上[补给车](supply-wagon.md)：三发炮弹很快打完，靠自行恢复太慢。
- 用长枪兵或长矛兵保护它，防备骑兵。
