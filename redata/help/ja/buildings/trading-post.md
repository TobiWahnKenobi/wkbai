---
title: 交易所
order: 10
translation-of: a1f4debab25c
---

# 交易所

<!-- gen:icon -->
![交易所](game:interface/icons/buildings/trading_post.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Trading Post
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 木材175 |
| 建設時間 | 20秒 |
| 強度（建物の頑丈さ） | 500 |
| 修理費用 | 木材175 |
| 視界 | 30 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

交易所では斥候、蛮族、ヴァンダヴァー蛮族の襲撃隊を雇え、[視界共有](../upgrades/reconnaissance.md)も研究できます。遠くまで見える建物です（視界30）。

## 効果 <!-- #what-it-does -->

- **交易：** [商人](../units/merchant.md)が交易所で品物を積み（2秒ごとに1、最大10）、村、倉庫、本拠地のいずれかへ運びます。一回ごとに得られる金は、品物の数×距離÷400に距離÷50を足した額です。敵の交易所なら、さらに50が加わります。
- **貢ぎ物：** 交易所を持っている間は、食料、資材、金をほかのプレイヤーに送れます（[貢ぎ物](../mechanics/diplomacy.md#tributes)）。
- **見張り：** 遠くまで見えます（視界30、約150m）。
- **雇用と研究：** 斥候、蛮族、ヴァンダヴァー蛮族の襲撃隊の雇用と、[視界共有](../upgrades/reconnaissance.md)の研究。

## 防御 <!-- #defence -->

- **強度：** 500。
- **弱点：** 兵士の攻撃はほとんど効きません（一撃につき0.1）。有効なのは攻城兵器、工兵、火です（[攻城戦](../mechanics/siege.md#structural-damage)）。
- **火災：** 火矢が当たるたびに、15%の確率で燃え始めます。放っておくと火は大きくなり、やがて建物が焼け落ちます。25m以内の建物に燃え移ることもあります。農民に[火を消す](../commands/extinguish.md)よう命じましょう。
- **修理：** 農民が[修理](../commands/repair.md)します。費用は修理が進むにつれて少しずつ支払います（[強度と修理](../mechanics/buildings-and-construction.md#strength-damage-and-repair)）。

## 建設するユニット <!-- #built-by -->

<!-- gen:trained -->
- **建設するユニット：** [農民](../units/peasant.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- 費用のほかに条件はありません。
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- **訓練できるもの：** [斥候](../units/scout.md)、[蛮族](../units/barbarian.md)、[ヴァンダヴァー蛮族](../units/vandavar.md)
- **ここで研究できるもの：** [視界共有](../upgrades/reconnaissance.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [斥候を探す](../commands/scout-locator.md)
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- 序盤に斥候を安く出せます。
- 商人の届け先から遠い交易所ほど、一回のもうけが大きくなります。400m離れていれば、満載で約18の金になります。
- 蛮族とヴァンダヴァー蛮族の襲撃隊を雇うには、異教の建物（メイポール、聖なる森）が必要です。
