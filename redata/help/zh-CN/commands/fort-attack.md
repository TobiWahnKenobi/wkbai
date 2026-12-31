---
title: 攻击（要塞）
order: 10
translation-of: 141cde0221dd
---

# 攻击（要塞）

## 作用 <!-- #role -->

介绍塔楼、要塞、庄园以及城堡主楼、城堡和宫殿如何射击。它们会自动射击射程内的敌方单位。选中建筑，右键点击敌人（显示攻击光标），可以让每一发都射向这一个目标。

## 运作方式 <!-- #how-it-works -->

- **谁在射击：** 里面的弓箭手。每个[驻守](garrison.md)的轻步兵单位射一箭，每名驻守的火枪手射一发子弹。庄园、城堡主楼、城堡和宫殿还自带 4 名弓箭手，所以空着时也能射击；塔楼和要塞只有在有驻军时才射击。研究[弩](../upgrades/crossbow.md)后，每个驻守单位都会射箭。
- **射速：** 里面所有人每 5 秒齐射一轮。每发从离目标最近的 3 个箭孔之一射出，随机延迟最多 2 秒。
- **射程：** 建筑的视野 × 5 米：庄园、城堡主楼、城堡和宫殿 50 米，瞭望塔 75 米，要塞 90 米，石塔 95 米，圣堡 115 米。位于高处时稍远一些。
- **自动选择目标：** 射程内看得见的最近的敌方单位，每两名射手一个目标，每发都射向当前被瞄准最少的那个。不会自动选择建筑。
- **你指定的目标：** 射程内的任何敌方单位或建筑。只要它仍是敌人且在射程内，所有射击都会对准它；之后建筑重新自行选择目标。
- **伤害：** 箭矢：瞭望塔 18，圣堡 20，其他 15；子弹：瞭望塔 28，要塞 25，圣堡 30。减去目标被击中一面的护甲，防箭目标只承受箭矢四分之一的伤害。建筑的射击不会损坏其他建筑。
- **精度：** 游戏不随机判定是否命中。散布随距离增大：最大射程时，箭矢左右各约 4.5 米，子弹 5 米。箭孔与目标之间有遮挡时，箭会抛射。
- **弹药：** 不需要：建筑的弹药永远用不完。
- **停止射击：** 建筑处于[停止射击](hold-fire.md)状态时不会选择目标；你右键点击的目标仍会被射击（右键点击会取消停止射击）。

## 提供者 <!-- #offered-by -->

<!-- gen:trained -->
- **提供者：** [加固塔楼](../buildings/unaligned-tower-stone.md)、[圣堡](../buildings/fort-stone.md)、[城垛塔楼](../buildings/technological-tower-stone.md)、[壁垒塔楼](../buildings/celestial-tower.md)、[帝国城堡](../buildings/castle-celestial.md)、[帝国城堡主楼](../buildings/keep-celestial.md)、[帝国宫殿](../buildings/palace-celestial.md)、[庄园](../buildings/manor.md)、[异教城堡](../buildings/castle-pagan.md)、[异教城堡主楼](../buildings/keep-pagan.md)、[异教宫殿](../buildings/palace-pagan.md)、[文艺复兴城堡](../buildings/castle-tech.md)、[文艺复兴城堡主楼](../buildings/keep-tech.md)、[文艺复兴宫殿](../buildings/palace-tech.md)、[瞭望塔](../buildings/watch-tower.md)、[要塞](../buildings/fort-wood.md)
- 没有按钮：建筑会自动向射程内的敌人射击。
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- 无：只要有该单位或建筑就能使用。
<!-- /gen:needs -->

