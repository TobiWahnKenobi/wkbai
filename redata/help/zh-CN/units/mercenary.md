---
title: 雇佣兵
order: 10
translation-of: 8ab09b0dc874
---

# 雇佣兵

<!-- gen:icon -->
![雇佣兵](game:interface/icons/characters/unaligned_mercenary.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Mercenary
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 20 黄金 |
| 生命值 | 120 |
| 护甲 | 8（正面 10、侧面 5、背面 2） |
| 近战攻击 | 25，每 3 秒一次 |
| 速度 | 3 |
| 视野 | 3（15 米） |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

雇佣兵只收黄金（在[酒馆](../buildings/tavern-wood.md)雇用，20 黄金），不吃粮食，食物紧张时很有用。他是重步兵，生命值 120，每 3 秒一击，伤害 25，护甲正面 10、侧面 5、背面 2。他还会放火烧建筑。

## 能力 <!-- #abilities -->

- **[纵火](../commands/arson.md)：** 雇佣兵在敌方建筑旁站上 15 秒，把它点燃；中途被打断就烧不起来。火刚点着时立刻削减 5 点坚固度，之后越烧越旺，还会蔓延到 25 米内的建筑，直到农民把它扑灭。对编队下达这个命令，编队就会散开，每人各放一把火。

## 克制 <!-- #strong-against -->

- **建筑：** 靠的是纵火。他每击对建筑只有 0.1 点伤害，火的威力大得多。
- **轻装步兵：** 打[弓箭手](archer.md)或[火枪手](gunner.md)每击 23。

## 惧怕 <!-- #weak-against -->

- **正规重步兵。** 他每 3 秒对[长矛兵](spearman.md)造成 17 点伤害，长矛兵每 2.5 秒还他 20 点。
- **骑兵：** [骑士](knight.md)每击 19，雇佣兵只能还 13。
- **[大天使](michael.md)、[亚巴顿](abaddon.md)和[贝希摩斯巨兽](behemoth.md)：** 空闲的雇佣兵见了它们就逃。
- 他看得不远（视野 3），走得也慢（速度 3）。

## 训练 / 建造地点 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **训练地点：** [酒馆](../buildings/tavern-wood.md)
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
- [加入编队](../commands/join-formation.md)
- [停止](../commands/halt.md)
- [自由攻击](../commands/aggression.md)
- [坚守阵地](../commands/passivity.md)
- [接管马车](../commands/take-cart.md)
- [进入黑暗传送门](../commands/enter-dark-portal.md)
- [从攻城塔登墙](../commands/scale-siege-tower.md)
- [审讯](../commands/interrogate.md)
- [纵火](../commands/arson.md)
- [攻击](../commands/attack.md)
- [将士兵转为农民](../commands/military-unit-convert-to-peasant.md)
- [驻守](../commands/garrison.md)
- [上船](../commands/board-vessel.md)
- [列队](../commands/formation.md)
- [操练](../commands/train.md)
- [补充弹药](../commands/resupply.md)
- [护卫下一个选中的单位](../commands/guard.md)
- [逃跑](../commands/run-away.md)
- [移动](../commands/move.md)
<!-- /gen:commands -->

## 提示 <!-- #tips -->

- 农场养不起更多士兵时，就雇雇佣兵。
- 主力牵制敌人时，派他们去烧外围的敌方建筑。
- 给他们配上速度更快的单位，帮忙侦察。
