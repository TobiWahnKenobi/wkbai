---
title: 環状列石
order: 10
translation-of: 9d148374e006
---

# 環状列石

<!-- gen:icon -->
![環状列石](game:interface/icons/buildings/henge.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Henge
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 木材400 |
| 建設時間 | 40秒 |
| 強度（建物の頑丈さ） | 300 |
| 修理費用 | 木材375、金75 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

環状列石は、女大祭司が建てる異教の力の源です。うめく群れ、サキュバス、蜘蛛の悪魔、フォモールの怪物、デスワーム、ベヒモスを呼び出せます。

## 効果 <!-- #what-it-does -->

- **建設：** [女大祭司](../units/high-priestess.md)だけが建てられます。
- **召喚：** 異教の怪物たち（下の一覧を参照）。

## 防御 <!-- #defence -->

- **強度：** 300。もろいので、町の裏側に隠しましょう。
- **弱点：** 兵士の攻撃はほとんど効きません（一撃につき0.1）。有効なのは攻城兵器、工兵、火です（[攻城戦](../mechanics/siege.md#structural-damage)）。
- **火災：** 火矢が当たるたびに、5%の確率で燃え始めます。放っておくと火は大きくなり、やがて建物が焼け落ちます。25m以内の建物に燃え移ることもあります。農民に[火を消す](../commands/extinguish.md)よう命じましょう。
- **修理：** 農民が[修理](../commands/repair.md)します。費用は修理が進むにつれて少しずつ支払います（[強度と修理](../mechanics/buildings-and-construction.md#strength-damage-and-repair)）。

## 建設するユニット <!-- #built-by -->

<!-- gen:trained -->
- **建設するユニット：** [女大祭司](../units/high-priestess.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- 建設：[聖なる森](temple.md)
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- **訓練できるもの：** [うめく群れ](../units/gibbering-horde.md)、[サキュバス](../units/succubus.md)、[蜘蛛の悪魔](../units/horde-spewer.md)、[フォモールの怪物](../units/rock-thrower.md)、[デスワーム](../units/infernal-engine.md)、[ベヒモス](../units/behemoth.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [サキュバスを探す](../commands/succubi-locator.md)
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- 先に聖なる森で女大祭司を訓練しましょう。建てられるのは女大祭司だけです。
