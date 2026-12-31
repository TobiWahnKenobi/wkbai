---
title: 大学
order: 10
translation-of: 0d1e66fdfd24
---

# 大学

<!-- gen:icon -->
![大学](game:interface/icons/buildings/university.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: University
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 木材1000、金400 |
| 建設時間 | 200秒 |
| 強度（建物の頑丈さ） | 500 |
| 修理費用 | 木材1000、金400 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

大学は、ルネサンスの研究の中心です。射石砲、ロケット術、諜報術、銃剣、改良型の風車と製材所を研究できます。費用は高く（木材1000、金400）、純粋な道では表示されません。

## 効果 <!-- #what-it-does -->

- **研究：** 射石砲、ロケット術、諜報術、銃剣、改良型の風車と製材所（下の一覧を参照）。
- **ルネサンス宮殿：** 完成すると、城がルネサンス宮殿になります。

## 防御 <!-- #defence -->

- **強度：** 500。
- **弱点：** 兵士の攻撃はほとんど効きません（一撃につき0.1）。有効なのは攻城兵器、工兵、火です（[攻城戦](../mechanics/siege.md#structural-damage)）。
- **火災：** 火矢が当たるたびに、5%の確率で燃え始めます。放っておくと火は大きくなり、やがて建物が焼け落ちます。25m以内の建物に燃え移ることもあります。農民に[火を消す](../commands/extinguish.md)よう命じましょう。
- **修理：** 農民が[修理](../commands/repair.md)します。費用は修理が進むにつれて少しずつ支払います（[強度と修理](../mechanics/buildings-and-construction.md#strength-damage-and-repair)）。

## 建設するユニット <!-- #built-by -->

<!-- gen:trained -->
- **建設するユニット：** [農民](../units/peasant.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- 建設：[天文台](observatory.md)
- 純粋な道では使えません。[大天使像](michael-statue.md)または[ウィッカーマン](wickerman.md)を建てるとボタンは消えます。
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- **ここで研究できるもの：** [改良型風車](../upgrades/advanced-windmill.md)、[改良型製材所](../upgrades/advanced-sawmill.md)、[射石砲（研究）](../upgrades/gunpowder.md)、[ロケット術](../upgrades/rocketry.md)、[諜報術](../upgrades/espionage.md)、[銃剣](../upgrades/upgrade-to-bayonet.md)
- **建設すると解放されるもの：** [銃兵](../units/gunner.md)、[輪作](../upgrades/crop-rotation.md)、[重騎兵：板金の馬鎧](../upgrades/heavy-cavalry-plate-barding.md)、[重歩兵：板金鎧](../upgrades/heavy-infantry-plate-armour.md)、[重歩兵：焼き戻し鋼](../upgrades/heavy-infantry-tempered-steel-blade.md)、[軽騎兵：徹甲の穂先](../upgrades/light-cavalry-armour-piercing-weapon.md)、[軽騎兵：板金の馬鎧](../upgrades/light-cavalry-plate-barding.md)、[軽歩兵：徹甲の穂先](../upgrades/light-infantry-armour-piercing-weapon.md)、[軽歩兵：環鎧](../upgrades/light-infantry-ringmail-armour.md)、[銃剣](../upgrades/upgrade-to-bayonet.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- 固有の命令はありません。
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- 建てるとすぐに[銃兵](../units/gunner.md)が解放されます。射石砲とガレアス船には[射石砲（研究）](../upgrades/gunpowder.md)が必要です。
- 完成すると、城がルネサンス宮殿になる効果もあります。
