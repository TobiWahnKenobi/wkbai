---
title: 甲士
order: 10
translation-of: 2e8d399de5f3
---

# 甲士

<!-- gen:icon -->
![甲士](game:interface/icons/characters/unaligned_pikeman.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Pikeman
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 60 食物、30 木材 |
| 食物消耗 | 1 |
| 生命值 | 150 |
| 护甲 | 15（正面 12、侧面 6、背面 1） |
| 近战攻击 | 35，每 2.5 秒一次 |
| 速度 | 3 |
| 视野 | 3（15 米） |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

甲士是帝国一方较重的步兵：生命值 150，每 2.5 秒一击，伤害 35，护甲正面 12、侧面 6、背面 1。费用为 60 食物和 30 木材；[兵营](../buildings/barracks-stone.md)要先有[骑士精神](../upgrades/chivalry.md)（或[大天使雕像](../buildings/michael-statue.md)）才能训练他。他是重步兵，是帝国军队的中流砥柱。

## 克制 <!-- #strong-against -->

- **正面来的重骑兵。** 打[骑士](knight.md)每击 23，只挨 17。对[侍从骑兵](mounted-spearman.md)则是 27 比 13。
- **冲击队列的骑兵。** 重骑兵正面撞上列好队的重步兵，一击之后战马就会惊起退走，除非摆成楔形阵进攻。
- **较轻的步兵。** 打[长矛兵](spearman.md)每击 27，只挨 18；[民兵](militia.md)挨三击就倒。
- **正面来的箭矢。** [弓箭手](archer.md)的箭伤害为 15，穿过 12 点护甲只剩 3。

## 惧怕 <!-- #weak-against -->

- **骑射手和龙骑兵：** 游戏判定它们是他最大的克星。它们跑得比他快（速度 12 比 3），专射他的侧面（护甲 6）和背面（护甲 1）。
- **侧翼和背后。** 骑士从背后每击 28。
- **攻城石弹：** [投石车](mangonel.md)打正面有 18，溅射还会伤到 8 米内的所有人。
- **更强的重步兵：** [太阳战士](pagan-pikeman.md)打他每击 28，只挨 17。

## 训练 / 建造地点 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **训练地点：** [兵营](../buildings/barracks-stone.md)
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- [骑士精神](../upgrades/chivalry.md)
- 仅限帝国或中立阵营：建造[五月柱](../buildings/maypole.md)（异教路线）后按钮消失。
<!-- /gen:needs -->

## 后续 <!-- #leads-to -->

<!-- gen:leads -->
- 无：不解锁任何建筑、单位或研究。
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [占领](../commands/capture.md)
- [接管马车](../commands/take-cart.md)
- [加入编队](../commands/join-formation.md)
- [停止](../commands/halt.md)
- [自由攻击](../commands/aggression.md)
- [坚守阵地](../commands/passivity.md)
- [审讯](../commands/interrogate.md)
- [攻击](../commands/attack.md)
- [驻守](../commands/garrison.md)
- [将士兵转为农民](../commands/military-unit-convert-to-peasant.md)
- [上船](../commands/board-vessel.md)
- [列队](../commands/formation.md)
- [操练](../commands/train.md)
- [从攻城塔登墙](../commands/scale-siege-tower.md)
- [补充弹药](../commands/resupply.md)
- [护卫下一个选中的单位](../commands/guard.md)
- [逃跑](../commands/run-away.md)
- [移动](../commands/move.md)
<!-- /gen:commands -->

## 提示 <!-- #tips -->

- 让甲士摆成[横队](../commands/formation.md)挡在弓箭手前面，攻击和护甲提高五分之一。
- 让队伍正对威胁：正面护甲是背面的 12 倍。
- 他们走得慢（速度 3），追击的事交给骑兵。
- 建造[大天使雕像](../buildings/michael-statue.md)后，你的甲士都会变成[帝国长枪兵](man-at-arms.md)。
