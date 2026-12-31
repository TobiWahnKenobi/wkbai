---
title: 训练假人
order: 10
translation-of: d9a2412df57e
---

# 训练假人

<!-- gen:icon -->
![训练假人](game:interface/icons/buildings/TrainingDummy.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Training Dummy
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 50 木材 |
| 建造时间 | 20 秒 |
| 坚固度（结构完整度） | 50 |
| 修理费用 | 50 木材 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

训练假人让士兵不上战场也能练习：派到这里[操练](../commands/train.md)的单位会对着它挥砍，慢慢积累[经验](../mechanics/experience.md)。它需要兵营，只花 50 木材。

## 效果 <!-- #what-it-does -->

- **一次四个。** 一个假人有四个位置，前面两个，后面两个。第五个单位会走到 350 米内最近有空位的假人那里，你的或盟友的都行；如果都没有空位，就在你点击的那个旁边等候。
- **能练多少。** 每次挥砍增加 0.0025 经验。练到该单位上限的**一半**为止：普通的早期部队为 0.375（150 次挥砍），其他大多数为 0.5（200 次挥砍）。之后单位会自动停下，并报告“训练完成”。
- **谁能练。** 大多数士兵，步兵骑兵都行：弓箭手、长矛兵、甲士、骑士、其他骑兵、火枪手、侦察骑兵、雇佣兵、异教部队。农民、民兵、神职人员和攻城器械不能操练。
- **操练按钮**在你拥有训练假人后出现在士兵的命令中。派编队去操练时，编队会解散，成员逐个操练。
- **一出来就练。** 把建筑的集结点设在假人上：新兵一出来就开始操练。
- **有什么用。** 经验会按比例提高每次近战攻击的伤害（经验 0.5 时多一半），也让射击更准（[经验](../mechanics/experience.md#what-it-does)）。

## 防御 <!-- #defence -->

- **坚固度：** 50。
- **弱点：** 士兵几乎伤不了它（每击 0.1）。要靠攻城器械、工兵和火（[攻城](../mechanics/siege.md#structural-damage)）。
- **火灾：** 每支命中的燃烧箭有 15% 的几率将它点燃。若无人理会，火势会越来越大，直到把建筑烧毁，还可能蔓延到 25 米内的其他建筑。派农民去[灭火](../commands/extinguish.md)。
- **修理：** 农民可以[修理](../commands/repair.md)它，费用边修边付（[坚固度与修理](../mechanics/buildings-and-construction.md#strength-damage-and-repair)）。

## 建造者 <!-- #built-by -->

<!-- gen:trained -->
- **建造者：** [农民](../units/peasant.md)、[工兵](../units/sapper.md)
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- 建造[兵营](barracks-stone.md)
<!-- /gen:needs -->

## 后续 <!-- #leads-to -->

<!-- gen:leads -->
- 没有新内容：不训练单位，也不提供研究。
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- 没有自己的命令。
<!-- /gen:commands -->

## 提示 <!-- #tips -->

- 在兵营旁边放两三个，再把兵营的集结点设在其中一个上。
- 骑兵也要练：骑士和其他骑兵的收获和步兵一样多。
- 假人只能把单位练到一半；剩下的经验要靠实战。
- 盟友的假人，你的部队也能用。
