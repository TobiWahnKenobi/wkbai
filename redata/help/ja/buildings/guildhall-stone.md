---
title: ギルド会館
order: 10
translation-of: f769ea00f5da
---

# ギルド会館

<!-- gen:icon -->
![ギルド会館](game:interface/icons/buildings/guildhallstone.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Guildhall Stone
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 木材200 |
| 建設時間 | 20秒 |
| 強度（建物の頑丈さ） | 600 |
| 修理費用 | 木材300 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

ギルド会館は、町の職人が技を学ぶ場所です。農業の改良、木造の砦、火矢、城壁の強化を研究できます。鍛冶屋、倉庫、風車、製材所も建てられるようになります。

## 効果 <!-- #what-it-does -->

- **研究：** 農業（農民一人あたりの食料供給が増加）、砦、火矢、三段階の城壁の強化（下の一覧を参照）。
- **建てられるようになるもの：** 鍛冶屋、倉庫、風車、製材所。

## 防御 <!-- #defence -->

- **強度：** 600。
- **弱点：** 兵士の攻撃はほとんど効きません（一撃につき0.1）。有効なのは攻城兵器、工兵、火です（[攻城戦](../mechanics/siege.md#structural-damage)）。
- **火災：** 火矢が当たるたびに、2.5%の確率で燃え始めます。放っておくと火は大きくなり、やがて建物が焼け落ちます。25m以内の建物に燃え移ることもあります。農民に[火を消す](../commands/extinguish.md)よう命じましょう。
- **修理：** 農民が[修理](../commands/repair.md)します。費用は修理が進むにつれて少しずつ支払います（[強度と修理](../mechanics/buildings-and-construction.md#strength-damage-and-repair)）。

## 建設するユニット <!-- #built-by -->

<!-- gen:trained -->
- **建設するユニット：** [農民](../units/peasant.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- 建設：[村](village-wood.md)
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- **ここで研究できるもの：** [馬具](../upgrades/horse-harness.md)、[重い犂](../upgrades/heavy-plough.md)、[輪作](../upgrades/crop-rotation.md)、[砦（研究）](../upgrades/fort-wood.md)、[火矢](../upgrades/flaming-arrow.md)、[強化城壁へのアップグレード](../upgrades/stockade-to-unaligned-wall.md)、[胸壁へのアップグレード](../upgrades/unaligned-wall-to-technological-wall.md)、[城塁へのアップグレード](../upgrades/technological-wall-to-celestial-wall.md)
- **建設すると解放されるもの：** [鍛冶屋](blacksmith.md)、[製材所](sawmill.md)、[倉庫](warehouse-stone.md)、[風車](windmill.md)、[強化城壁へのアップグレード](../upgrades/stockade-to-unaligned-wall.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- 固有の命令はありません。
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- 早めに建てましょう。中盤以降の経済の建物は、ほとんどがギルド会館を必要とします。
- 城壁の研究には順番があります。[強化城壁へのアップグレード](../upgrades/stockade-to-unaligned-wall.md)、[胸壁へのアップグレード](../upgrades/unaligned-wall-to-technological-wall.md)、[城塁へのアップグレード](../upgrades/technological-wall-to-celestial-wall.md)の順です。
