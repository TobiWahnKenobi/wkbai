---
title: 村
order: 10
translation-of: 13dc80f15342
---

# 村

<!-- gen:icon -->
![村](game:interface/icons/buildings/village.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Village Wood
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 木材300 |
| 建設時間 | 30秒 |
| 強度（建物の頑丈さ） | 400 |
| 修理費用 | 木材300 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

村は、荘園から離れた農民の小さな集落です。農民と荷車を訓練し、近くで集めた資源を受け取って、荷車で荘園へ送ります。ほかの建物のほとんどは、先に村がないと建てられません。

## 効果 <!-- #what-it-does -->

- **保管：** 近くで働く農民は、荘園まで歩かずにここへ資源を届けます。資源は村の蔵に置かれます。
- **荷車：** 完成すると、いちばん近い荘園が無料で[荷車](../units/cart.md)を一台送ってきます。荷車は一度に最大500を備蓄へ運びます（[資源の運搬](../mechanics/resources.md#carrying-and-delivering)）。
- **訓練：** 農民と荷車。
- **損失：** 資源が残ったまま破壊されると、資源袋になって地面に散らばり、誰の農民でも拾えます。
- **補給線：** [陸の補給線を設定](../commands/set-up-overland-supply-route.md)で、荷車の通る経路を決めます。

## 防御 <!-- #defence -->

- **強度：** 400。
- **弱点：** 兵士の攻撃はほとんど効きません（一撃につき0.1）。有効なのは攻城兵器、工兵、火です（[攻城戦](../mechanics/siege.md#structural-damage)）。
- **火災：** 火矢が当たるたびに、15%の確率で燃え始めます。放っておくと火は大きくなり、やがて建物が焼け落ちます。25m以内の建物に燃え移ることもあります。農民に[火を消す](../commands/extinguish.md)よう命じましょう。
- **修理：** 農民が[修理](../commands/repair.md)します。費用は修理が進むにつれて少しずつ支払います（[強度と修理](../mechanics/buildings-and-construction.md#strength-damage-and-repair)）。

## 建設するユニット <!-- #built-by -->

<!-- gen:trained -->
- **建設するユニット：** [農民](../units/peasant.md)
- **由来：** 建設：[帝国城](castle-celestial.md)、建設：[異教城](castle-pagan.md)、建設：[ルネサンス城](castle-tech.md)、建設：[帝国天守](keep-celestial.md)、建設：[異教天守](keep-pagan.md)、建設：[ルネサンス天守](keep-tech.md)、建設：[荘園](manor.md)、建設：[帝国宮殿](palace-celestial.md)、建設：[異教宮殿](palace-pagan.md)、建設：[ルネサンス宮殿](palace-tech.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- 費用のほかに条件はありません。
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- **訓練できるもの：** [農民](../units/peasant.md)、[荷車](../units/cart.md)
- **建設すると解放されるもの：** [兵舎](barracks-stone.md)、[教会](church-stone.md)、[港](dock-wood.md)、[ギルド会館](guildhall-stone.md)、[メイポール](maypole.md)、[商店](shop-stone.md)、[厩舎](stables.md)、[普通の農場](standard-farm.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [陸の補給線を設定](../commands/set-up-overland-supply-route.md)
- [補給線を解除](../commands/clear-supply-route.md)
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- 肥沃な農地、森、鉱脈のそばに建てて、歩く手間を省きましょう。
- 村の資源を備蓄へ運ぶのは荷車です。道を守りましょう。
- 遠くの村に資源をためこまないようにしましょう。村が落ちると、残っている資源は敵の手に渡ります。
- 農場、兵舎、厩舎、教会、メイポール、ギルド会館、商店、港を建てられるようになります。
