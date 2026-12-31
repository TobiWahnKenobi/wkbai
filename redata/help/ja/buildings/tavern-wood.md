---
title: 酒場
order: 10
translation-of: e369d7f7075f
---

# 酒場

<!-- gen:icon -->
![酒場](game:interface/icons/buildings/tavern.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Tavern Wood
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 木材300 |
| 建設時間 | 20秒 |
| 強度（建物の頑丈さ） | 200 |
| 修理費用 | 木材300 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

酒場では、傭兵（費用は金だけで、食料を消費しません）と密偵を雇えます。建てるには商店が必要です。

## 効果 <!-- #what-it-does -->

- **雇用：** 傭兵と密偵（下の一覧を参照）。傭兵は食料を消費しません。
- **外交：** 酒場を持っている間は「世界の外交」ウィンドウを開けます。全プレイヤーどうしの関係がわかります（[外交](../mechanics/diplomacy.md#the-windows)）。

## 防御 <!-- #defence -->

- **強度：** 200。
- **弱点：** 兵士の攻撃はほとんど効きません（一撃につき0.1）。有効なのは攻城兵器、工兵、火です（[攻城戦](../mechanics/siege.md#structural-damage)）。
- **火災：** 火矢が当たるたびに、15%の確率で燃え始めます。放っておくと火は大きくなり、やがて建物が焼け落ちます。25m以内の建物に燃え移ることもあります。農民に[火を消す](../commands/extinguish.md)よう命じましょう。
- **修理：** 農民が[修理](../commands/repair.md)します。費用は修理が進むにつれて少しずつ支払います（[強度と修理](../mechanics/buildings-and-construction.md#strength-damage-and-repair)）。

## 建設するユニット <!-- #built-by -->

<!-- gen:trained -->
- **建設するユニット：** [農民](../units/peasant.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- 建設：[商店](shop-stone.md)
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- **訓練できるもの：** [傭兵](../units/mercenary.md)、[密偵](../units/spy.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [密偵を探す](../commands/spy-locator.md)
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- 農場がこれ以上の兵士を養えなくなったら、傭兵を雇いましょう。
