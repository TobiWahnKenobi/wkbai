---
title: 自由攻击
order: 10
translation-of: 59730dc58a64
---

# 自由攻击

<!-- gen:icon -->
![自由攻击](game:interface/icons/SIC_Aggressive.tga)
<!-- /gen:icon -->

## 作用 <!-- #role -->

让选中的士兵主动攻击向他们射击的敌人。大多数士兵起初没有开启，处于[坚守阵地](passivity.md)状态；[蛮族战士](../units/barbarian.md)、[呓语魔群](../units/gibbering-horde.md)和[万达瓦蛮族战士](../units/vandavar.md)一开始就已开启。单位坚守阵地时会显示此按钮；按下后，它会换成“坚守阵地”按钮。

## 运作方式 <!-- #how-it-works -->

- **效果：** 近战单位被箭、子弹、投来的石头或喷吐攻击击中时，会冲向射击者。
- **路过的敌人：** 设为“自由攻击”的空闲近战单位，如果不在编队或军队中，会攻击视野内（10 到 30 米）能够到达的最近的敌方士兵。这是 wkbai 的规则：在原版中，只有几米之内的敌人才会触发。
- **按钮提示**会显示当前设置：红色拳头按钮上是“自由攻击：关 - 点击开启”，“坚守阵地”按钮上是“开 - 点击关闭”。
- **友军助战：** 20 米内同样设为“自由攻击”、且不在编队或小组中的己方士兵会一起冲锋，并攻击射击者周围 20 米内的敌方士兵。
- **在编队中：** 编队会得知自己遭到攻击，并集体对付射击者。
- **近身战斗：** 不论如何设置，单位遭到近战攻击时都会还手；此设置只决定他们如何应对远程攻击。

## 提供者 <!-- #offered-by -->

<!-- gen:trained -->
- **提供者：** [亡灵军团](../units/undead-legion.md)、[侍从骑兵](../units/mounted-spearman.md)、[军阀阿托斯](../units/hero-pagan.md)、[刺刀火枪手](../units/gunner-bayonet.md)、[圣战士](../units/monastic-knight.md)、[太阳战士](../units/pagan-pikeman.md)、[帝国战象](../units/war-elephant.md)、[帝国长枪兵](../units/man-at-arms.md)、[帝国骑士](../units/celestial-knight.md)、[战争骑手](../units/heavy-horseman-upgrade.md)、[战斗骑手](../units/heavy-horseman.md)、[民兵](../units/militia.md)、[甲士](../units/pikeman.md)、[贝希摩斯巨兽](../units/behemoth.md)、[长矛兵](../units/spearman.md)、[阿托斯国王](../units/hero-technological.md)、[阿托斯大公](../units/celestial-hero.md)、[阿托斯男爵](../units/artos.md)、[雇佣兵](../units/mercenary.md)、[骑士](../units/knight.md)、[黎明女战士](../units/pagan-spearwoman.md)
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- 无：只要有该单位或建筑就能使用。
<!-- /gen:needs -->

## 提示 <!-- #tips -->

- 适合负责防守、需要自行反应的军队。
- 必须守住的防线不要开启：敌方弓箭手可能会把你的步兵引出来。
