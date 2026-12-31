---
title: 異端審問官
order: 10
translation-of: 3bec3818ffc0
---

# 異端審問官

<!-- gen:icon -->
![異端審問官](game:interface/icons/characters/celestial_Inquisitor.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Inquisitor
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 食料200、金50 |
| 食料消費 | 6 |
| 耐久力 | 100 |
| 防御力 | 5（正面5、側面3.75、背面0.5） |
| 近接攻撃 | 15、2秒ごと |
| 飛び道具の攻撃 | 30、5秒ごと、射程70m |
| 建物へのダメージ | 25（1発ごと） |
| 速度 | 4 |
| 視界 | 14 (70m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

異端審問官は[大聖堂](../buildings/cathedral-stone.md)で訓練する帝国の魔女狩り人です。異端者を火刑にし、悪魔を祓い、追放し、70m先の敵に聖なる炎を放ちます。耐久力100、正面の防御力5で、矢への防御力があります。

## 訓練・建設する場所 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **訓練する建物：** [大聖堂](../buildings/cathedral-stone.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- 建設：[大天使像](../buildings/michael-statue.md)
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- なし。建物、ユニット、研究を解放しません。
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [占領](../commands/capture.md)
- [停止](../commands/halt.md)
- [射撃中止](../commands/hold-fire.md)
- [異端者を火刑に](../commands/burn-heretic.md)
- [悪魔祓い](../commands/exorcism.md)
- [悪魔を追放](../commands/banish.md)
- [尋問](../commands/interrogate.md)
- [聖なる炎](../commands/holy-fire.md)
- [祈り](../commands/pray-at-church.md)
- [正義の祈り](../commands/pray-for-righteousness.md)
- [弾薬を補充](../commands/resupply.md)
- [兵士を農民に戻す](../commands/military-unit-convert-to-peasant.md)
- [駐留](../commands/garrison.md)
- [船に乗る](../commands/board-vessel.md)
- [次に選ぶユニットを護衛](../commands/guard.md)
- [逃走](../commands/run-away.md)
- [移動](../commands/move.md)
<!-- /gen:commands -->

## 能力 <!-- #abilities -->

力には90まで入る自分のマナバーを使います。毎秒約1ポイントずつひとりでにたまり、補給馬車では補充できません。

- **[聖なる炎](../commands/holy-fire.md)：** 1発につきマナ15なので、満タンから6発撃てます。約5秒ごとに1発、射程70mで、目標がはっきり見えている必要があります。ダメージ30、建物へのダメージ25で、着弾点から8m以内のユニットは10分の1を受けます。**悪魔にはダメージが2倍になります。**
- **[悪魔祓い](../commands/exorcism.md)：** マナ15、70m、悪魔にだけ使えます。200のダメージを、目標から10m以内にいる同じプレイヤーの悪魔で分け合います。1体だけなら200をすべて受けます。
- **[悪魔を追放](../commands/banish.md)：** 50m、マナが20以上必要です。悪魔に残っている耐久力17につきマナ1を使います。マナが足りれば、悪魔は持ち主の宮殿へ送り返されます。
- **[異端者を火刑に](../commands/burn-heretic.md)：** 異端を説く農民に歩み寄り、火あぶりにします。
- 教会での[**祈り**](../commands/pray-at-church.md)（信仰心4：礼拝する農民がより多くを持ち帰る）と、大聖堂での[**正義の祈り**](../commands/pray-for-righteousness.md)も使えます。正義の祈りは、[司教](bishop.md)の神の御業に使うマナを、異端審問官1人につき毎秒約0.9ためます。

悪魔とは、うめく群れ、サキュバス、女大祭司、大ドルイド、蜘蛛の悪魔、デスワーム、フォモールの怪物、各種の精霊、ベヒモス、アバドンです。

## 有利な相手 <!-- #strong-against -->

以下のダメージは、1撃または1発ごとの値です。研究、経験、高さ、隊形の補正は含みません。攻撃から、当たった面の防御力を引いた値です（[戦闘](../mechanics/combat.md)を参照）。

- **異教の術者と怪物：** 聖なる炎は[大ドルイド](arch-druid.md)や蜘蛛の悪魔に58、[サキュバス](succubus.md)や[女大祭司](high-priestess.md)に55、ベヒモスやアバドンにも35を与えます。悪魔祓いは最大200です。
- **弓兵：** 矢への防御力のおかげで、正面からの矢は何も通りません。ゲームの評価では、弓兵と攻城兵器に有利です。

## 不利な相手 <!-- #weak-against -->

- **普通の兵士：** 騎士には聖なる炎も18しか与えません。耐久力は100で、騎士の一撃は24、銃弾は15を与えてきます。
- **マナ切れ：** 6発撃つと、次の1発ごとに約15秒かかります。

## ヒント <!-- #tips -->

- 敵のサキュバス、大ドルイド、女大祭司、怪物に向かわせましょう。最も役に立つ相手です。
- 悪魔祓いは、最大の悪魔か、固まった悪魔の群れのためにとっておきましょう。
- 前に重歩兵を置きましょう。戦列は支えられません。
