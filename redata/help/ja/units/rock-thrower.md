---
title: フォモールの怪物
order: 10
translation-of: 85fe53f8e26e
---

# フォモールの怪物

<!-- gen:icon -->
![フォモールの怪物](game:interface/icons/characters/pagan_rock_thrower.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Rock Thrower
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 食料400 |
| 食料消費 | 2 |
| 耐久力 | 500 |
| 防御力 | 15（正面15、側面11.75、背面1.5） |
| 飛び道具の攻撃 | 35、3秒ごと、射程95m |
| 建物へのダメージ | 50（1発ごと） |
| 速度 | 4.5 |
| 視界 | 12 (60m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

フォモールの怪物は、岩を投げる異教の巨人です。[環状列石](../buildings/henge.md)で呼び出し、費用は食料400です。[フォモール族を召喚](../upgrades/sacrifice-for-the-formorians.md)か[大学](../buildings/university.md)が必要です。耐久力500、防御力は正面15（側面11.75、背面1.5）。約3秒ごとに35の岩（建物には50）を、15mから95mの範囲に投げます。悪魔の一種で、森と岩場には入れません。

## 能力 <!-- #abilities -->

- **[岩を投げる](../commands/throw-rock.md)：** 目標が射程の外にいれば、自分で近づきます。どの岩も、着弾点から8m以内の全ユニットに、本来のダメージの10分の1から各自の防御力を引いたダメージを与えます。自軍や同盟軍も巻き込みます。
- **弾薬：** 満タンのマナバーは岩3個分です。バーは1秒に約1ずつ回復し、[補給馬車](supply-wagon.md)の近くではずっと速くなります。そのため、続けて3個投げたあとは約28秒に1個になります。
- 近接攻撃はまったくできません。
- 矢のダメージは4分の1しか受けません。

## 有利な相手 <!-- #strong-against -->

- **建物とほかの攻城兵器：** どの攻城兵器とも同じです。
- **密集した歩兵：** [槍兵](spearman.md)の正面に1個27。範囲ダメージも加わります。
- **弓兵：** 矢ではほとんど傷つきません。

## 不利な相手 <!-- #weak-against -->

- **悪魔祓い：** 悪魔なので、[司祭](priest.md)の悪魔祓いで100のダメージを受けます。
- **背後からの騎兵**（防御力1.5）：[騎士](knight.md)の一撃は28で、フォモールの怪物は反撃できません。
- **銃兵：** 銃弾は正面に1発5、背後から18です。

## 訓練・建設する場所 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **訓練する建物：** [環状列石](../buildings/henge.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- [フォモール族を召喚](../upgrades/sacrifice-for-the-formorians.md)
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
- [射撃中止](../commands/hold-fire.md)
- [自由射撃](../commands/fire-at-will.md)
- [岩を投げる](../commands/throw-rock.md)
- [船に乗る](../commands/board-vessel.md)
- [弾薬を補充](../commands/resupply.md)
- [次に選ぶユニットを護衛](../commands/guard.md)
- [逃走](../commands/run-away.md)
- [移動](../commands/move.md)
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- 最初の3個は続けて投げられます。最も重要な目標から狙いましょう。
- 近くに[補給馬車](supply-wagon.md)を置き、岩を絶やさないようにしましょう。
- 自分の身を守れないので、必ず部隊を付けましょう。
