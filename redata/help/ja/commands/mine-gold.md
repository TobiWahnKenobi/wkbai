---
title: 金を採掘
order: 10
translation-of: d2da4cf50ad8
---

# 金を採掘

<!-- gen:icon -->
![金を採掘](game:interface/icons/SIC_Gold_Mine.tga)
<!-- /gen:icon -->

## 役割 <!-- #role -->

[農民](../units/peasant.md)を金鉱へ送り、金を掘らせます。金鉱を右クリックします。カーソルは採掘の印に変わります。

## 仕組み <!-- #how-it-works -->

- **目標：** まだ金の残っている金鉱。ボタンはなく、右クリックで命じます。
- **速度：** つるはしのひと振りで金1。金10で荷がいっぱいになります。
- **金鉱：** 掘るにつれて小さくなり、空になると消えます。すると採掘していた農民は、元の金鉱から30m以内で最も近い金鉱へ移ります。なければ、自分から70m以内で探します。
- **運び先：** 自分の最も近い本拠地、[倉庫](../buildings/warehouse-stone.md)、[村](../buildings/village-wood.md)のどれかです（[資源を届ける](deliver-resources-to-deliverable-building.md)）。金はそのままの量が備蓄に入ります。量を増やす建物はありません。
- **安息日：** 七回に一度、近くの教会へ立ち寄ります（[教会とメイポール](../mechanics/peasants-and-work.md#church-and-maypole)）。
- **制限：** [憑依](possess.md)されたユニットは、この命令を受けられません。

## 使えるユニットと建物 <!-- #offered-by -->

<!-- gen:trained -->
- **使えるユニットと建物：** [農民](../units/peasant.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- なし。そのユニットや建物があればいつでも使えます。
<!-- /gen:needs -->

