---
title: 审判官
order: 10
translation-of: 3bec3818ffc0
---

# 审判官

<!-- gen:icon -->
![审判官](game:interface/icons/characters/celestial_Inquisitor.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Inquisitor
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 200 食物、50 黄金 |
| 食物消耗 | 6 |
| 生命值 | 100 |
| 护甲 | 5（正面 5、侧面 3.75、背面 0.5） |
| 近战攻击 | 15，每 2 秒一次 |
| 远程攻击 | 30，每 5 秒一次，射程 70 米 |
| 对建筑的伤害 | 25 每发 |
| 速度 | 4 |
| 视野 | 14（70 米） |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

审判官是出自[大教堂](../buildings/cathedral-stone.md)的帝国猎巫人。他焚烧异端者，驱除和放逐恶魔，还能从 70 米外向敌人投掷圣焰。他有 100 点生命值，正面护甲 5，并有箭矢护甲。

## 训练 / 建造地点 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **训练地点：** [大教堂](../buildings/cathedral-stone.md)
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- 建造[大天使雕像](../buildings/michael-statue.md)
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
- [焚烧异端](../commands/burn-heretic.md)
- [驱除恶魔](../commands/exorcism.md)
- [放逐恶魔](../commands/banish.md)
- [审讯](../commands/interrogate.md)
- [圣焰](../commands/holy-fire.md)
- [祈祷](../commands/pray-at-church.md)
- [祈求正义](../commands/pray-for-righteousness.md)
- [补充弹药](../commands/resupply.md)
- [将士兵转为农民](../commands/military-unit-convert-to-peasant.md)
- [驻守](../commands/garrison.md)
- [上船](../commands/board-vessel.md)
- [护卫下一个选中的单位](../commands/guard.md)
- [逃跑](../commands/run-away.md)
- [移动](../commands/move.md)
<!-- /gen:commands -->

## 能力 <!-- #abilities -->

他的能力消耗自己的法力条，上限 90，约每秒自行恢复 1 点。补给车不能为它补充。

- **[圣焰](../commands/holy-fire.md)：** 每发 15 点法力，满格可发射 6 次。约每 5 秒一发，射程 70 米，需要视线畅通。30 点伤害和 25 点建筑伤害；弹着点 8 米内的单位受十分之一伤害。**对恶魔伤害加倍**。
- **[驱除恶魔](../commands/exorcism.md)：** 15 点法力，射程 70 米，只能对恶魔施放。200 点伤害，由目标 10 米内属于同一玩家的恶魔分摊：落单的恶魔独自承受全部 200 点。
- **[放逐恶魔](../commands/banish.md)：** 射程 50 米，至少需要 20 点法力。恶魔剩余生命值每 17 点消耗 1 点法力；如果法力足够，恶魔会被送回其主人的宫殿。
- **[焚烧异端](../commands/burn-heretic.md)：** 走到宣扬异端的农民跟前，把他烧死。
- **[祈祷](../commands/pray-at-church.md)：** 在教堂进行（虔诚 4：礼拜者带回更多收获）；还可在大教堂 **[祈求正义](../commands/pray-for-righteousness.md)**，为[主教](bishop.md)的神迹积攒虔诚，每名审判官每秒约 0.9。

恶魔包括呓语魔群、魅魔、大女祭司、大德鲁伊、蜘蛛恶魔、死亡蠕龙、弗摩尔巨怪、各种元素、贝希摩斯巨兽和亚巴顿。

## 克制 <!-- #strong-against -->

下列伤害都是每击或每发的数值，不含研究、经验、高度和编队加成，即攻击力减去受击一侧的护甲（见[战斗](../mechanics/combat.md)）。

- **异教施法者和怪物。** 圣焰对[大德鲁伊](arch-druid.md)或蜘蛛恶魔造成 58 点，对[魅魔](succubus.md)或[大女祭司](high-priestess.md) 55 点，就连对贝希摩斯巨兽或亚巴顿也有 35 点。驱除恶魔最多 200 点。
- **弓箭手：** 他有箭矢护甲，正面射来的箭毫无作用。游戏判定他擅长对付弓箭手和攻城器械。

## 惧怕 <!-- #weak-against -->

- **普通士兵。** 他的圣焰对骑士只有 18 点，而他只有 100 点生命值：骑士每击 24，子弹每发 15。
- **法力耗尽：** 发射 6 次之后，每发要再等约 15 秒。

## 提示 <!-- #tips -->

- 派审判官去对付敌方的魅魔、大德鲁伊、大女祭司和怪物；这才是他们的用武之地。
- 把驱除恶魔留给最大的恶魔，或挤在一起的一群。
- 在他前面布置重步兵；他守不住战线。
