---
title: 資材を集める
order: 10
translation-of: 1f10e4cf3e27
---

# 資材を集める

<!-- gen:icon -->
![資材を集める](game:interface/icons/SIC_Chop_Wood.tga)
<!-- /gen:icon -->

## 役割 <!-- #role -->

[農民](../units/peasant.md)に木を伐らせます。木材は資材になります。木を右クリックします。カーソルが伐採カーソルに変わります。

## 仕組み <!-- #how-it-works -->

- **対象：** まだ木材が残っていて、伐っている農民が五人に満たない木です。
- **速さ：** 一振りごとに木材1、2秒に一振りです。約20秒で、持てる量の10になります。
- **木がなくなると：** 木材を取り尽くした木は消えます。農民は、伐っていた場所から25m以内にある、空きのある最も近い木に移ります。
- **運び込み：** 荷がいっぱいになると、自分の最も近い[荘園](../buildings/manor.md)（または天守、城、宮殿）、[倉庫](../buildings/warehouse-stone.md)、[村](../buildings/village-wood.md)へ運び、また戻ってきます（[資源を届ける](deliver-resources-to-deliverable-building.md)）。
- **製材所：** 道中40m以内に自分か同盟者の[製材所](../buildings/sawmill.md)があれば、そこに6秒間立ち寄り、荷が二倍になります（[改良型製材所](../upgrades/advanced-sawmill.md)の研究後は×2.5）。
- **安息日：** 七回に一度、近くに教会かメイポールがあれば立ち寄ります（[教会とメイポール](../mechanics/peasants-and-work.md#church-and-maypole)）。
- **制限：** 一本の木につき五人までです。[憑依](possess.md)されたユニットには命じられません。

## 使えるユニットと建物 <!-- #offered-by -->

<!-- gen:trained -->
- **使えるユニットと建物：** [農民](../units/peasant.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- なし。そのユニットや建物があればいつでも使えます。
<!-- /gen:needs -->

## ヒント <!-- #tips -->

- 村や荘園に近い森なら、歩く時間を節約できます。森の端に製材所を建てれば、どの荷も二倍になります。
- 建物の集合地点を木に設定すると、新しい農民はまっすぐ伐採に向かいます。
