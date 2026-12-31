---
title: 金元素
order: 10
translation-of: ae684c7be4a5
---

# 金元素

<!-- gen:facts -->
```facts
blueprint: Gold Elemental Large
cost: none
```

<!-- facts:static -->
| | |
|---|---|
| 生命值 | 500 |
| 近战攻击 | 100，每 2 秒一次 |
| 对建筑的伤害 | 30 每击 |
| 速度 | 2 |
| 视野 | 5（25 米） |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

金元素是[大德鲁伊](arch-druid.md)从金矿中唤醒的巨人。它的大小取决于剩余的黄金：储量 200 的满矿唤醒的金元素有 500 点生命值，每击伤害 100，对建筑 30；矿藏越小，元素就越小越弱，但稍快一些。各面护甲 30，速度 2。

## 训练 / 建造地点 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **来源：** [唤醒金元素](../commands/awaken-gold-elemental.md)
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- 无其他条件：没有建筑训练它。
<!-- /gen:needs -->

## 后续 <!-- #leads-to -->

<!-- gen:leads -->
- 无：不解锁任何建筑、单位或研究。
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [停止](../commands/halt.md)
- [审讯](../commands/interrogate.md)
- [进入黑暗传送门](../commands/enter-dark-portal.md)
- [攻击](../commands/attack.md)
- [护卫下一个选中的单位](../commands/guard.md)
- [逃跑](../commands/run-away.md)
- [移动](../commands/move.md)
<!-- /gen:commands -->

## 能力 <!-- #abilities -->

- **箭矢护甲。** 箭矢和标枪只剩四分之一伤害。
- **越伤越小。** 它随着生命值减少而缩小，伤害和攻击距离也随之下降，直到只剩 200 点生命值为止。
- **变回黄金。** 大德鲁伊一死，它就散落成一个个 10 黄金的小堆，剩余生命值每 100 点一堆。直接被杀死则什么也不留下。
- 只要它还活着，大德鲁伊的法力恢复就减慢一半。
- **恶魔：** 圣焰对它伤害加倍，[驱除恶魔](../commands/exorcism.md)对它有效。

## 克制 <!-- #strong-against -->

下列伤害都是每击或每发的数值，不含研究、经验、高度和编队加成，即攻击力减去受击一侧的护甲（见[战斗](../mechanics/combat.md)）。

- **几乎所有打它的敌人。** 各面护甲 30：箭矢、骑士和长矛兵都伤不了它，火枪手的子弹只有 1 点。
- **轻骑兵：** 游戏判定它擅长对付靠近它的骑手。
- **编队：** 每击 100，大多数士兵一击毙命。

## 惧怕 <!-- #weak-against -->

- **重型武器。** [重力抛石机](trebuchet.md)造成 45 点，[射石炮](bombard.md) 15 点，[太阳战士](pagan-pikeman.md)每击 10 点。
- **[审判官](inquisitor.md)：** 驱除恶魔最多 200 点，圣焰 30 点。
- **速度。** 速度只有 2，什么也追不上；部队走着就能甩开它。
- **它的大德鲁伊。** 杀死[大德鲁伊](arch-druid.md)，它就会崩塌。

## 提示 <!-- #tips -->

- 从满矿中唤醒它；小矿只能得到小元素。
- 在敌人会打过来的地方唤醒它，比如自家城门前。
- 对付它，就去杀大德鲁伊。
