---
title: 資源を届ける（建物へ）
order: 10
translation-of: 29e414bb03bd
---

# 資源を届ける（建物へ）

## 役割 <!-- #role -->

ユニットが持っているものを、資源を受け入れる建物へ運びます。資源を集めるユニットは、荷がいっぱいになると自動で運びます。何かを持っている間に、自分の倉庫などを右クリックして命じることもできます（カーソルが配達カーソルに変わります）。

## 仕組み <!-- #how-it-works -->

- **行き先：** 自分の[荘園](../buildings/manor.md)（または天守、城、宮殿）、[倉庫](../buildings/warehouse-stone.md)、[村](../buildings/village-wood.md)です。どれをクリックしても、必ず最も近いところへ向かいます。
- **備蓄に入れる：** 本拠地か倉庫に届けると、資源はそのまま備蓄に入ります。村に届けた場合は、[荷車](../units/cart.md)がその先へ運ぶまで村の蓄えに残ります（[村の資源を備蓄へ運ぶ](transport-resources-from-village-to-global-stocks.md)）。
- **届く量：** 木材と金はそのまま、石材は一つにつき資材2になります。食料は、軍が食べる分が引かれます（[維持費の負担](../mechanics/population-and-food.md#the-upkeep-penalty)）。軍の食べる量が農民の支えられる量を超えていると、届けた農民の上に印が出ます。
- **荷降ろし：** すべてを一度に降ろします。資源を集めるユニットはその後仕事に戻ります。単独で命じた場合は、そこで命令が終わります。
- **安息日：** 届けるたびに、七回に一度の安息日までの回数に数えられます（[教会とメイポール](../mechanics/peasants-and-work.md#church-and-maypole)）。

## 使えるユニットと建物 <!-- #offered-by -->

<!-- gen:trained -->
- **使えるユニットと建物：** [商人](../units/merchant.md)、[荷車](../units/cart.md)、[補給馬車](../units/supply-wagon.md)、[農民](../units/peasant.md)
- 専用のボタンはありません。目標を右クリックして命じます（[命令](../controls/orders.md#the-right-click)を参照）。
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- なし。そのユニットや建物があればいつでも使えます。
<!-- /gen:needs -->

