---
title: 商人
order: 10
translation-of: 5feb42ec389e
---

# 商人

<!-- gen:icon -->
![商人](game:interface/icons/characters/unaligned_merchant.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Merchant
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 食料100、金20 |
| 食料消費 | 2 |
| 耐久力 | 80 |
| 防御力 | 5（正面5、側面3.75、背面0.5） |
| 近接攻撃 | 8、1.5秒ごと |
| 速度 | 4 |
| 視界 | 5 (25m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

商人は木材を金に換えます。[倉庫](../buildings/warehouse-stone.md)で食料100と金20で訓練します。[商店](../buildings/shop-stone.md)で農民の1.5倍を稼ぎ、金を持ち帰ります。耐久力は80で、戦力にはなりません。

## 能力 <!-- #abilities -->

- **[商店で取引](../commands/shop.md)：** ほかに誰も使っていない自分の商店で取引します。1回の取引（約2.75秒）で備蓄の木材を1使い、金0.42を稼ぎます（農民は0.28）。金は20まで運べます。木材にして約48分です。
- **銀行：** 帰り道の60m以内（または村より近く）に自分の[銀行](../buildings/bank.md)があれば立ち寄り、運ぶ金が5割増えて30になります。
- 木材がなくなるか、商店が休止されると、仕事をやめます。

## 有利な相手 <!-- #strong-against -->

- なし。身を守るためにしか戦いません（一撃8）。

## 不利な相手 <!-- #weak-against -->

- **すべての敵：** 襲撃部隊や軽騎兵にはすぐ倒されます。[大天使](michael.md)、[アバドン](abaddon.md)、[ベヒモス](behemoth.md)からは逃げ出します。

## 訓練・建設する場所 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **訓練する建物：** [倉庫](../buildings/warehouse-stone.md)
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
- [品物を金に換える](../commands/convert-goods-to-gold.md)
- [商店で取引](../commands/shop.md)
- [資源を届ける（建物へ）](../commands/deliver-resources-to-deliverable-building.md)
- [駐留](../commands/garrison.md)
- [船に乗る](../commands/board-vessel.md)
- [弾薬を補充](../commands/resupply.md)
- [次に選ぶユニットを護衛](../commands/guard.md)
- [逃走](../commands/run-away.md)
- [移動](../commands/move.md)
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- 金鉱が尽きても、木材に余裕がある限り、商人は安定した金の収入源になります。
- 商店の近くに銀行を建てましょう。毎回の運ぶ金が5割増えます。
- 行き来する道は短くし、敵の巡回から離しましょう。
