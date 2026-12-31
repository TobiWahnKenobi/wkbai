---
title: 民兵
order: 10
translation-of: 574bcabdf17f
---

# 民兵

<!-- gen:facts -->
```facts
blueprint: Militia
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 75 食物 |
| 生命值 | 80 |
| 护甲 | 10（正面 7、侧面 2、背面 0） |
| 近战攻击 | 20，每 2 秒一次 |
| 速度 | 4 |
| 视野 | 5（25 米） |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

民兵就是拿起武器的农民。[征召农民](../commands/convert-to-militia.md)就能得到民兵：农民走到最近的庄园或[村庄](../buildings/village-wood.md)领取武器，不花任何资源。民兵不消耗食物。他们的生命值是 80，每 2 秒一击，伤害 20，护甲正面 7（侧面 2，背面没有），算作重步兵；但只能抵挡袭扰，挡不住真正的军队。他们不会自己回去干活。

## 能力 <!-- #abilities -->

- **[恢复为农民](../commands/convert-to-peasant.md)：** 指向你自己的庄园或村庄。民兵走过去，等 2 秒，就变回农民。

## 克制 <!-- #strong-against -->

- **袭扰部队和轻装步兵：** 打[弓箭手](archer.md)每击 18，打[万达瓦蛮族战士](vandavar.md)每击 15。
- **农民和其他平民：** 他们几乎没有护甲。

## 惧怕 <!-- #weak-against -->

- **真正的士兵。** [长矛兵](spearman.md)打民兵每击 23，只挨 12；[骑士](knight.md)四击就能杀死一个。
- **背后：** 护甲为 0。
- 空闲的民兵见到[大天使](michael.md)、[亚巴顿](abaddon.md)和[贝希摩斯巨兽](behemoth.md)就逃。

## 训练 / 建造地点 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **来源：** [征召农民为民兵](../commands/convert-to-militia.md)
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
- [审讯](../commands/interrogate.md)
- [恢复为农民](../commands/convert-to-peasant.md)
- [攻击](../commands/attack.md)
- [驻守](../commands/garrison.md)
- [列队](../commands/formation.md)
- [补充弹药](../commands/resupply.md)
- [护卫下一个选中的单位](../commands/guard.md)
- [逃跑](../commands/run-away.md)
- [移动](../commands/move.md)
<!-- /gen:commands -->

## 提示 <!-- #tips -->

- 城镇遭到攻击时征召他们，事后用[恢复为农民](../commands/convert-to-peasant.md)让他们回去干活。
- 多一个农民拿武器，就少一个农民采集，所以越快结束越好。
- 他们也能像其他重步兵那样[列队](../commands/formation.md)；摆成横队会更耐打一些。
