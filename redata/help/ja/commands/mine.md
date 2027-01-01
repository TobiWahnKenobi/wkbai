---
title: 石を採掘
order: 10
translation-of: cb998b80a763
---

# 石を採掘

<!-- gen:icon -->
![石を採掘](game:interface/icons/sic_mine.tga)
<!-- /gen:icon -->

## 役割 <!-- #role -->

[農民](../units/peasant.md)を岩場へ送り、石を切り出させます。岩場を右クリックします。カーソルは採掘の印に変わります。石材だけの備蓄はありません。届けた石1つにつき、資材が2増えます。

## 仕組み <!-- #how-it-works -->

- **目標：** まだ石の残っている岩場。ボタンはなく、右クリックで命じます。
- **速度：** つるはしのひと振りで石1。石10で荷がいっぱいになり、届けると資材20になります。
- **岩場：** 掘るにつれて小さくなり、空になると消えます。すると採掘していた農民は、元の岩場から30m以内で最も近い岩場へ移ります。なければ、自分から70m以内で探します。
- **運び先：** 資源を集めるほかの農民と同じく、自分の最も近い本拠地、[倉庫](../buildings/warehouse-stone.md)、[村](../buildings/village-wood.md)のどれかです（[資源を届ける](deliver-resources-to-deliverable-building.md)）。石には風車や製材所のようなボーナスはありません。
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

