---
title: 死亡蠕龙
order: 10
translation-of: 5f4770f7e4b0
---

# 死亡蠕龙

<!-- gen:icon -->
![死亡蠕龙](game:interface/icons/characters/pagan_infernal_engine.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Infernal Engine
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 400 食物、50 黄金 |
| 食物消耗 | 2 |
| 生命值 | 500 |
| 护甲 | 5（正面 5、侧面 3.75、背面 0.5） |
| 近战攻击 | 20，每 2 秒一次 |
| 远程攻击 | 70，每 5 秒一次，射程 60 米 |
| 对建筑的伤害 | 60 每发 |
| 速度 | 3.5 |
| 视野 | 12（60 米） |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

死亡蠕龙是出自[巨石阵](../buildings/henge.md)的异教战争机器：500 点生命值，三种远程攻击：伤害 70（对建筑 60）的胆石、毒雾和一滩黏液。费用 400 食物和 50 黄金。它行动缓慢（速度 3.5），正面护甲 5，背面几乎没有护甲，而且不下命令就不会开火。

## 训练 / 建造地点 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **训练地点：** [巨石阵](../buildings/henge.md)
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- [死亡蠕龙](../upgrades/infernal-engine.md)
- 仅限异教或中立阵营：建造[教堂](../buildings/church-stone.md)（帝国路线）后按钮消失。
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
- [喷吐胆石](../commands/spit-projectile.md)
- [喷射毒胆汁](../commands/poison-bile.md)
- [喷射黏液](../commands/squirt-ichor.md)
- [补充弹药](../commands/resupply.md)
- [上船](../commands/board-vessel.md)
- [护卫下一个选中的单位](../commands/guard.md)
- [逃跑](../commands/run-away.md)
- [移动](../commands/move.md)
<!-- /gen:commands -->

## 能力 <!-- #abilities -->

三种攻击的射程都是 60 米，都消耗法力条；法力条上限 60，开始时是空的，约每秒自行恢复 1 点。

- **[喷吐胆石](../commands/spit-projectile.md)：** 每发 2 点法力。70 点伤害和 60 点建筑伤害，需扣除护甲。弹着点 8 米内的所有单位，包括你自己的，都受十分之一伤害。
- **[喷射毒胆汁](../commands/poison-bile.md)：** 30 点法力。落点 15 米内的所有单位，不分敌我，每 3 秒失去 10 点生命值，共 8 次（约 24 秒内最多 80 点）。
- **[喷射黏液](../commands/squirt-ichor.md)：** 50 点法力。形成 15 米的一滩黏液，其中的所有人每秒失去 2 点生命值，并慢如爬行（速度 1），持续约 31 秒。
- **恶魔：** 圣焰对它伤害加倍，[驱除恶魔](../commands/exorcism.md)对它有效。

## 克制 <!-- #strong-against -->

下列伤害都是每击或每发的数值，不含研究、经验、高度和编队加成，即攻击力减去受击一侧的护甲（见[战斗](../mechanics/combat.md)）。

- **射程内的一切。** 每发胆石 70：对骑士 58，对[帝国长枪兵](man-at-arms.md) 55。
- **扎堆的部队。** 毒胆汁和黏液无视护甲，能打击整个编队，黏液还会把他们拖在原地，任你用其他武器收拾。
- **建筑：** 每发胆石 60 点建筑伤害。

## 惧怕 <!-- #weak-against -->

- **骑兵和快速部队。** 游戏判定各种骑兵都非常擅长对付它；骑士从正面每击 24，从背后 28。
- **弓箭手和火枪手：** 它没有箭矢护甲，所以一支箭 10 点，一发子弹 15 点。
- **目标附近的己方部队：** 毒胆汁和黏液对敌我一视同仁。

## 提示 <!-- #tips -->

- 让它待在战线后方，并下令开火；它只等命令。
- 先用黏液困住编队，再趁他们爬行时用胆石轰击。
- 别让自己的部队踩进毒胆汁和黏液。
