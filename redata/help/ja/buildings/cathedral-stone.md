---
title: 大聖堂
order: 10
translation-of: f969fdbe079a
---

# 大聖堂

<!-- gen:icon -->
![大聖堂](game:interface/icons/buildings/cathedral.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Cathedral Stone
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 木材600、金150 |
| 建設時間 | 200秒 |
| 強度（建物の頑丈さ） | 1000 |
| 修理費用 | 木材600、金150 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

大聖堂では司教と異端審問官を訓練し、[神の盾](../upgrades/masonry.md)、[外科術](../upgrades/surgery.md)、[十字軍](../upgrades/crusade.md)、[クロスボウ](../upgrades/crossbow.md)を研究できます。完成すると、天守が帝国城になります。

## 効果 <!-- #what-it-does -->

- **信仰心：** [十字軍](../upgrades/crusade.md)の研究後は、どの大聖堂にも信仰心が1.9秒ごとに1.4ずつ（毎分約44）たまります。研究前は自然にはたまりませんが、聖職者が[祈る](../commands/pray-for-righteousness.md)と、大聖堂ごとに100までためられます。上限は十字軍の研究後に400、[魔女狩り](../upgrades/malleus-maleficarum.md)の研究後に1000、[大天使像](michael-statue.md)を建てると1200になります。
- **神の御業：** [司教](../units/bishop.md)は、すべての大聖堂の信仰心を合わせて使います。[幻視](../commands/inflict-vision.md)は100、[疫病](../commands/inflict-plague.md)は300、[失明の罰](../commands/inflict-blindness.md)は400、[地震](../commands/inflict-earthquake.md)は900（魔女狩りの研究後）、[稲妻](../commands/inflict-lightning.md)は700（大天使像が必要）です。すべての御業は[司教のページ](../units/bishop.md)に載っています。
- **帝国城：** 完成すると、天守が帝国城になります。

## 防御 <!-- #defence -->

- **強度：** 1000。
- **弱点：** 兵士の攻撃はほとんど効きません（一撃につき0.1）。有効なのは攻城兵器、工兵、火です（[攻城戦](../mechanics/siege.md#structural-damage)）。
- **火災：** 火に強く、火矢では燃えません。ただし、密偵の放火、ギリシア火、稲妻では燃えることがあります。
- **修理：** 農民が[修理](../commands/repair.md)します。費用は修理が進むにつれて少しずつ支払います（[強度と修理](../mechanics/buildings-and-construction.md#strength-damage-and-repair)）。

## 建設するユニット <!-- #built-by -->

<!-- gen:trained -->
- **建設するユニット：** [農民](../units/peasant.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- 建設：[修道院](monastery.md)
- 帝国または中立の陣営のみ。[メイポール](maypole.md)を建てる（異教の道）とボタンは消えます。
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- **訓練できるもの：** [司教](../units/bishop.md)、[異端審問官](../units/inquisitor.md)
- **ここで研究できるもの：** [神の盾](../upgrades/masonry.md)、[外科術](../upgrades/surgery.md)、[十字軍](../upgrades/crusade.md)、[クロスボウ](../upgrades/crossbow.md)
- **建設すると解放されるもの：** [司教](../units/bishop.md)、[写字室](scriptorium.md)、[城塁へのアップグレード](../upgrades/technological-wall-to-celestial-wall.md)、[聖堂会館](../upgrades/upgrade-holy-chapter.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [司教を探す](../commands/bishop-locator.md)
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- 十字軍を研究すると、大天使像と最初の神の御業が使えるようになります。
- 大聖堂一つにためられる信仰心は400です。強力な御業に備えて、いくつも建てましょう。
- [クロスボウ](../upgrades/crossbow.md)を研究すると、砦と塔の中にいる全員が矢を放ちます。
