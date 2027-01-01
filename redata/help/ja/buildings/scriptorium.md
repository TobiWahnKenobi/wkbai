---
title: 写字室
order: 10
translation-of: 4a6a1ec14114
---

# 写字室

<!-- gen:icon -->
![写字室](game:interface/icons/buildings/scriptorium.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Scriptorium
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 木材400、金200 |
| 建設時間 | 80秒 |
| 強度（建物の頑丈さ） | 500 |
| 修理費用 | 木材400、金200 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

写字室では[ギリシア火](../upgrades/greek-fire.md)、[火薬](../upgrades/celestial-gunpowder.md)、[魔女狩り](../upgrades/malleus-maleficarum.md)、銃剣を研究できます。建てるには大聖堂と天文台が必要です。完成すると、城が宮殿になります。

## 効果 <!-- #what-it-does -->

- **研究：** ギリシア火、火薬、魔女狩り、銃剣（下の一覧を参照）。
- **宮殿：** 完成すると城が宮殿になります。帝国城なら帝国宮殿、それ以外ならルネサンス宮殿です（[五つの道](../mechanics/alignment.md#the-five-paths)）。

## 防御 <!-- #defence -->

- **強度：** 500。
- **弱点：** 兵士の攻撃はほとんど効きません（一撃につき0.1）。有効なのは攻城兵器、工兵、火です（[攻城戦](../mechanics/siege.md#structural-damage)）。
- **火災：** 火矢が当たるたびに、2.5%の確率で燃え始めます。放っておくと火は大きくなり、やがて建物が焼け落ちます。25m以内の建物に燃え移ることもあります。農民に[火を消す](../commands/extinguish.md)よう命じましょう。
- **修理：** 農民が[修理](../commands/repair.md)します。費用は修理が進むにつれて少しずつ支払います（[強度と修理](../mechanics/buildings-and-construction.md#strength-damage-and-repair)）。

## 建設するユニット <!-- #built-by -->

<!-- gen:trained -->
- **建設するユニット：** [農民](../units/peasant.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- 建設：[天文台](observatory.md)
- 建設：[大聖堂](cathedral-stone.md)
- 帝国または中立の陣営のみ。[メイポール](maypole.md)を建てる（異教の道）とボタンは消えます。
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- **ここで研究できるもの：** [ギリシア火](../upgrades/greek-fire.md)、[火薬](../upgrades/celestial-gunpowder.md)、[魔女狩り](../upgrades/malleus-maleficarum.md)、[銃剣](../upgrades/upgrade-to-bayonet.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- 固有の命令はありません。
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- [ギリシア火](../upgrades/greek-fire.md)を研究すると、トレビュシェットで建物に火をつけられます。
