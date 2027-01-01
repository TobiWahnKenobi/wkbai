---
title: 民兵
order: 10
translation-of: b2cb2f98f759
---

# 民兵

<!-- gen:facts -->
```facts
blueprint: Militia
cost: none
```

<!-- facts:static -->
| | |
|---|---|
| 耐久力 | 80 |
| 防御力 | 10（正面7、側面2、背面0） |
| 近接攻撃 | 20、2秒ごと |
| 速度 | 4 |
| 視界 | 5 (25m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

民兵は、武器を取った農民です。[農民を徴集](../commands/convert-to-militia.md)すると、最寄りの荘園か[村](../buildings/village-wood.md)へ歩いていき、そこで武装します。費用はかからず、食料も消費しません。耐久力は80、2秒ごとに20の一撃、防御力は正面7（側面2、背面なし）。重歩兵に数えられますが、防げるのは襲撃部隊までで、本格的な軍には歯が立ちません。自分から仕事に戻ることはありません。

## 能力 <!-- #abilities -->

- **[農民に戻す](../commands/convert-to-peasant.md)：** 自分の荘園か村を指定します。民兵はそこへ歩いていき、2秒後に農民に戻ります。

## 有利な相手 <!-- #strong-against -->

- **襲撃部隊と軽装の歩兵：** [弓兵](archer.md)に一撃18、[ヴァンダヴァー蛮族](vandavar.md)に15を与えます。
- **農民などの民間人：** 防御力がほとんどありません。

## 不利な相手 <!-- #weak-against -->

- **本職の兵士：** [槍兵](spearman.md)は民兵に23を与え、受けるのは12です。[騎士](knight.md)なら四撃で倒します。
- **背面：** 防御力は0です。
- [大天使](michael.md)、[アバドン](abaddon.md)、[ベヒモス](behemoth.md)が来ると、待機中の民兵は逃げ出します。

## 訓練・建設する場所 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **由来：** [民兵に徴集](../commands/convert-to-militia.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- ほかの条件はありません。訓練する建物はありません。
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- なし。建物、ユニット、研究を解放しません。
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [占領](../commands/capture.md)
- [隊形に加わる](../commands/join-formation.md)
- [停止](../commands/halt.md)
- [自由攻撃](../commands/aggression.md)
- [陣地固守](../commands/passivity.md)
- [荷車を引き取る](../commands/take-cart.md)
- [闇の門に入る](../commands/enter-dark-portal.md)
- [尋問](../commands/interrogate.md)
- [農民に戻す](../commands/convert-to-peasant.md)
- [攻撃](../commands/attack.md)
- [駐留](../commands/garrison.md)
- [整列](../commands/formation.md)
- [弾薬を補充](../commands/resupply.md)
- [次に選ぶユニットを護衛](../commands/guard.md)
- [逃走](../commands/run-away.md)
- [移動](../commands/move.md)
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- 町が攻撃されたら徴集し、終わったら「[農民に戻す](../commands/convert-to-peasant.md)」で仕事に戻しましょう。
- 武器を取った農民の分だけ、資源を集める手が減ります。短い間にとどめましょう。
- ほかの重歩兵と同じように[整列](../commands/formation.md)できます。横隊を組むと少し頑丈になります。
