---
title: 城壁を建設
order: 10
translation-of: b79ccfaf240a
---

# 城壁を建設

<!-- gen:icon -->
![城壁を建設](game:interface/icons/sic_build_civic.tga)
<!-- /gen:icon -->

## 役割 <!-- #role -->

農民か工兵に、建設中の城壁の作業をさせます。ボタンを押すと、最も近い建設中の城壁か城門を探し、近くになくなるまで一つずつ仕上げていきます。（城壁の線は、[木柵](../buildings/stockade.md)など各城壁の建設ボタンで引きます。）

## 仕組み <!-- #how-it-works -->

- **対象：** 50m以内にあり、作業中の人数が二人に満たない、最も近い未完成の城壁、角、城門です。一つ終えるたびに探し直すので、より近いところへ先に移ることもあります。
- **速さ：** 一人ごとに、毎秒決まった割合ずつ進みます。一人で一つを仕上げる時間は、[木柵](../buildings/stockade.md)と[杭柵](../buildings/palings.md)が5秒、[強化城壁](../buildings/unaligned-wall.md)と[胸壁](../buildings/technological-wall.md)が10秒、[城塁](../buildings/celestial-wall.md)が15秒、城門はどれも20秒です。二人なら半分の時間で済みます。
- **制限：** 一つにつき二人までです。残りは次の部分に取りかかります。
- **費用：** それ以上かかりません。城壁の費用は配置したときに支払います。
- **終了：** 50m以内に未完成の部分がなくなると命令は終わり、作業していたユニットは待機します。

## 使えるユニットと建物 <!-- #offered-by -->

<!-- gen:trained -->
- **使えるユニットと建物：** [工兵](../units/sapper.md)、[農民](../units/peasant.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- なし。そのユニットや建物があればいつでも使えます。
<!-- /gen:needs -->

