---
title: 大教堂
order: 10
translation-of: f969fdbe079a
---

# 大教堂

<!-- gen:icon -->
![大教堂](game:interface/icons/buildings/cathedral.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Cathedral Stone
```

<!-- facts:static -->
| | |
|---|---|
| 费用 | 600 木材、150 黄金 |
| 建造时间 | 200 秒 |
| 坚固度（结构完整度） | 1000 |
| 修理费用 | 600 木材、150 黄金 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 作用 <!-- #role -->

大教堂训练主教和审判官，研究[上帝之盾](../upgrades/masonry.md)、[外科术](../upgrades/surgery.md)、[十字军东征](../upgrades/crusade.md)和[弩](../upgrades/crossbow.md)。它让城堡主楼升为帝国城堡。

## 效果 <!-- #what-it-does -->

- **虔诚。** 研究[十字军东征](../upgrades/crusade.md)后，每座大教堂都会积累虔诚：每 1.9 秒 1.4 点（每分钟约 44 点）。十字军东征之前不会自行积累，但[祈祷](../commands/pray-for-righteousness.md)的神职人员可以把一座大教堂的虔诚积到 100。每座的上限在十字军东征后为 400，研究[猎巫](../upgrades/malleus-maleficarum.md)后为 1000，建成[大天使雕像](michael-statue.md)后为 1200。
- **神迹。** [主教](../units/bishop.md)使用你所有大教堂的虔诚总和：[幻象](../commands/inflict-vision.md) 100，[降下瘟疫](../commands/inflict-plague.md) 300，[降下失明](../commands/inflict-blindness.md) 400，[降下地震](../commands/inflict-earthquake.md) 900（猎巫之后），[降下闪电](../commands/inflict-lightning.md) 700（需要雕像）。全部神迹见[主教页面](../units/bishop.md)。
- **帝国城堡：** 建成后，你的城堡主楼升为帝国城堡。

## 防御 <!-- #defence -->

- **坚固度：** 1000。
- **弱点：** 士兵几乎伤不了它（每击 0.1）。要靠攻城器械、工兵和火（[攻城](../mechanics/siege.md#structural-damage)）。
- **火灾：** 防火。燃烧箭点不着它，但间谍纵火、希腊火和闪电仍能让它起火。
- **修理：** 农民可以[修理](../commands/repair.md)它，费用边修边付（[坚固度与修理](../mechanics/buildings-and-construction.md#strength-damage-and-repair)）。

## 建造者 <!-- #built-by -->

<!-- gen:trained -->
- **建造者：** [农民](../units/peasant.md)
<!-- /gen:trained -->

## 需要 <!-- #needs -->

<!-- gen:needs -->
- 建造[修道院](monastery.md)
- 仅限帝国或中立阵营：建造[五月柱](maypole.md)（异教路线）后按钮消失。
<!-- /gen:needs -->

## 后续 <!-- #leads-to -->

<!-- gen:leads -->
- **可训练：** [主教](../units/bishop.md)、[审判官](../units/inquisitor.md)
- **可在此研究：** [上帝之盾](../upgrades/masonry.md)、[外科术](../upgrades/surgery.md)、[十字军东征](../upgrades/crusade.md)、[弩](../upgrades/crossbow.md)
- **建成后解锁：** [主教](../units/bishop.md)、[抄写室](scriptorium.md)、[升级为壁垒](../upgrades/technological-wall-to-celestial-wall.md)、[升级：圣会堂](../upgrades/upgrade-holy-chapter.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [定位：主教](../commands/bishop-locator.md)
<!-- /gen:commands -->

## 提示 <!-- #tips -->

- 十字军东征开放大天使雕像和最初的几种神迹。
- 一座大教堂能存 400 点虔诚：多建几座，才攒得够施展强大神迹。
- 研究[弩](../upgrades/crossbow.md)后，要塞和塔楼里的所有人都会射击。
