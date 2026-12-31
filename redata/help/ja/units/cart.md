---
title: 荷車
order: 10
translation-of: 8244ef2a7335
---

# 荷車

<!-- gen:icon -->
![荷車](game:interface/icons/characters/unaligned_cart.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Cart
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 食料50、木材50 |
| 耐久力 | 400 |
| 防御力 | 5（正面5、側面3.5、背面0.5） |
| 近接攻撃 | 15、2秒ごと |
| 速度 | 5 |
| 視界 | 5 (25m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

荷車は資源を運びます。食料、木材、金を合わせて500まで積み、村や港から備蓄へ、または資源を受け取る建物へ届けます。耐久力は400、正面の防御力は5ですが、一撃15では身を守れません。

## 訓練・建設する場所 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **訓練する建物：** [ルネサンス城](../buildings/castle-tech.md)、[ルネサンス天守](../buildings/keep-tech.md)、[ルネサンス宮殿](../buildings/palace-tech.md)、[帝国城](../buildings/castle-celestial.md)、[帝国天守](../buildings/keep-celestial.md)、[帝国宮殿](../buildings/palace-celestial.md)、[村](../buildings/village-wood.md)、[異教城](../buildings/castle-pagan.md)、[異教天守](../buildings/keep-pagan.md)、[異教宮殿](../buildings/palace-pagan.md)、[荘園](../buildings/manor.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- 訓練する建物と費用のほかに条件はありません。
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- なし。建物、ユニット、研究を解放しません。
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [占領](../commands/capture.md)
- [停止](../commands/halt.md)
- [尋問](../commands/interrogate.md)
- [船に乗る](../commands/board-vessel.md)
- [弾薬を補充](../commands/resupply.md)
- [村の資源を備蓄へ運ぶ](../commands/transport-resources-from-village-to-global-stocks.md)
- [資源を届ける（荷車、村へ戻る）](../commands/cart-deliver-resources-to-deliverable-building-and-return-to-village.md)
- [資源を届ける（建物へ）](../commands/deliver-resources-to-deliverable-building.md)
- [次に選ぶユニットを護衛](../commands/guard.md)
- [逃走](../commands/run-away.md)
- [移動](../commands/move.md)
<!-- /gen:commands -->

## 能力 <!-- #abilities -->

- **[村の資源を備蓄へ運ぶ](../commands/transport-resources-from-village-to-global-stocks.md)：** 村か港を右クリックします。荷車は資源が50以上たまるのを待って積み込み、村の補給線の先か、最も近い宮殿、倉庫、村へ運び、戻ってきます。別の命令を出すまで、これを繰り返します。
- [**資源を届ける（建物へ）**](../commands/deliver-resources-to-deliverable-building.md)と[**資源を届ける（荷車、村へ戻る）**](../commands/cart-deliver-resources-to-deliverable-building-and-return-to-village.md)は、資源を受け取る建物へ積み荷を運びます。
- **御者を失うと：** 荷車の耐久力が4分の1（100）まで減ると、御者が殺されます。荷車は止まり、積み荷は残りますが、耐久力は40しかありません。[荷車を引き取る](../commands/take-cart.md)を使える兵士（弓兵、銃兵、投槍兵、蛮族、騎士など）なら、誰でも乗り込めます。荷車は乗り込んだ兵士のプレイヤーのものになり、耐久力は全快、積み荷もそのままです。
- [コグ船](cog.md)で運べます。兵士3人ぶんの場所を取ります。

## 有利な相手 <!-- #strong-against -->

- なし。運ぶためのユニットです。

## 不利な相手 <!-- #weak-against -->

- **略奪者：** 騎兵、蛮族、投槍兵はすぐに御者を殺します。矢は1本10を与えます。

## ヒント <!-- #tips -->

- 荘園から遠い村は、荷車がなければ資源を持ち帰れません。あいだの道を守りましょう。
- 敵の荷車が御者を失ったら、弓兵か騎兵を送って積み荷ごと奪いましょう。
- 前線の近くに荷車だけを置いてはいけません。
