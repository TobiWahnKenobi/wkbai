---
title: 训练与研究
order: 65
translation-of: c2d4a624e5a9
---

# 训练与研究 <!-- #training-and-research -->

## 训练单位 <!-- #training-units -->

选择一座建筑，在命令面板上点击单位的按钮（[命令面板](../ui/hud/command-panel.md)）。

- **点击时付费。** 每点一次，就在队列末尾再加一个单位。取消排队中的单位（点击队列里的图标）会全额退款。
- **按钮状态：**
  - 亮：现在就能训练；
  - 灰：还买不起，或已达到人口上限；条件一满足就开始训练；
  - 虚影：缺少某座建筑或研究（提示中会写明），或被你的[阵营倾向](alignment.md)排除；
  - 带警告：训练它会使军队超出食物供养（[食物与维持消耗](population-and-food.md)）。你仍然可以训练。
- **训练时间。** 单位在建筑里慢慢成长，直到生命值满为止，每一刻增加的量固定，所以大型单位比小型单位花的时间长。建筑的进度条会显示进度。
- **人口上限**到顶时，队列会暂停（[人口](population-and-food.md#the-population-limit)）。
- **集结点。** 选中建筑后右键点击地面（或树木、农场、矿点、训练假人）：新单位会走到那里；如果那里有活可干，就直接开始。

## 研究 <!-- #research -->

有些建筑提供的是**研究**（也叫升级），而不是单位。每位玩家对每项研究只需购买一次，之后对所有单位都有效，包括以后训练的。

- 点击按钮后立即付费，建筑的进度条每秒前进一格，直到完成。完成时会响起锣声。
- 如果建筑在研究完成前被摧毁，可以在别处重新开始。
- 研究的作用写在按钮的提示中。[升级与研究](../upgrades/index.md)页面列出了全部研究。

## 护甲与武器 <!-- #armour-and-weapons -->

[铁匠铺](../buildings/blacksmith.md)分三级改进每个兵种的护甲和武器。每一级都会按倍数提高该兵种的攻击或护甲：

| 级别 | 倍数 | 解锁条件 |
|---|---|---|
| 1 | ×1.15 | 铁匠铺本身 |
| 2 | ×1.3 | [修道院](../buildings/monastery.md)、[圣林](../buildings/temple.md)或[锯木厂](../buildings/sawmill.md) |
| 3 | ×1.45 | [大学](../buildings/university.md) |

四个兵种分别研究：

| 兵种 | 护甲 | 武器 |
|---|---|---|
| 重步兵 | [鳞甲](../upgrades/heavy-infantry-scalemail.md)、[锁子甲](../upgrades/heavy-infantry-chainmail.md)、[板甲](../upgrades/heavy-infantry-plate-armour.md) | [大马士革钢](../upgrades/heavy-infantry-damascene-blade.md)、[花纹焊接钢](../upgrades/heavy-infantry-pattern-welded-blade.md)、[回火钢](../upgrades/heavy-infantry-tempered-steel-blade.md) |
| 轻步兵 | [皮甲](../upgrades/light-infantry-leather-armour.md)、[硬化皮甲](../upgrades/light-infantry-hardened-leather-armour.md)、[环甲](../upgrades/light-infantry-ringmail-armour.md) | [铁尖武器](../upgrades/light-infantry-iron-tipped-weapon.md)、[钢尖武器](../upgrades/light-infantry-steel-tipped-weapon.md)、[破甲武器](../upgrades/light-infantry-armour-piercing-weapon.md) |
| 重骑兵 | [皮制马铠](../upgrades/heavy-cavalry-leather-barding.md)、[锁子马铠](../upgrades/heavy-cavalry-mail-barding.md)、[板制马铠](../upgrades/heavy-cavalry-plate-barding.md) | [重骑兵：马蹄铁](../upgrades/horse-shoe.md)、[重骑兵：马镫](../upgrades/stirrup.md)、[重骑兵：战马](../upgrades/warhorse.md) |
| 轻骑兵 | [绗缝软甲](../upgrades/light-cavalry-quilted-hauberk.md)、[锁子马铠](../upgrades/light-cavalry-mail-barding.md)、[板制马铠](../upgrades/light-cavalry-plate-barding.md) | [铁尖武器](../upgrades/light-cavalry-iron-tipped-weapon.md)、[钢尖武器](../upgrades/light-cavalry-steel-tipped-weapon.md)、[破甲武器](../upgrades/light-cavalry-armour-piercing-weapon.md) |

这些倍数用于伤害计算（[战斗](combat.md#hand-to-hand-damage)）：更好的武器先提高攻击，再扣护甲；更好的护甲则提高扣除的数值。

## 经济研究 <!-- #economy-research -->

| 研究 | 地点 | 效果 |
|---|---|---|
| [重犁](../upgrades/heavy-plough.md)、[马具](../upgrades/horse-harness.md)、[轮作](../upgrades/crop-rotation.md) | [行会大厅](../buildings/guildhall-stone.md) | 每名农夫的食物供养为 6、10、15（[食物](population-and-food.md#the-food-support)） |
| [高级风车磨坊](../upgrades/advanced-windmill.md)、[高级锯木厂](../upgrades/advanced-sawmill.md) | [大学](../buildings/university.md) | 磨坊的加成从 ×2 提高到 ×2.5 |
| [共享视野](../upgrades/reconnaissance.md) | [贸易站](../buildings/trading-post.md) | 盟友能看到你的单位所见（[战争迷雾](fog-of-war.md#allies)） |

![铁匠铺的命令面板，显示护甲和武器研究](shot:mech-research-blacksmith)
