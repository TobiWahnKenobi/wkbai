---
title: 大女祭司
order: 10
translation-of: efb143ebc49c
---

# 大女祭司

<!-- gen:icon -->
![大女祭司](game:interface/icons/characters/pagan_high_priestess.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: High Priestess
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 100 食物、50 黄金 |
| 食物消耗 | 3 |
| 生命值 | 100 |
| 护甲 | 5（正面 5、侧面 3.75、背面 0.5） |
| 近战攻击 | 10，每 2 秒一次 |
| 速度 | 3.6 |
| 视野 | 6（30 米） |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

大女祭司是出自[圣林](../buildings/temple.md)的异教神职人员。她能建造[巨石阵](../buildings/henge.md)，把敌方士兵变成呓语魔群，诅咒敌人，打开黑暗传送门，还能召唤幽灵军团。她不善战斗：100 点生命值，每击伤害 10。

## 训练 / 建造地点 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **训练地点：** [圣林](../buildings/temple.md)
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- 仅限异教或中立阵营：建造[教堂](../buildings/church-stone.md)（帝国路线）后按钮消失。
<!-- /gen:needs -->

## 后续 <!-- #leads-to -->

<!-- gen:leads -->
- **可建造：** [巨石阵](../buildings/henge.md)
- **可转变为或召唤：** [呓语魔群](gibbering-horde.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [占领](../commands/capture.md)
- [建造](../commands/build.md)
- [停止](../commands/halt.md)
- [创造黑暗传送门](../commands/dark-portal.md)
- [审讯](../commands/interrogate.md)
- [烧死不信者](../commands/burn-unbeliever.md)
- [修理（大女祭司）](../commands/high-priestess-repair.md)
- [进入黑暗传送门](../commands/enter-dark-portal.md)
- [变形术：呓语魔群](../commands/summon-gibbering-horde.md)
- [诅咒](../commands/curse.md)
- [攻击](../commands/attack.md)
- [将士兵转为农民](../commands/military-unit-convert-to-peasant.md)
- [驻守](../commands/garrison.md)
- [上船](../commands/board-vessel.md)
- [补充弹药](../commands/resupply.md)
- [护卫下一个选中的单位](../commands/guard.md)
- [逃跑](../commands/run-away.md)
- [移动](../commands/move.md)
- [幽灵军团](../commands/ghost-army.md)
<!-- /gen:commands -->

## 能力 <!-- #abilities -->

她的法术消耗法力条，上限 60，开始时是空的，约每秒自行恢复 1 点，从空到满约需一分钟。补给车不能为它补充。诅咒射程 50 米，变形术 60 米。

- **[建造](../commands/build.md)：** 她能建造[巨石阵](../buildings/henge.md)。[修理（大女祭司）](../commands/high-priestess-repair.md)可帮忙完成在建的巨石阵，每秒 7.5 点；不能修理已建成的巨石阵。
- **[变形术：呓语魔群](../commands/summon-gibbering-horde.md)：** 需要满格法力（60），射程 60 米。目标敌方单位当场死亡，原地出现一群归你所有的[呓语魔群](gibbering-horde.md)，目标每有 10 点生命值就出现一个。人口须有 3 个空位。对农民、弓箭手、长矛兵、甲士、骑士、侦察骑兵、民兵、修士和其他大多数普通士兵有效。
- **[诅咒](../commands/curse.md)：** 45 点法力。目标及其 10 米内最近的 7 个同伴伤害减半，持续 30 秒，并失去祝福。
- **[创造黑暗传送门](../commands/dark-portal.md)：** 60 点法力。打开通往你的一名被附身农民的通道，持续约 120 秒，或直到通过的单位生命值合计达到 1200。需要[秘术院](../buildings/arcanum.md)。
- **[幽灵军团](../commands/ghost-army.md)** 和 **[烧死不信者](../commands/burn-unbeliever.md)**（烧死宣扬异端的农民）。
- **箭矢护甲：** 箭矢和标枪只剩四分之一伤害。
- **法术失效：** 敌人对她 50 米内的单位施放法术，都会失败。

## 克制 <!-- #strong-against -->

- **强大的单个单位。** 变形术能直接杀死骑士或甲士，还为你换来呓语魔群：受害者越强壮，换来的越多。
- **弓箭手：** 她有箭矢护甲，正面护甲又有 5，正面射来的箭毫无作用。

## 惧怕 <!-- #weak-against -->

- **火枪手和骑兵。** 子弹每发 15，骑士每击 24：她很快就会倒下。
- **敌方神职人员。** 如果目标 50 米内有[教士](priest.md)、[修士](monk.md)、[主教](bishop.md)、[审判官](inquisitor.md)、[圣战士](monastic-knight.md)、[大德鲁伊](arch-druid.md)或另一名大女祭司，或者有国王棋子、教堂、修道院、大教堂或神殿，她的法术就会失败，法力也白白浪费。[审判官](inquisitor.md)的圣焰对她伤害加倍，还能驱除她。

## 提示 <!-- #tips -->

- 走异教路线要尽早训练一名：建巨石阵离不开她。
- 攒满法力，留给敌人最好的单位，比如骑士或甲士。
- 让她待在战线后方；她很慢（3.6），容易被追上。
