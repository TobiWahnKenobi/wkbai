---
title: 大德鲁伊
order: 10
translation-of: 7f581ea970e1
---

# 大德鲁伊

<!-- gen:icon -->
![大德鲁伊](game:interface/icons/characters/Pagan_Arch_Druid.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Arch Druid
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 250 食物、150 黄金 |
| 食物消耗 | 3 |
| 生命值 | 60 |
| 护甲 | 5（正面 2、侧面 0、背面 0） |
| 近战攻击 | 10，每 2 秒一次 |
| 速度 | 5 |
| 视野 | 7（35 米） |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

大德鲁伊是出自[月亮神殿](../buildings/black-mass.md)的高阶异教施法者，每名玩家只能有一个。他能从树木、岩石和黄金中唤醒元素，把敌人变成树，缠绕或诅咒敌人，还能让你的部队不惧箭矢。他不善战斗：60 点生命值，正面护甲 2，每击伤害 10。

## 训练 / 建造地点 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **训练地点：** [月亮神殿](../buildings/black-mass.md)
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- 仅限异教或中立阵营：建造[教堂](../buildings/church-stone.md)（帝国路线）后按钮消失。
<!-- /gen:needs -->

## 后续 <!-- #leads-to -->

<!-- gen:leads -->
- **可转变为或召唤：** [木元素](wood-elemental.md)、[石元素](stone-elemental-large.md)、[金元素](gold-elemental-large.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [唤醒木元素](../commands/awaken-wood-elemental.md)
- [唤醒石元素](../commands/awaken-stone-elemental.md)
- [唤醒金元素](../commands/awaken-gold-elemental.md)
- [绿生术](../commands/greengrow.md)
- [树皮肌肤](../commands/barkskin.md)
- [缠绕](../commands/entangle.md)
- [占领](../commands/capture.md)
- [停止](../commands/halt.md)
- [创造黑暗传送门](../commands/dark-portal.md)
- [审讯](../commands/interrogate.md)
- [烧死不信者](../commands/burn-unbeliever.md)
- [修理（大女祭司）](../commands/high-priestess-repair.md)
- [进入黑暗传送门](../commands/enter-dark-portal.md)
- [诅咒](../commands/curse.md)
- [攻击](../commands/attack.md)
- [将士兵转为农民](../commands/military-unit-convert-to-peasant.md)
- [驻守](../commands/garrison.md)
- [上船](../commands/board-vessel.md)
- [补充弹药](../commands/resupply.md)
- [护卫下一个选中的单位](../commands/guard.md)
- [逃跑](../commands/run-away.md)
- [移动](../commands/move.md)
<!-- /gen:commands -->

## 能力 <!-- #abilities -->

他的法术消耗法力条，上限 200，开始时是空的，约每秒自行恢复 1 点，从空到满约需 190 秒。补给车不能为它补充。法术射程 70 米。他唤醒的元素只要还活着，就会拖慢法力恢复：木元素减慢四分之一，石元素减慢三分之一，金元素减慢一半。有 4 个木元素或 2 个金元素时，恢复完全停止。

- **[唤醒木元素](../commands/awaken-wood-elemental.md)：** 75 点法力，可对任意一棵树施放。树在 15 秒内逐渐缩小，变成[木元素](wood-elemental.md)：200 点生命值，每击伤害 40，各面护甲 15，速度 5。不需要任何建筑。
- **[唤醒石元素](../commands/awaken-stone-elemental.md) / [唤醒金元素](../commands/awaken-gold-elemental.md)：** 对石矿或金矿施放，矿藏随之耗尽。消耗等于其中剩余的石料或黄金，所以储量为 200 的满矿需要满格法力。矿藏越大，元素越大：满矿唤醒的元素有 500 点生命值，每击伤害 100。需要[秘术院](../buildings/arcanum.md)。
- **[绿生术](../commands/greengrow.md)：** 100 点法力，射程 35 米。把一个敌方单位及其 7 米内最多 3 个同伴变成树。需要[柳条人](../buildings/wickerman.md)。蜘蛛恶魔、死亡蠕龙、贝希摩斯巨兽、亚巴顿和大德鲁伊本身不受影响。
- **[缠绕](../commands/entangle.md)：** 射程 70 米。目标 20 米内的敌方单位立刻动弹不得，每 3 秒失去 4 点生命值。走进这片区域的单位也会被缠住。持续 30 秒；脱离区域的单位可恢复行动。
- **[树皮肌肤](../commands/barkskin.md)：** 对 70 米内的己方单位施放，它 20 米内的单位也会受益。20 秒内，箭矢和标枪对它们只造成四分之一伤害。每个单位消耗 5 点法力，但法力条至少要有 150 点才能施放。每个单位每局只能受益一次。
- **[诅咒](../commands/curse.md)：** 45 点法力。目标及其 10 米内最近的 7 个同伴，近战和远程伤害都减半，持续 30 秒。它还会解除祝福。
- **[创造黑暗传送门](../commands/dark-portal.md)：** 60 点法力。在他前方 10 米处打开一条通道，通往你的一名被附身的农民（由[魅魔](succubus.md)制造），该农民会变成出口。通道开启约 120 秒，或直到通过的单位生命值合计达到 1200。需要[秘术院](../buildings/arcanum.md)。
- **[烧死不信者](../commands/burn-unbeliever.md)：** 走到正在宣扬异端的农民跟前，把他烧死。
- **法术失效：** 敌人对他 50 米内的单位施放诅咒、缠绕、附身和召唤，都会失败。

大德鲁伊一死，他的元素就会变回原形：木元素变回树，石元素和金元素变成小堆石料或黄金。

## 克制 <!-- #strong-against -->

- **密集的大军。** 缠绕和绿生术可作用于成群的敌人，诅咒能让整支方队伤害减半。
- **攻城器械和慢速部队：** 它们逃不出缠绕；游戏判定他擅长对付攻城器械。
- **弓箭手：** 可以给自己的部队施放树皮肌肤，他自己也有箭矢护甲，一支箭只能伤他约 2 点。

## 惧怕 <!-- #weak-against -->

- **一切能靠近他的敌人。** 他只有 60 点生命值和 2 点护甲：骑士每击 27，火枪手的子弹 18。
- **火枪手和骑兵：** 子弹无视他的箭矢护甲，骑兵则会赶在他施法之前冲到面前。
- **敌方神职人员。** 如果目标 50 米内有[教士](priest.md)、[主教](bishop.md)、国王棋子、教堂或神殿，诅咒和缠绕就会失败，法力也白白浪费。[审判官](inquisitor.md)的圣焰对他伤害加倍，还能驱除他。

## 提示 <!-- #tips -->

- 你只能有一个大德鲁伊：把他留在战线后方，别进入火枪手的射程。
- 尽早唤醒木元素：它最便宜，也不需要研究。
- 先缠住敌人，再趁他们动弹不得时射击或冲锋。
- 绿生术与石元素、金元素和传送门法术所需的建筑互相排斥（建了[柳条人](../buildings/wickerman.md)就不能建[秘术院](../buildings/arcanum.md)，反之亦然）：你得选定一条路线。
