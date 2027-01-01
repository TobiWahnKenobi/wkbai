---
title: 商店
order: 10
translation-of: a5531b0b04ec
---

# 商店

<!-- gen:icon -->
![商店](game:interface/icons/buildings/shops.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Shop Stone
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 木材100 |
| 建設時間 | 20秒 |
| 強度（建物の頑丈さ） | 300 |
| 修理費用 | 木材100 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

商店は、取引で資材を金に換える場所です。農民と商人がここで働きます。

## 効果 <!-- #what-it-does -->

- **店主は一人：** 一度に取引できる農民は一人だけです（[商店で取引](../commands/shop.md)）。ほかの農民を送ると、空いている商店を探します。
- **資材を金に：** 一往復ごとに備蓄から資材を1使い、金を0.28生みます（[金](../mechanics/resources.md#gold)）。[商人](../units/merchant.md)が店主なら、金は五割増しです。
- **銀行：** 店主の通り道から60m以内に[銀行](bank.md)があると、得られる金が1.5倍になります。商店を選択すると、自分の銀行が表示されます。
- 資材がなくなると、取引は止まります。

## 防御 <!-- #defence -->

- **強度：** 300。
- **弱点：** 兵士の攻撃はほとんど効きません（一撃につき0.1）。有効なのは攻城兵器、工兵、火です（[攻城戦](../mechanics/siege.md#structural-damage)）。
- **火災：** 火矢が当たるたびに、5%の確率で燃え始めます。放っておくと火は大きくなり、やがて建物が焼け落ちます。25m以内の建物に燃え移ることもあります。農民に[火を消す](../commands/extinguish.md)よう命じましょう。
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
- **建設すると解放されるもの：** [酒場](tavern-wood.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [商店の取引を休止](../commands/pause-shopping.md)
- [商店の取引を再開](../commands/continue-shopping.md)
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- 資材が必要なときは、[商店の取引を休止](../commands/pause-shopping.md)と[商店の取引を再開](../commands/continue-shopping.md)で、取引を止めたり再開したりできます。
- 一つの銀行のまわりに、商店をいくつも建てましょう。
- 商店があると、酒場を建てられます。
