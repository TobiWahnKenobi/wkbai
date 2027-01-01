---
title: 女大祭司
order: 10
translation-of: efb143ebc49c
---

# 女大祭司

<!-- gen:icon -->
![女大祭司](game:interface/icons/characters/pagan_high_priestess.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: High Priestess
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 食料100、金50 |
| 食料消費 | 3 |
| 耐久力 | 100 |
| 防御力 | 5（正面5、側面3.75、背面0.5） |
| 近接攻撃 | 10、2秒ごと |
| 速度 | 3.6 |
| 視界 | 6 (30m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

女大祭司は[聖なる森](../buildings/temple.md)で訓練する異教の聖職者です。[環状列石](../buildings/henge.md)を建て、敵兵をうめく群れに変え、敵を呪い、闇の門を開き、亡霊軍を呼び起こせます。戦いは苦手で、耐久力100、一撃は10です。

## 訓練・建設する場所 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **訓練する建物：** [聖なる森](../buildings/temple.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- 異教または中立の陣営のみ。[教会](../buildings/church-stone.md)を建てる（帝国の道）とボタンは消えます。
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- **建設できるもの：** [環状列石](../buildings/henge.md)
- **変化・召喚するもの：** [うめく群れ](gibbering-horde.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [占領](../commands/capture.md)
- [建設](../commands/build.md)
- [停止](../commands/halt.md)
- [闇の門を開く](../commands/dark-portal.md)
- [尋問](../commands/interrogate.md)
- [不信心者を火刑に](../commands/burn-unbeliever.md)
- [修理（女大祭司）](../commands/high-priestess-repair.md)
- [闇の門に入る](../commands/enter-dark-portal.md)
- [うめく群れへの変身の術](../commands/summon-gibbering-horde.md)
- [呪い](../commands/curse.md)
- [攻撃](../commands/attack.md)
- [兵士を農民に戻す](../commands/military-unit-convert-to-peasant.md)
- [駐留](../commands/garrison.md)
- [船に乗る](../commands/board-vessel.md)
- [弾薬を補充](../commands/resupply.md)
- [次に選ぶユニットを護衛](../commands/guard.md)
- [逃走](../commands/run-away.md)
- [移動](../commands/move.md)
- [亡霊軍](../commands/ghost-army.md)
<!-- /gen:commands -->

## 能力 <!-- #abilities -->

術には60まで入るマナバーを使います。最初は空で、毎秒約1ポイントずつひとりでにたまり、空から満タンまで約1分かかります。補給馬車では補充できません。呪いは50m、変身の術は60m先まで届きます。

- **[建設](../commands/build.md)：** [環状列石](../buildings/henge.md)を建てます。[修理（女大祭司）](../commands/high-priestess-repair.md)は、建設中の環状列石の完成を毎秒7.5ポイントずつ手伝います。完成した環状列石は修理できません。
- **[うめく群れへの変身の術](../commands/summon-gibbering-horde.md)：** 満タンのバー（60）、60m。目標の敵ユニットは即死し、その場に自分の[うめく群れ](gibbering-horde.md)が現れます。数は、目標の耐久力10につき1体です。人口に3の空きが必要です。農民、弓兵、槍兵、重装兵、騎士、斥候、民兵、修道士など、ほとんどの普通の兵士に効きます。
- **[呪い](../commands/curse.md)：** マナ45。目標と、10m以内にいる最も近い仲間7体は、30秒のあいだダメージが半分になり、祝福も消えます。
- **[闇の門を開く](../commands/dark-portal.md)：** マナ60。自分の憑依された農民へ通じる門を開きます。門は約120秒、または合計で耐久力1200ぶんのユニットが通るまで開いています。[秘術院](../buildings/arcanum.md)が必要です。
- [**亡霊軍**](../commands/ghost-army.md)と[**不信心者を火刑に**](../commands/burn-unbeliever.md)（異端を説く農民を火あぶりにする）も使えます。
- **矢への防御力：** 矢と投槍のダメージは4分の1になります。
- **不発：** 女大祭司から50m以内のユニットを狙った敵の術は失敗します。

## 有利な相手 <!-- #strong-against -->

- **大きな1体のユニット：** 変身の術は騎士や重装兵を即死させ、うめく群れに変えます。相手が大きいほど、群れの数も増えます。
- **弓兵：** 矢への防御力と正面の防御力5のおかげで、正面からの矢は何も通りません。

## 不利な相手 <!-- #weak-against -->

- **銃兵と騎兵：** 銃弾は15、騎士の一撃は24を与え、すぐに倒されます。
- **敵の聖職者：** 目標から50m以内に、[司祭](priest.md)、[修道士](monk.md)、[司教](bishop.md)、[異端審問官](inquisitor.md)、[聖戦士](monastic-knight.md)、[大ドルイド](arch-druid.md)、ほかの女大祭司、王の駒、または教会、修道院、大聖堂、神殿のどれかがあると、術は失敗し、マナも失われます。[異端審問官](inquisitor.md)の炎は2倍のダメージを与え、悪魔祓いも効きます。

## ヒント <!-- #tips -->

- 異教の道では早めに1人訓練しましょう。環状列石を建てるのに必要です。
- 満タンのバーは、騎士や重装のパイク兵など、敵の最も優れたユニットのためにとっておきましょう。
- 戦列の後ろに置きましょう。足が遅く（3.6）、すぐに捕まります。
