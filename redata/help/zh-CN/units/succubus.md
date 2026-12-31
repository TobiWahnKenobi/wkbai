---
title: 魅魔
order: 10
translation-of: 80f8b0ba334f
---

# 魅魔

<!-- gen:icon -->
![魅魔](game:interface/icons/characters/pagan_succubus.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Succubus
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 100 食物、50 黄金 |
| 食物消耗 | 2 |
| 生命值 | 100 |
| 护甲 | 5（正面 5、侧面 3.75、背面 0.5） |
| 近战攻击 | 15，每 2 秒一次 |
| 速度 | 3.6 |
| 视野 | 5（25 米） |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

魅魔是异教的蛊惑者，在[巨石阵](../buildings/henge.md)训练，费用为 100 食物和 50 黄金。她扮成农妇四处走动，夺走敌方士兵，让他们陷入狂暴，还能把农民变成异端者。她的生命值是 100，每击 15，不会显示在小地图上。

## 能力 <!-- #abilities -->

- **法力：** 她的法术使用 60 点的法力条，每秒约恢复 1 点。所有法术射程都是 50 米，施放 4 秒后生效。
- **[魅惑](../commands/charm.md)**（45 点法力）：一名敌方士兵永远归你所有。大多数部队都能魅惑，骑士也不例外；神圣单位、神职人员、大天使、各种元素、魅魔和亡灵军团不行。
- **[狂战士之怒](../commands/make-baresark.md)**（60 点法力）：她附近至多四名士兵（离目标最近的优先）陷入狂暴，持续 50 秒。他们脱离主人控制，不分敌我地攻击周围所有单位，生命值、伤害和攻击速度提高四分之一，护甲则降低四分之一。之后他们回归原主。哪一方的士兵都可能中招，所以让自己的部队离远点。农民不会陷入狂暴。
- **[附身](../commands/possess.md)**（需要满法力条）：一名敌方农民归你所有，外表仍是农民。他可以[散布异端](../commands/become-heretic.md)：50 米内的敌方农民会停下工作，跪在他周围，直到教士把他烧死。
- **[亵渎](../commands/desecrate.md)：** 站在敌方[大教堂](../buildings/cathedral-stone.md)旁，吸走它为神迹积攒的法力。
- **伪装：** 敌方的[教士](priest.md)、主教、审判官、大女祭司、大德鲁伊或间谍看见她，她就会暴露；等他们都看不见她了，她又会重新伪装。
- **法术失效：** 目标 50 米内有其己方的神圣单位或宗教建筑（教士、修士、圣战士、大德鲁伊、教堂、大教堂、修道院等）时，法术就会失败，法力照样消耗。

## 克制 <!-- #strong-against -->

- **昂贵的敌方士兵：** 她能在 50 米外逐个魅惑。
- **密集的敌方部队：** 狂战士之怒会让他们自相残杀。
- **敌方经济：** 靠被附身的农民和异端邪说来破坏。

## 惧怕 <!-- #weak-against -->

- **神职人员：** 他们会识破她，使她的法术失效；驱魔对她造成 100 点伤害，足以杀死一个魅魔。
- **任何冲到她面前的士兵：** 她只有 100 点生命值和 5 点护甲。

## 训练 / 建造地点 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **训练地点：** [巨石阵](../buildings/henge.md)
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- 仅限异教或中立阵营：建造[教堂](../buildings/church-stone.md)（帝国路线）后按钮消失。
<!-- /gen:needs -->

## 后续 <!-- #leads-to -->

<!-- gen:leads -->
- 无：不解锁任何建筑、单位或研究。
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [占领](../commands/capture.md)
- [亵渎](../commands/desecrate.md)
- [停止](../commands/halt.md)
- [进入黑暗传送门](../commands/enter-dark-portal.md)
- [审讯](../commands/interrogate.md)
- [狂战士之怒](../commands/make-baresark.md)
- [附身](../commands/possess.md)
- [攻击](../commands/attack.md)
- [将士兵转为农民](../commands/military-unit-convert-to-peasant.md)
- [驻守](../commands/garrison.md)
- [上船](../commands/board-vessel.md)
- [魅惑](../commands/charm.md)
- [补充弹药](../commands/resupply.md)
- [护卫下一个选中的单位](../commands/guard.md)
- [逃跑](../commands/run-away.md)
- [移动](../commands/move.md)
<!-- /gen:commands -->

## 提示 <!-- #tips -->

- [魅惑](../commands/charm.md)敌方最好的单位，但要挑远离教士和教堂的。
- 对着敌军中央施放[狂战士之怒](../commands/make-baresark.md)，让自己的人先躲开。
- 附身敌方城镇边缘的农民，让他们去布道。
- 想制住魅魔，就让教士随军：她瞒不过他，在他附近法术也会失效。
