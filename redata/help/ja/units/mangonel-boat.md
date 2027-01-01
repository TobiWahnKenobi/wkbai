---
title: キャラック船
order: 10
translation-of: bbc892ecab4a
---

# キャラック船

<!-- gen:icon -->
![キャラック船](game:interface/icons/characters/unaligned_Mangonel_Boat.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Mangonel Boat
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 木材600、金70 |
| 食料消費 | 3 |
| 耐久力 | 600 |
| 防御力 | 15（正面19、側面19、背面19） |
| 近接攻撃 | 20、2秒ごと |
| 飛び道具の攻撃 | 35、8秒ごと、射程150m |
| 建物へのダメージ | 25（1発ごと） |
| 速度 | 6 |
| 視界 | 20 (100m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

キャラック船は、投石機を積んだ軍船です。耐久力は600、防御力は全方向19。約8秒ごとに35の石弾（建物には25）を、15mから150mの範囲に投げます。[港](../buildings/dock-wood.md)で建造し、費用は木材600と金70です。ユニットは乗せられません。

## 能力 <!-- #abilities -->

- **[撃つ（マンゴネル）](../commands/fire-mangonel.md)：** 石弾が尽きることはありません。どの石弾も、着弾点から8m以内の全ユニットに、本来のダメージの10分の1から各自の防御力を引いたダメージを与えます。自軍や同盟軍も巻き込みます。
- **[修理（港で）](../commands/docking.md)：** 傷ついたキャラック船は、自分か同盟国の港で1秒に耐久力10ずつ、全快するまで修理されます。そのたびに木材1がかかります。

## 有利な相手 <!-- #strong-against -->

- **岸沿いの建物と部隊：** ほとんどの塔が届かない150mから攻撃できます。
- **陸の弓兵：** 防御力19には、矢はほとんど効きません。

## 不利な相手 <!-- #weak-against -->

- **至近距離からの攻撃：** 15mより近い相手には当てられません。
- 船を寄せての戦いは苦手で、近接攻撃は20です。

## 訓練・建設する場所 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **訓練する建物：** [港](../buildings/dock-wood.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- 建設：[秘術院](../buildings/arcanum.md)または建設：[武器庫](../buildings/armoury-stone.md)
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- なし。建物、ユニット、研究を解放しません。
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [停止](../commands/halt.md)
- [射撃中止](../commands/hold-fire.md)
- [自由射撃](../commands/fire-at-will.md)
- [撃つ（マンゴネル）](../commands/fire-mangonel.md)
- [次に選ぶユニットを護衛](../commands/guard.md)
- [修理（港で）](../commands/docking.md)
- [移動](../commands/move.md)
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- 岸沿いの建物を、相手の射程の外から打ち砕くのに使いましょう。
- 攻撃の合間には港へ戻して修理しましょう。
- 自軍が岸辺で戦っているときは、範囲ダメージに気をつけましょう。
