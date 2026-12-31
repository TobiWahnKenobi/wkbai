---
title: 銀行
order: 10
translation-of: 485136cd4ac9
---

# 銀行

<!-- gen:icon -->
![銀行](game:interface/icons/buildings/Bank.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Bank
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 木材600 |
| 建設時間 | 60秒 |
| 強度（建物の頑丈さ） | 300 |
| 修理費用 | 木材600 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

銀行は、ルネサンス側が終盤に建てる経済の建物です。費用は木材600で、天文台が必要です。純粋な道に進む（大天使像かウィッカーマンを建てる）と、建てられなくなります。

## 効果 <!-- #what-it-does -->

- **商店の金が増加：** 店主が60m以内を通ると、取引で得る金が1.5倍になります（[金](../mechanics/resources.md#gold)）。銀行を選択すると、60mの範囲が表示されます。
- 銀行だけでは何の効果もありません。まわりに商店が必要です。

## 防御 <!-- #defence -->

- **強度：** 300。
- **弱点：** 兵士の攻撃はほとんど効きません（一撃につき0.1）。有効なのは攻城兵器、工兵、火です（[攻城戦](../mechanics/siege.md#structural-damage)）。
- **火災：** 火矢が当たるたびに、7.5%の確率で燃え始めます。放っておくと火は大きくなり、やがて建物が焼け落ちます。25m以内の建物に燃え移ることもあります。農民に[火を消す](../commands/extinguish.md)よう命じましょう。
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
- 新しいものはありません。ユニットの訓練も研究もできません。
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- 固有の命令はありません。
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- もろい建物です（強度300）。城壁の内側に建てましょう。
- 商店で囲むように、その真ん中に建てましょう。
