---
title: 补给车
order: 10
translation-of: 69f1cf69dbd0
---

# 补给车

<!-- gen:icon -->
![补给车](game:interface/icons/characters/unaligned_supply_wagon.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Supply Wagon
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 100 食物、150 木材 |
| 食物消耗 | 1 |
| 生命值 | 100 |
| 护甲 | 5（正面 5、侧面 3.75、背面 0.5） |
| 近战攻击 | 5，每 2 秒一次 |
| 速度 | 3.3 |
| 视野 | 5（25 米） |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

补给车既是战地医院，也是弹药车。它用你的食物治疗周围的伤兵，为他们补充法力条，还能收集资源袋。费用为 100 食物和 150 木材，生命值 100，速度慢（3.3）；和其他车辆一样，它不能进入森林和岩石地带。箭矢伤不了它多少：只有四分之一的伤害。

## 能力 <!-- #abilities -->

- **[分发口粮（补给车）](../commands/supply.md)：** 补给车开到受伤的盟友身边，然后每秒为 30 米内的每个受伤盟友恢复 5 点生命值（研究[外科术](../upgrades/surgery.md)后约为 8）。每次治疗消耗你 1 食物。附近没有伤员或食物用完时，它就停下来。攻城器械、各种元素和其他无法治疗的单位会被跳过。
- **[分发口粮（编队）](../commands/formation-supply.md)：** 效果相同，对象是你某个编队中的所有伤员。
- **补给：** 25 米内的己方单位（研究[后勤学](../upgrades/logistics.md)后为 50 米）每 5 秒额外恢复 10 点法力，弓箭手、火枪手和攻城器械的弹药因此补充得快得多。奉命[补充弹药](../commands/resupply.md)的单位会走到补给车 10 米内，并在那里接受治疗。
- **[拾取资源袋（补给车）](../commands/supply-wagon-pick-up-sack.md)：** 装上资源袋里的货物（最多 800），运到存放点。
- **护卫时**，它会治疗所护卫单位 15 米内的受伤盟友。

## 克制 <!-- #strong-against -->

- 战斗中一无所长（每击 5）。

## 惧怕 <!-- #weak-against -->

- **任何士兵**，尤其是骑兵。它很容易得手，重骑兵把它视为最佳目标之一。
- **攻城器械**也把它视为最佳目标。

## 训练 / 建造地点 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **训练地点：** [仓库](../buildings/warehouse-stone.md)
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
- [审讯](../commands/interrogate.md)
- [分发口粮（编队）](../commands/formation-supply.md)
- [分发口粮（补给车）](../commands/supply.md)
- [上船](../commands/board-vessel.md)
- [拾取资源袋（补给车）](../commands/supply-wagon-pick-up-sack.md)
- [补充弹药](../commands/resupply.md)
- [运送资源（到建筑）](../commands/deliver-resources-to-deliverable-building.md)
- [护卫下一个选中的单位](../commands/guard.md)
- [逃跑](../commands/run-away.md)
- [移动](../commands/move.md)
<!-- /gen:commands -->

## 提示 <!-- #tips -->

- 远征时，把补给车停在编队正后方，士兵就不用走回家疗伤，也不会用光箭矢。
- 留意食物：每恢复一点生命值都要消耗食物。
- 派几名长矛兵保护它；在远离家乡的地方失去它，军队就没法治疗了。
