---
title: 倉庫
order: 10
translation-of: b28e9ca4b5de
---

# 倉庫

<!-- gen:icon -->
![倉庫](game:interface/icons/buildings/warehousestone.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Warehouse Stone
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 木材200 |
| 建設時間 | 20秒 |
| 強度（建物の頑丈さ） | 800 |
| 修理費用 | 木材150 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

倉庫は資源を保管し、商人と補給馬車を訓練します。建てるにはギルド会館が必要です。

## 効果 <!-- #what-it-does -->

- **保管：** 荘園と同じように、農民と荷車がここに資源を届けると、そのまま備蓄に加わります。遠い仕事場の近くに建てると、長い道のりを歩かずに済みます。
- **訓練：** 商人と補給馬車。
- **損失：** 荘園と同じように、敵に破壊されると備蓄の一部を奪われます（[資源袋と損失](../mechanics/resources.md#sacks-and-losses)）。

## 防御 <!-- #defence -->

- **強度：** 800。
- **弱点：** 兵士の攻撃はほとんど効きません（一撃につき0.1）。有効なのは攻城兵器、工兵、火です（[攻城戦](../mechanics/siege.md#structural-damage)）。
- **修理：** 農民が[修理](../commands/repair.md)します。費用は修理が進むにつれて少しずつ支払います（[強度と修理](../mechanics/buildings-and-construction.md#strength-damage-and-repair)）。

## 建設するユニット <!-- #built-by -->

<!-- gen:trained -->
- **建設するユニット：** [農民](../units/peasant.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- 建設：[ギルド会館](guildhall-stone.md)
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- **訓練できるもの：** [商人](../units/merchant.md)、[補給馬車](../units/supply-wagon.md)
- **ここで研究できるもの：** [兵站術](../upgrades/logistics.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- 固有の命令はありません。
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- ここで造る補給馬車があれば、遠征中の軍に食料と物資を届けられます。
- [兵站術](../upgrades/logistics.md)はここで研究します。
- 交易所から戻る商人は、ここに品物を届けることもできます。
