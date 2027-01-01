---
title: 爆薬荷車
order: 10
translation-of: d9694f37b101
---

# 爆薬荷車

<!-- gen:icon -->
![爆薬荷車](game:interface/icons/characters/Tech_Explosive_Cart.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Explosive Cart
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 食料200、金50 |
| 食料消費 | 3 |
| 耐久力 | 200 |
| 防御力 | 5（正面5、側面3.75、背面0.5） |
| 近接攻撃 | 10、2秒ごと |
| 速度 | 5 |
| 視界 | 7 (35m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

爆薬荷車は動く爆弾です。目標のそばまで走らせて[起爆](../commands/trigger-explosives.md)します。[武器庫](../buildings/armoury-stone.md)で食料200、金50で造れ、[天文台](../buildings/observatory.md)が必要です。耐久力200と矢への防御力がありますが、攻撃はできません。

## 訓練・建設する場所 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **訓練する建物：** [武器庫](../buildings/armoury-stone.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- 建設：[天文台](../buildings/observatory.md)
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- なし。建物、ユニット、研究を解放しません。
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [起爆](../commands/trigger-explosives.md)
- [船に乗る](../commands/board-vessel.md)
- [弾薬を補充](../commands/resupply.md)
- [次に選ぶユニットを護衛](../commands/guard.md)
- [逃走](../commands/run-away.md)
- [移動](../commands/move.md)
<!-- /gen:commands -->

## 能力 <!-- #abilities -->

- **[起爆](../commands/trigger-explosives.md)：** 30秒の導火線に火をつけます。残り時間はマナバーで分かります。導火線が燃えているあいだ、荷車の速度は5から8に上がります。そして爆発し、なくなります。
- **爆風：** 30m以内のユニットと建物すべてを、味方も含めて、防御力に関係なく襲います。真横では耐久力に最大480、建物に最大300のダメージを与え、離れるほど弱まり、30mでゼロになります。選択したときに見える円は、20mしかありません。
- **火矢：** 弓兵や火船の火矢を受けると、導火線に火がついていてもいなくても、3回に2回はその場で爆発します。
- **船の上：** [コグ船](cog.md)に乗せたまま爆発すると、コグ船も壊れます。
- **矢への防御力：** 矢と投槍のダメージは4分の1になります。

## 有利な相手 <!-- #strong-against -->

- **城門、城壁、建物：** 中心で建物に300のダメージです。
- **密集した隊形：** 中心の480は、最大級の怪物を除いて何でも倒します。

## 不利な相手 <!-- #weak-against -->

以下のダメージは、1撃または1発ごとの値です。研究、経験、高さ、隊形の補正は含みません。攻撃から、当たった面の防御力を引いた値です（[戦闘](../mechanics/combat.md)を参照）。

- **途中で捕まること：** 騎士の一撃は24を与え、荷車は反撃できません。
- **火矢：** 自分の部隊の中で爆発することがあります。

## ヒント <!-- #tips -->

- 目標に着く約30秒前に火をつけ、味方の部隊は30mより遠くに離しましょう。
- 城門と密集した隊形に使いましょう。
- 火矢を持つ敵の弓兵には近づけないようにしましょう。
