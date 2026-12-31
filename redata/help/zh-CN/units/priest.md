---
title: 教士
order: 10
translation-of: 079456174683
---

# 教士

<!-- gen:icon -->
![教士](game:interface/icons/characters/celestial_priest.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Priest
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 150 食物、150 木材 |
| 食物消耗 | 4 |
| 生命值 | 80 |
| 护甲 | 5（正面 5、侧面 3.75、背面 0.5） |
| 近战攻击 | 15，每 2 秒一次 |
| 速度 | 4 |
| 视野 | 5（25 米） |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

教士是帝国的神职人员，在[教堂](../buildings/church-stone.md)训练，费用为 150 食物和 150 木材。他能让部队伤害翻倍，焚烧恶魔，识破间谍和魅魔，还能让农民干活更卖力。他的生命值只有 80，每击 15，但箭矢几乎伤不了他：他只受四分之一的箭矢伤害。

## 能力 <!-- #abilities -->

- **法力：** 他的法术使用 60 点的法力条，每秒约恢复 1 点。
- **[祝福](../commands/bless.md)**（60 点法力，射程 50 米）：目标及其 20 米内最近的至多 7 名盟友，近战和远程都造成**双倍伤害**，持续 30 秒。祝福还能解除诅咒。奉命[护卫](../commands/guard.md)某个单位的教士，法力足够时会自动祝福它。
- **[驱除恶魔](../commands/exorcism.md)**（15 点法力，射程 70 米）：对一个恶魔单位造成 100 点伤害，由该玩家在目标 10 米内的恶魔单位分担。恶魔单位包括[魅魔](succubus.md)、[大女祭司](high-priestess.md)、[大德鲁伊](arch-druid.md)、各种元素、[弗摩尔巨怪](rock-thrower.md)、[死亡蠕龙](infernal-engine.md)、[蜘蛛恶魔](horde-spewer.md)、[呓语魔群](gibbering-horde.md)、[贝希摩斯巨兽](behemoth.md)和[亚巴顿](abaddon.md)。
- **[焚烧异端](../commands/burn-heretic.md)：** 烧死正在布道的异端者（被魅魔附身的农民），让听他布道的农民恢复自由。不需要法力。
- **识破伪装：** 敌方间谍、魅魔和被附身的农民进入他的视野（25 米），就会失去伪装。
- **神圣庇护：** 他 50 米内的己方单位不受敌方法术影响（魅惑、附身、狂战士之怒）。
- **[祈祷](../commands/pray-at-church.md)：** 让他去一座没人占用的教堂。他在那里祈祷期间，你的农民每运送七次货物，就会到这座教堂祈祷一次，回来后每次能多带 1 单位货物。
- **[祈求正义](../commands/pray-for-righteousness.md)：** 在你的大教堂，或正在召唤大天使的建筑前祈祷，可以加快进度（每 1.1 秒增加 0.3）。

## 克制 <!-- #strong-against -->

- **恶魔和异教施法者：** 一次驱魔就能让落单的[魅魔](succubus.md)失去 100 点生命值（她总共只有 100）。
- **间谍和被附身的农民：** 他能识破他们。
- **弓箭手：** 他们的箭对他只是皮外伤。

## 惧怕 <!-- #weak-against -->

- **任何冲到他面前的士兵**，尤其是骑兵和火枪手（子弹造成全部伤害，只减去他的 5 点护甲）。
- 混在一群恶魔里的恶魔会和同伴分担驱魔伤害，所以每个受的伤都更少。

## 训练 / 建造地点 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **训练地点：** [教堂](../buildings/church-stone.md)
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- 除训练它的建筑和费用外，没有其他要求。
<!-- /gen:needs -->

## 后续 <!-- #leads-to -->

<!-- gen:leads -->
- 无：不解锁任何建筑、单位或研究。
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [占领](../commands/capture.md)
- [停止](../commands/halt.md)
- [驱除恶魔](../commands/exorcism.md)
- [审讯](../commands/interrogate.md)
- [焚烧异端](../commands/burn-heretic.md)
- [祝福](../commands/bless.md)
- [攻击](../commands/attack.md)
- [祈祷](../commands/pray-at-church.md)
- [将士兵转为农民](../commands/military-unit-convert-to-peasant.md)
- [驻守](../commands/garrison.md)
- [上船](../commands/board-vessel.md)
- [祈求正义](../commands/pray-for-righteousness.md)
- [补充弹药](../commands/resupply.md)
- [护卫下一个选中的单位](../commands/guard.md)
- [逃跑](../commands/run-away.md)
- [移动](../commands/move.md)
<!-- /gen:commands -->

## 提示 <!-- #tips -->

- 前锋即将接敌时施放[祝福](../commands/bless.md)；30 秒的双倍伤害足以赢下大多数战斗。
- 迎战异教徒的每支军队都要带一名教士：他能识破魅魔，让她们的法术失效。
- 驱魔要挑落单的恶魔；对付一大群，伤害就摊薄了。
- 让空闲的教士在家里[祈祷](../commands/pray-at-church.md)。
