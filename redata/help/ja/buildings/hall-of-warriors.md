---
title: 戦士の館
order: 10
translation-of: d8bf9687c1eb
---

# 戦士の館

<!-- gen:icon -->
![戦士の館](game:interface/icons/buildings/Pagan_Barracks.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Hall of Warriors
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 木材300、金50 |
| 建設時間 | 80秒 |
| 強度（建物の頑丈さ） | 600 |
| 修理費用 | 木材400、金50 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

戦士の館では、異教の歩兵を訓練できます。暁の女戦士、暁の女狩人、太陽の戦士、そして後にはアンデッド軍団です。建てるには月の神殿が必要です。帝国の道では建てられません。

## 効果 <!-- #what-it-does -->

- **訓練：** 異教の歩兵（下の一覧を参照）。
- **集合地点：** [訓練用の人形](training-dummy.md)に設定すると、新しい戦士がすぐに稽古を始めます。

## 防御 <!-- #defence -->

- **強度：** 600。
- **弱点：** 兵士の攻撃はほとんど効きません（一撃につき0.1）。有効なのは攻城兵器、工兵、火です（[攻城戦](../mechanics/siege.md#structural-damage)）。
- **火災：** 火矢が当たるたびに、5%の確率で燃え始めます。放っておくと火は大きくなり、やがて建物が焼け落ちます。25m以内の建物に燃え移ることもあります。農民に[火を消す](../commands/extinguish.md)よう命じましょう。
- **修理：** 農民が[修理](../commands/repair.md)します。費用は修理が進むにつれて少しずつ支払います（[強度と修理](../mechanics/buildings-and-construction.md#strength-damage-and-repair)）。

## 建設するユニット <!-- #built-by -->

<!-- gen:trained -->
- **建設するユニット：** [農民](../units/peasant.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- 建設：[月の神殿](black-mass.md)
- 異教または中立の陣営のみ。[教会](church-stone.md)を建てる（帝国の道）とボタンは消えます。
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- **訓練できるもの：** [暁の女戦士](../units/pagan-spearwoman.md)、[暁の女狩人](../units/pagan-archer.md)、[太陽の女狩人](../units/pagan-archer-upgrade.md)、[太陽の戦士](../units/pagan-pikeman.md)、[アンデッド軍団](../units/undead-legion.md)
- **建設すると解放されるもの：** [暁の女狩人](../units/pagan-archer.md)、[暁の女戦士](../units/pagan-spearwoman.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- 固有の命令はありません。
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- 月の神殿が必要なので、そちらも守りましょう。天守を城に変えるのも月の神殿です。
