---
title: 偵察
order: 10
translation-of: 07505454e68c
---

# 偵察

<!-- gen:icon -->
![偵察](game:interface/icons/SIC_Recon.tga)
<!-- /gen:icon -->

## 役割 <!-- #role -->

[斥候](../units/scout.md)が、危険を避けながら、自分の判断で敵の土地を探索します。

## 仕組み <!-- #how-it-works -->

- **命じ方：** 斥候を選び、ボタンをクリックします。探索中、ボタンは[探索をやめる](stop-recon.md)になります。
- **行き先：** 敵の荘園、天守、城、宮殿、[倉庫](../buildings/warehouse-stone.md)の中から無作為に1つを選んで向かいます。着くと、次の行き先を選びます。敵が2人以上いる場合、直前に見たプレイヤーのところへは続けて行きません。
- **危険：** 自分を倒せる敵（軽歩兵、軽騎兵、塔、砦、城門、荘園、宮殿）を見つけたときや、傷ついたときは、その敵と、そこから50m以内の敵から約100m離れ、それから探索を続けます。
- **回復：** 耐久力が半分を切ると、修道士のいる[修道院](../buildings/monastery.md)があれば、そこで回復してから探索を続けます。
- **制限：** [ヴァルハラモード](../mechanics/victory-conditions.md#valhalla-mode)では使えません。

## 使えるユニットと建物 <!-- #offered-by -->

<!-- gen:trained -->
- **使えるユニットと建物：** [斥候](../units/scout.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- なし。そのユニットや建物があればいつでも使えます。
<!-- /gen:needs -->

