---
title: 避難（鐘を鳴らす）
order: 10
translation-of: 165106860f00
---

# 避難（鐘を鳴らす）

<!-- gen:icon -->
![避難（鐘を鳴らす）](game:interface/icons/SIC_Bell.tga)
<!-- /gen:icon -->

## 役割 <!-- #role -->

警報を鳴らします。自分の[農民](../units/peasant.md)全員が仕事をやめ、建物に隠れます。襲撃者が来たときに使います。

## 仕組み <!-- #how-it-works -->

- **対象：** どこにいても、自分の農民全員。ただし、敵の異端の教えに耳を傾けている者を除きます。
- **行き先：** 農民は自分の仕事（畑仕事、伐採、石や金の採掘、店番、建設、修理）を覚えておき、200m以内で[駐留](garrison.md)の空きがある最も近い自分の建物へ向かいます。着いたときに満員なら、次の建物を試します。
- **音：** 自分に警報が聞こえます。
- **制限：** 鐘を鳴らせるのは一度だけです。[避難（農民を呼び戻す）](recall-peasants.md)で農民を外に出すまで、ボタンは表示されません。[ヴァルハラモード](../mechanics/victory-conditions.md#valhalla-mode)では使えません。

## 使えるユニットと建物 <!-- #offered-by -->

<!-- gen:trained -->
- **使えるユニットと建物：** [ルネサンス城](../buildings/castle-tech.md)、[ルネサンス天守](../buildings/keep-tech.md)、[ルネサンス宮殿](../buildings/palace-tech.md)、[帝国城](../buildings/castle-celestial.md)、[帝国天守](../buildings/keep-celestial.md)、[帝国宮殿](../buildings/palace-celestial.md)、[異教城](../buildings/castle-pagan.md)、[異教天守](../buildings/keep-pagan.md)、[異教宮殿](../buildings/palace-pagan.md)、[荘園](../buildings/manor.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- なし。そのユニットや建物があればいつでも使えます。
<!-- /gen:needs -->

## ヒント <!-- #tips -->

- 襲撃者が現れたら鐘を鳴らし、危険が去ったら[避難（農民を呼び戻す）](recall-peasants.md)で仕事に戻しましょう。
- 200m以内に空きのある建物がない農民は、外に残ります。
