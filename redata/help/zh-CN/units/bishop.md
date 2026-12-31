---
title: 主教
order: 10
translation-of: 6d7cf7e31c67
---

# 主教

<!-- gen:icon -->
![主教](game:interface/icons/characters/celestial_bishop.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Bishop
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 200 食物、50 黄金 |
| 食物消耗 | 5 |
| 生命值 | 100 |
| 护甲 | 5（正面 5、侧面 3.75、背面 0.5） |
| 近战攻击 | 20，每 2 秒一次 |
| 速度 | 4 |
| 视野 | 5（25 米） |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

主教是出自[大教堂](../buildings/cathedral-stone.md)的高阶帝国神职人员。他能降下神迹：幻象、失明、瘟疫、寒冬、闪电、天堂之怒、地震，以及坠落的苦艾之星。他有 100 点生命值，正面护甲 5，每击伤害 20，并有箭矢护甲。

## 训练 / 建造地点 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **训练地点：** [大教堂](../buildings/cathedral-stone.md)
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- 建造[大教堂](../buildings/cathedral-stone.md)
<!-- /gen:needs -->

## 后续 <!-- #leads-to -->

<!-- gen:leads -->
- 无：不解锁任何建筑、单位或研究。
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [占领](../commands/capture.md)
- [幻象](../commands/inflict-vision.md)
- [降下失明](../commands/inflict-blindness.md)
- [降下瘟疫](../commands/inflict-plague.md)
- [降下芬布尔之冬](../commands/inflict-fimblewinter.md)
- [降下闪电](../commands/inflict-lightning.md)
- [降下天堂之怒](../commands/inflict-firestorm.md)
- [降下地震](../commands/inflict-earthquake.md)
- [降下苦艾之星](../commands/inflict-wormwood.md)
- [停止](../commands/halt.md)
- [审讯](../commands/interrogate.md)
- [攻击](../commands/attack.md)
- [祈祷](../commands/pray-at-church.md)
- [祈求正义](../commands/pray-for-righteousness.md)
- [驻守](../commands/garrison.md)
- [补充弹药](../commands/resupply.md)
- [上船](../commands/board-vessel.md)
- [护卫下一个选中的单位](../commands/guard.md)
- [逃跑](../commands/run-away.md)
- [移动](../commands/move.md)
<!-- /gen:commands -->

## 能力 <!-- #abilities -->

**力量从何而来。** 神迹不消耗主教自己的法力，而是消耗你所有大教堂的虔诚（盟友的大教堂也算在内）；每次施放都会同时扣减所有大教堂的虔诚。每座大教堂起初能存 100 点虔诚，研究[十字军东征](../upgrades/crusade.md)后为 400，研究[猎巫](../upgrades/malleus-maleficarum.md)后为 1000，建成[大天使雕像](../buildings/michael-statue.md)后为 1200。研究十字军东征后，每座大教堂约每秒自行恢复 0.7。主教在大教堂 **[祈求正义](../commands/pray-for-righteousness.md)**，每人每秒约增加 0.5，研究十字军东征之前也有效。神迹射程 100 米（失明为 200 米）。

- **[幻象](../commands/inflict-vision.md)：** 100。让你看到目标所属玩家的所有军事单位。
- **[降下失明](../commands/inflict-blindness.md)：** 400，需先研究十字军东征。目标 5 米内的单位和建筑 45 秒内什么也看不见。
- **[降下瘟疫](../commands/inflict-plague.md)：** 300，需先研究十字军东征。目标和 20 米内最多 13 个单位每 3 秒失去 5–15 点生命值，持续 30 秒。也可能殃及己方单位。
- **[降下芬布尔之冬](../commands/inflict-fimblewinter.md)：** 300，需先研究猎巫。30 米内的所有单位，不分敌我，原地冻结 60 秒。
- **[降下闪电](../commands/inflict-lightning.md)：** 700，需要大天使雕像。被击中的单位失去 400 点生命值；12 米内的单位最多失去 480 点，越近越多。被击中的建筑会起火。
- **[降下天堂之怒](../commands/inflict-firestorm.md)：** 1000，需先研究猎巫。16 秒内，30 米内的所有单位每 2 秒失去 8 点生命值（共 64 点），20 米内的建筑可能起火。
- **[降下地震](../commands/inflict-earthquake.md)：** 900，需先研究猎巫。50 米内的所有单位和建筑失去 30–120 点生命值和 200–420 点坚固度。
- **[降下苦艾之星](../commands/inflict-wormwood.md)：** 1000，需要大天使雕像。一颗星辰坠落在目标附近：20 米内的建筑被砸毁，10 米内的单位失去约 250 点生命值，30 米内的所有单位随机失去一部分生命值，甚至全部。
- **[祈祷](../commands/pray-at-church.md)：** 在教堂进行；去那里做礼拜的农民会带回更多收获（虔诚 3）。
- **法术失效：** 敌人对他 50 米内的单位施放诅咒、缠绕和附身，都会失败。

> **wkbai。** 闪电只会轻伤建筑（坚固度的 6%），但仍会点燃它；在原版游戏中，它固定造成 350 点。

## 克制 <!-- #strong-against -->

- **密集的大军和城镇。** 地震、苦艾之星、瘟疫和天堂之怒会打击一大片范围内的一切，无视护甲。
- **弓箭手：** 他有箭矢护甲，正面护甲又有 5，正面射来的箭毫无作用。游戏判定他擅长对付弓箭手和攻城器械。

## 惧怕 <!-- #weak-against -->

下列伤害都是每击或每发的数值，不含研究、经验、高度和编队加成，即攻击力减去受击一侧的护甲（见[战斗](../mechanics/combat.md)）。

- **骑兵和火枪手。** 骑士每击 24，子弹每发 15；他只有 100 点生命值。
- **时间。** 强大的神迹需要研究、大天使雕像和大量祈祷。
- **混战：** 瘟疫、芬布尔之冬、闪电、地震和苦艾之星也会伤到范围内的己方单位。

## 提示 <!-- #tips -->

- 整局都让一两名主教在大教堂祈祷：虔诚就是这样积攒起来的。
- 在两军交锋之前出手，趁范围内只有敌人。
- 让主教远远待在战线后方：100 点生命值撑不了多久。
