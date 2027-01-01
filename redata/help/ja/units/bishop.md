---
title: 司教
order: 10
translation-of: 6d7cf7e31c67
---

# 司教

<!-- gen:icon -->
![司教](game:interface/icons/characters/celestial_bishop.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Bishop
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 食料200、金50 |
| 食料消費 | 5 |
| 耐久力 | 100 |
| 防御力 | 5（正面5、側面3.75、背面0.5） |
| 近接攻撃 | 20、2秒ごと |
| 速度 | 4 |
| 視界 | 5 (25m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

司教は[大聖堂](../buildings/cathedral-stone.md)で訓練する帝国の高位の聖職者です。幻視、失明、疫病、冬、稲妻、天の怒り、地震、そして落ちる星ニガヨモギという神の御業を呼び起こします。耐久力100、正面の防御力5、一撃20で、矢への防御力があります。

## 訓練・建設する場所 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **訓練する建物：** [大聖堂](../buildings/cathedral-stone.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- 建設：[大聖堂](../buildings/cathedral-stone.md)
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- なし。建物、ユニット、研究を解放しません。
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [占領](../commands/capture.md)
- [幻視](../commands/inflict-vision.md)
- [失明の罰](../commands/inflict-blindness.md)
- [疫病](../commands/inflict-plague.md)
- [フィンブルの冬](../commands/inflict-fimblewinter.md)
- [稲妻](../commands/inflict-lightning.md)
- [天の怒り](../commands/inflict-firestorm.md)
- [地震](../commands/inflict-earthquake.md)
- [ニガヨモギの星](../commands/inflict-wormwood.md)
- [停止](../commands/halt.md)
- [尋問](../commands/interrogate.md)
- [攻撃](../commands/attack.md)
- [祈り](../commands/pray-at-church.md)
- [正義の祈り](../commands/pray-for-righteousness.md)
- [駐留](../commands/garrison.md)
- [弾薬を補充](../commands/resupply.md)
- [船に乗る](../commands/board-vessel.md)
- [次に選ぶユニットを護衛](../commands/guard.md)
- [逃走](../commands/run-away.md)
- [移動](../commands/move.md)
<!-- /gen:commands -->

## 能力 <!-- #abilities -->

**力の源：** 神の御業が使うのは、司教のマナではなく大聖堂のマナです（同盟者の大聖堂も数えます）。1回唱えると、すべての大聖堂から引かれます。大聖堂1つにたまるマナは最初100で、[十字軍](../upgrades/crusade.md)のあとは400、[魔女狩り](../upgrades/malleus-maleficarum.md)のあとは1000、[大天使像](../buildings/michael-statue.md)が完成すると1200です。十字軍のあと、各大聖堂には毎秒約0.7ずつひとりでにたまります。大聖堂での[**正義の祈り**](../commands/pray-for-righteousness.md)は、司教1人につき毎秒約0.5を加え、十字軍の前でも使えます。神の御業は100m先まで届きます（失明の罰は200m）。

- **[幻視](../commands/inflict-vision.md)：** 100。目標の持ち主の軍事ユニットをすべて表示します。
- **[失明の罰](../commands/inflict-blindness.md)：** 400、十字軍のあと。目標から5m以内のユニットと建物は、45秒のあいだ何も見えなくなります。
- **[疫病](../commands/inflict-plague.md)：** 300、十字軍のあと。目標と、20m以内のユニット13体までが、30秒のあいだ3秒ごとに耐久力を5～15失います。味方のユニットにも及ぶことがあります。
- **[フィンブルの冬](../commands/inflict-fimblewinter.md)：** 300、魔女狩りのあと。30m以内のユニットは、敵も味方も60秒のあいだその場に凍りつきます。
- **[稲妻](../commands/inflict-lightning.md)：** 700、大天使像が必要。打たれたユニットは耐久力を400失います。12m以内のユニットは、近いほど多く、最大480失います。打たれた建物は燃え出します。
- **[天の怒り](../commands/inflict-firestorm.md)：** 1000、魔女狩りのあと。16秒のあいだ、30m以内のすべてのユニットが2秒ごとに耐久力を8（合計64）失います。20m以内の建物は燃え出すことがあります。
- **[地震](../commands/inflict-earthquake.md)：** 900、魔女狩りのあと。50m以内のすべてのユニットと建物が、耐久力なら30～120、建物の強度なら200～420を失います。
- **[ニガヨモギの星](../commands/inflict-wormwood.md)：** 1000、大天使像が必要。目標の近くに星が落ちます。20m以内の建物は砕け、10m以内のユニットは耐久力を約250失います。30m以内のユニットはすべて、耐久力の一部を失います。量は運次第で、全部失うこともあります。
- **[祈り](../commands/pray-at-church.md)：** 教会で祈ります。礼拝に行く農民が、より多くを持ち帰ります（信仰心3）。
- **不発：** 司教から50m以内のユニットを狙った敵の呪い、絡みつき、憑依は失敗します。

> **wkbai：** 稲妻は建物をわずかに傷つけるだけですが（強度の6%）、火はつきます。オリジナル版では一律350を与えていました。

## 有利な相手 <!-- #strong-against -->

- **密集した軍と町：** 地震、ニガヨモギの星、疫病、天の怒りは、防御力に関係なく広い円の中のすべてを襲います。
- **弓兵：** 矢への防御力と正面の防御力5のおかげで、正面からの矢は何も通りません。ゲームの評価では、弓兵と攻城兵器に有利です。

## 不利な相手 <!-- #weak-against -->

以下のダメージは、1撃または1発ごとの値です。研究、経験、高さ、隊形の補正は含みません。攻撃から、当たった面の防御力を引いた値です（[戦闘](../mechanics/combat.md)を参照）。

- **騎兵と銃兵：** 騎士の一撃は24、銃弾は15を与えます。司教の耐久力は100です。
- **時間：** 大きな御業には、研究と大天使像、そして長い祈りが必要です。
- **入り乱れた戦い：** 疫病、フィンブルの冬、稲妻、地震、ニガヨモギの星は、範囲内の味方ユニットも傷つけます。

## ヒント <!-- #tips -->

- 試合のあいだずっと、司教を1人か2人、大聖堂で祈らせておきましょう。それがマナをためます。
- 両軍がぶつかる前、範囲に敵だけがいるうちに使いましょう。
- 司教は戦列のずっと後ろに置きましょう。耐久力100は長くもちません。
