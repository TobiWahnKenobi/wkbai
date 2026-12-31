---
title: 天文台
order: 10
translation-of: 45328e26ec7a
---

# 天文台

<!-- gen:icon -->
![天文台](game:interface/icons/buildings/observatory.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Observatory
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 木材300、金300 |
| 建設時間 | 140秒 |
| 強度（建物の頑丈さ） | 1000 |
| 修理費用 | 木材300、金300 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

天文台は遠くを見渡し、大がかりな兵器を設計する場所です。[トレビュシェット](../upgrades/trebuchet.md)と[望遠鏡](../upgrades/telescope.md)を研究でき、見張り場を置いて遠くの土地を見ることもできます。完成すると天守がルネサンス城になり、終盤の建物とユニットが数多く解放されます。

## 効果 <!-- #what-it-does -->

- **研究：** [トレビュシェット](../upgrades/trebuchet.md)と[望遠鏡](../upgrades/telescope.md)。
- **見張り場：** マナは1.9秒ごとに2ずつ、最大100までたまります（約95秒）。満タンになったら、見張り場のボタンでマップの好きな場所を選べます。まわり約40mが約20秒間見え、範囲はしだいに狭まります。その後、マナはまた最初からたまります。研究中は使えません。
- **ルネサンス城：** 完成すると、天守がルネサンス城になります。

## 防御 <!-- #defence -->

- **強度：** 1000。
- **弱点：** 兵士の攻撃はほとんど効きません（一撃につき0.1）。有効なのは攻城兵器、工兵、火です（[攻城戦](../mechanics/siege.md#structural-damage)）。
- **火災：** 火矢が当たるたびに、5%の確率で燃え始めます。放っておくと火は大きくなり、やがて建物が焼け落ちます。25m以内の建物に燃え移ることもあります。農民に[火を消す](../commands/extinguish.md)よう命じましょう。
- **修理：** 農民が[修理](../commands/repair.md)します。費用は修理が進むにつれて少しずつ支払います（[強度と修理](../mechanics/buildings-and-construction.md#strength-damage-and-repair)）。

## 建設するユニット <!-- #built-by -->

<!-- gen:trained -->
- **建設するユニット：** [農民](../units/peasant.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- 建設：[製材所](sawmill.md)または建設：[風車](windmill.md)
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- **ここで研究できるもの：** [トレビュシェット](../upgrades/trebuchet.md)、[望遠鏡](../upgrades/telescope.md)
- **建設すると解放されるもの：** [爆薬荷車](../units/explosive-cart.md)、[秘術院](arcanum.md)、[銀行](bank.md)、[写字室](scriptorium.md)、[大学](university.md)、[胸壁へのアップグレード](../upgrades/unaligned-wall-to-technological-wall.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [建設](../commands/build.md)
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- 攻める前に敵の町をのぞきましょう。[見張り場](observation-point.md)を置けば、何があるかわかります。
- 天文台があれば、銀行と大学に加え、写字室（大聖堂も必要）と秘術院（月の神殿も必要）も建てられるようになります。
