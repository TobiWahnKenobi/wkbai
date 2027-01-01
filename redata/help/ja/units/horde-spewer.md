---
title: 蜘蛛の悪魔
order: 10
translation-of: 9d6e5bdffd05
---

# 蜘蛛の悪魔

<!-- gen:icon -->
![蜘蛛の悪魔](game:interface/icons/characters/pagan_horde_spewer.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Horde Spewer
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 食料300、金25 |
| 食料消費 | 3 |
| 耐久力 | 500 |
| 防御力 | 10（正面2、側面0、背面0） |
| 飛び道具の攻撃 | 30、4秒ごと、射程30m |
| 速度 | 10 |
| 視界 | 6 (30m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

蜘蛛の悪魔は[環状列石](../buildings/henge.md)から現れる足の速い異教の怪物です。速度10、耐久力500で、酸を吐いて前方のすべてを焼きます。防御力はほとんどなく（正面2、ほかは0）、近接攻撃はできません。

## 訓練・建設する場所 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **訓練する建物：** [環状列石](../buildings/henge.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- 建設：[ウィッカーマン](../buildings/wickerman.md)
- 異教または中立の陣営のみ。[教会](../buildings/church-stone.md)を建てる（帝国の道）とボタンは消えます。
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- なし。建物、ユニット、研究を解放しません。
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [占領](../commands/capture.md)
- [停止](../commands/halt.md)
- [闇の門に入る](../commands/enter-dark-portal.md)
- [酸を吐く](../commands/spew-acid.md)
- [射撃中止](../commands/hold-fire.md)
- [自由射撃](../commands/fire-at-will.md)
- [弾薬を補充](../commands/resupply.md)
- [次に選ぶユニットを護衛](../commands/guard.md)
- [逃走](../commands/run-away.md)
- [移動](../commands/move.md)
<!-- /gen:commands -->

## 能力 <!-- #abilities -->

- **[酸を吐く](../commands/spew-acid.md)：** 前方に広がる幅45°、長さ35mの扇形の中で、敵のユニットに30、敵の建物に50のダメージを与えます。防御力は効きません。約30mの距離から吐きます。
- **酸の量：** 150まで入るマナバーで、最初は満タンです。1回に25使うので、満タンから6回吐けます。毎秒約1ポイントずつひとりでにたまり、[補給馬車](supply-wagon.md)がいると速くなります。
- [**射撃中止**](../commands/hold-fire.md)と[**自由射撃**](../commands/fire-at-will.md)で、自動で吐くかどうかを切り替えます。
- **悪魔：** 聖なる炎のダメージが2倍になり、[悪魔祓い](../commands/exorcism.md)も効きます。緑の成長で木に変えられることはありません。

## 有利な相手 <!-- #strong-against -->

以下のダメージは、1撃または1発ごとの値です。研究、経験、高さ、隊形の補正は含みません。攻撃から、当たった面の防御力を引いた値です（[戦闘](../mechanics/combat.md)を参照）。

- **密集した部隊：** 扇形の中の全員に、防御力に関係なく30を与えます。2回吐けば、弓兵や銃兵（耐久力50）のかたまりを倒せます。
- **重歩兵、攻城兵器、建物：** 一定のダメージは防御力を無視し、建物には1回50で、家にも城壁にも効きます。ゲームの評価では、重歩兵、騎兵、攻城兵器に有利です。

## 不利な相手 <!-- #weak-against -->

- **精霊：** ゲームの評価では蜘蛛の悪魔に有利で、自軍のほかの攻撃もものともしません。
- **たどり着いたものすべて：** 防御力2では、矢は13、騎士は27を与えます。酸を使い切ると、反撃できません。
- **[異端審問官](inquisitor.md)：** 聖なる炎は1発58、悪魔祓いは最大200です。

## ヒント <!-- #tips -->

- 足の速さを生かしましょう。駆け込み、密集した隊形や弓兵のかたまりに酸を浴びせ、駆け去ります。
- マナバーに気をつけましょう。25を切ると何もできません。
- 相手にするときは部隊を散らし、酸が切れているあいだに騎兵を送りましょう。
