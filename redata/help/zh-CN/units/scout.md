---
title: 侦察骑兵
order: 10
translation-of: f238741e37e9
---

# 侦察骑兵

<!-- gen:icon -->
![侦察骑兵](game:interface/icons/characters/unaligned_scout.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Scout
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 60 食物 |
| 食物消耗 | 1 |
| 生命值 | 50 |
| 护甲 | 5（正面 1、侧面 0、背面 0） |
| 近战攻击 | 4，每 2 秒一次 |
| 速度 | 8 |
| 视野 | 20（100 米） |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

侦察骑兵负责探路。他跑得快（速度 8），能看到 100 米远（视野 20），在步兵和骑兵中看得最远；但生命值只有 50，每击 4。他在[贸易站](../buildings/trading-post.md)训练，费用为 60 食物。他能爬上其他单位爬不了的山坡。

## 能力 <!-- #abilities -->

- **[侦察](../commands/recon.md)：** 侦察骑兵自行探索，朝敌方探索得最少的基地前进。一旦被敌方的塔楼、要塞、城门、主城、弓箭手或轻骑兵发现，他就后退 100 米另寻他路，并避开曾经受惊的地方。生命值不足一半时，如果你有补给车或修道院，他会回来治疗。
- **[停止探索](../commands/stop-recon.md)：** 把他交还给你指挥。
- **警报：** 不在自行探索时，他一看见敌方士兵就会发出警报。他识不破间谍的伪装。
- **[望远镜](../upgrades/telescope.md)：** 完成这项研究后（在[天文台](../buildings/observatory.md)，100 黄金），站定的侦察骑兵会举起望远镜，视野翻倍，达到 200 米。

## 克制 <!-- #strong-against -->

- 战斗中一无所长。

## 惧怕 <!-- #weak-against -->

- **一切敌人。** 轻骑兵把侦察骑兵当作理想目标，跑得还比他快。
- **塔楼：** 他只有 50 点生命值，在塔楼附近撑不了多久。
- 空闲的侦察骑兵见到[大天使](michael.md)、[亚巴顿](abaddon.md)和[贝希摩斯巨兽](behemoth.md)就逃。

## 训练 / 建造地点 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **训练地点：** [贸易站](../buildings/trading-post.md)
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
- [接管马车](../commands/take-cart.md)
- [停止](../commands/halt.md)
- [进入黑暗传送门](../commands/enter-dark-portal.md)
- [审讯](../commands/interrogate.md)
- [攻击](../commands/attack.md)
- [将士兵转为农民](../commands/military-unit-convert-to-peasant.md)
- [驻守](../commands/garrison.md)
- [上船](../commands/board-vessel.md)
- [从攻城塔登墙](../commands/scale-siege-tower.md)
- [侦察](../commands/recon.md)
- [停止探索](../commands/stop-recon.md)
- [操练](../commands/train.md)
- [补充弹药](../commands/resupply.md)
- [护卫下一个选中的单位](../commands/guard.md)
- [逃跑](../commands/run-away.md)
- [移动](../commands/move.md)
<!-- /gen:commands -->

## 提示 <!-- #tips -->

- 开局早早派他去[侦察](../commands/recon.md)，摸清敌人在哪里建设。
- 有了望远镜，就让侦察骑兵守在敌人来路附近的山顶上，当作廉价的岗哨。
- 在边界附近留一个站岗，敌人来袭时会向你报警。
