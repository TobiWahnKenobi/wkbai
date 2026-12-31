---
title: 圣战士
order: 10
translation-of: 37a2c303dee1
---

# 圣战士

<!-- gen:icon -->
![圣战士](game:interface/icons/characters/celestial_knight_upgrade.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Monastic Knight
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 100 食物、20 黄金 |
| 食物消耗 | 2 |
| 生命值 | 180 |
| 护甲 | 12（正面 16、侧面 9、背面 6） |
| 近战攻击 | 37，每 2.5 秒一次 |
| 速度 | 8.5 |
| 视野 | 4（20 米） |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

圣战士是[圣会堂](../buildings/holy-chapter.md)训练的神圣骑士：生命值 180，每 2.5 秒一击，伤害 37，速度 8.5，各面护甲都不错（正面 16，侧面 9，背面 6），费用为 100 食物和 20 黄金。他是重骑兵，还能治疗友军、对抗恶魔。

## 能力 <!-- #abilities -->

- **[治疗](../commands/monastic-knight-heal.md)：** 每秒消耗 10 点法力，为 5 米内的一名盟友每秒恢复 15 点生命值（研究[外科术](../upgrades/surgery.md)后为 25）。满法力条（30）可治疗三次，共 45 点生命值。伤员痊愈后，他会去找 30 米内最近的下一名受伤盟友。攻城器械和其他需要修理的单位不能这样治疗。
- **自我治疗：** 他空闲、受伤且 30 米内没有敌人时，只要还有法力就会为自己治疗。
- **[驱除恶魔](../commands/exorcism.md)：** 对 70 米内的一个恶魔单位造成 20 点伤害，由目标 10 米内的恶魔同伴分担。消耗 15 点法力。
- **神圣庇护：** 圣战士 50 米内的己方单位不受敌方法术影响（魅惑、附身、狂战士之怒）。他自己也不会被魅惑。
- 法力条每秒约恢复 1 点。

## 克制 <!-- #strong-against -->

- **弓箭手和火枪手：** 打[弓箭手](archer.md)每击 35。
- **攻城器械：** 打[投石车](mangonel.md)每击 32。
- **投射物：** 箭矢很难穿透 16 点护甲（[弓箭手](archer.md)造成 1 点伤害，[黎明女猎手](pagan-archer.md) 4 点）。
- **异教施法者和恶魔**，比如[魅魔](succubus.md)：他打得狠，还能挡住她的法术。

## 惧怕 <!-- #weak-against -->

- **正面列队的长枪：** [太阳战士](pagan-pikeman.md)每击 24；撞上列好的队伍，他一击之后就会退开，除非摆成楔形阵。
- **怪物和巨型单位：** [石元素](stone-elemental-large.md)和[帝国战象](war-elephant.md)都远胜于他。

## 训练 / 建造地点 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **训练地点：** [圣会堂](../buildings/holy-chapter.md)
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- 建造[圣会堂](../buildings/holy-chapter.md)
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
- [将士兵转为农民](../commands/military-unit-convert-to-peasant.md)
- [驻守](../commands/garrison.md)
- [上船](../commands/board-vessel.md)
- [分发口粮（阿托斯男爵，编队）](../commands/artos-formation-supply.md)
- [治疗](../commands/monastic-knight-heal.md)
- [驱除恶魔](../commands/exorcism.md)
- [列队](../commands/formation.md)
- [操练](../commands/train.md)
- [补充弹药](../commands/resupply.md)
- [护卫下一个选中的单位](../commands/guard.md)
- [逃跑](../commands/run-away.md)
- [移动](../commands/move.md)
<!-- /gen:commands -->

## 提示 <!-- #tips -->

- 战斗间隙用[治疗](../commands/monastic-knight-heal.md)为部队疗伤；让他在敌人够不着的地方闲着，他会治好自己。
- 与异教徒作战时让他随军同行：有他在，敌方魅魔的法术就会失效。
- 摆成[楔形阵](../commands/formation.md)冲击弓箭手和攻城器械，第一击有三倍伤害。
