---
title: 大ドルイド
order: 10
translation-of: 7f581ea970e1
---

# 大ドルイド

<!-- gen:icon -->
![大ドルイド](game:interface/icons/characters/Pagan_Arch_Druid.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Arch Druid
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 食料250、金150 |
| 食料消費 | 3 |
| 耐久力 | 60 |
| 防御力 | 5（正面2、側面0、背面0） |
| 近接攻撃 | 10、2秒ごと |
| 速度 | 5 |
| 視界 | 7 (35m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

大ドルイドは[月の神殿](../buildings/black-mass.md)で訓練する異教の最高位の術者で、プレイヤーごとに1人だけです。木や岩や金から精霊を呼び覚まし、敵を木に変え、絡みつかせ、呪い、味方の肌を矢に強くします。戦いは苦手で、耐久力60、正面の防御力2、一撃は10です。

## 訓練・建設する場所 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **訓練する建物：** [月の神殿](../buildings/black-mass.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- 異教または中立の陣営のみ。[教会](../buildings/church-stone.md)を建てる（帝国の道）とボタンは消えます。
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- **変化・召喚するもの：** [木の精霊](wood-elemental.md)、[石の精霊](stone-elemental-large.md)、[金の精霊](gold-elemental-large.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [木の精霊を呼び覚ます](../commands/awaken-wood-elemental.md)
- [石の精霊を呼び覚ます](../commands/awaken-stone-elemental.md)
- [金の精霊を呼び覚ます](../commands/awaken-gold-elemental.md)
- [緑の成長](../commands/greengrow.md)
- [樹皮の肌](../commands/barkskin.md)
- [絡みつき](../commands/entangle.md)
- [占領](../commands/capture.md)
- [停止](../commands/halt.md)
- [闇の門を開く](../commands/dark-portal.md)
- [尋問](../commands/interrogate.md)
- [不信心者を火刑に](../commands/burn-unbeliever.md)
- [修理（女大祭司）](../commands/high-priestess-repair.md)
- [闇の門に入る](../commands/enter-dark-portal.md)
- [呪い](../commands/curse.md)
- [攻撃](../commands/attack.md)
- [兵士を農民に戻す](../commands/military-unit-convert-to-peasant.md)
- [駐留](../commands/garrison.md)
- [船に乗る](../commands/board-vessel.md)
- [弾薬を補充](../commands/resupply.md)
- [次に選ぶユニットを護衛](../commands/guard.md)
- [逃走](../commands/run-away.md)
- [移動](../commands/move.md)
<!-- /gen:commands -->

## 能力 <!-- #abilities -->

術には200まで入るマナバーを使います。最初は空で、毎秒約1ポイントずつひとりでにたまり、空から満タンまで約190秒かかります。補給馬車では補充できません。術は70m先まで届きます。生きている精霊がいると、その分たまるのが遅くなります。木の精霊1体で4分の1、石の精霊で3分の1、金の精霊で半分です。木の精霊が4体、または金の精霊が2体いると、まったくたまりません。

- **[木の精霊を呼び覚ます](../commands/awaken-wood-elemental.md)：** マナ75。どの木にも使えます。木は15秒かけて縮み、[木の精霊](wood-elemental.md)になります。耐久力200、一撃40、防御力は全面15、速度5です。必要な建物はありません。
- **[石の精霊を呼び覚ます](../commands/awaken-stone-elemental.md) / [金の精霊を呼び覚ます](../commands/awaken-gold-elemental.md)：** 岩場または金鉱に使い、その岩場や金鉱はなくなります。必要なマナは残っている石材や金の量と同じなので、200残った手つかずの鉱床には満タンのバーが必要です。鉱床が大きいほど、精霊も大きくなります。手つかずのものなら耐久力500、一撃100です。[秘術院](../buildings/arcanum.md)が必要です。
- **[緑の成長](../commands/greengrow.md)：** マナ100、35m。敵ユニット1体と、7m以内にいるその仲間を3体まで木に変えます。[ウィッカーマン](../buildings/wickerman.md)が必要です。蜘蛛の悪魔、デスワーム、ベヒモス、アバドン、大ドルイドには効きません。
- **[絡みつき](../commands/entangle.md)：** 70m。目標から20m以内の敵ユニットはその場で動けなくなり、3秒ごとに耐久力を4失います。あとから入ってきたユニットも捕まります。効果は30秒続き、外に出たユニットはまた動けます。
- **[樹皮の肌](../commands/barkskin.md)：** 70m以内の味方ユニットと、その周り20m以内のユニットにかけます。20秒のあいだ、受ける矢と投槍のダメージが4分の1になります。1体につきマナ5ですが、唱えるにはバーに150必要です。どのユニットも、受けられるのは1試合に1回だけです。
- **[呪い](../commands/curse.md)：** マナ45。目標と、10m以内にいる最も近い仲間7体は、30秒のあいだ近接も飛び道具もダメージが半分になります。祝福も消えます。
- **[闇の門を開く](../commands/dark-portal.md)：** マナ60。10m前方に、自分の憑依された農民（[サキュバス](succubus.md)が作る）へ通じる門を開きます。その農民が出口になります。門は約120秒、または合計で耐久力1200ぶんのユニットが通るまで開いています。[秘術院](../buildings/arcanum.md)が必要です。
- **[不信心者を火刑に](../commands/burn-unbeliever.md)：** 異端を説く農民に歩み寄り、火あぶりにします。
- **不発：** 大ドルイドから50m以内のユニットを狙った敵の呪い、絡みつき、憑依、召喚は失敗します。

大ドルイドが死ぬと、精霊は元の姿に戻ります。木の精霊は木に、石と金の精霊は小さな石や金の山になります。

## 有利な相手 <!-- #strong-against -->

- **密集した軍：** 絡みつきと緑の成長は集団に効き、呪いは部隊ひとかたまりのダメージを半分にします。
- **攻城兵器と足の遅い部隊：** 絡みつきから抜け出せません。ゲームの評価では、大ドルイドは攻城兵器に有利です。
- **弓兵：** 味方に樹皮の肌をかければ矢に強くなります。大ドルイドにも矢への防御力があり、矢のダメージは2ほどです。

## 不利な相手 <!-- #weak-against -->

- **近づかれること：** 耐久力60、防御力2しかありません。騎士の一撃は27、銃兵の弾は18を与えます。
- **銃兵と騎兵：** 銃弾は矢への防御力を無視します。騎兵は術が効く前に迫ってきます。
- **敵の聖職者：** 目標から50m以内に[司祭](priest.md)、[司教](bishop.md)、王の駒、教会、神殿のどれかがあると、呪いと絡みつきは失敗し、マナも失われます。[異端審問官](inquisitor.md)の聖なる炎は2倍のダメージを与え、悪魔祓いも効きます。

## ヒント <!-- #tips -->

- 1人しか持てません。戦列の後ろ、銃兵の射程の外に置きましょう。
- 木の精霊は早めに呼び覚ましましょう。いちばん安く、研究もいりません。
- 敵を絡みつかせ、動けないあいだに飛び道具を浴びせるか、突撃しましょう。
- 緑の成長と、石・金・門の術は、両立しない建物を必要とします（[ウィッカーマン](../buildings/wickerman.md)を建てると[秘術院](../buildings/arcanum.md)は建てられず、逆も同じ）。どちらの道に進むか選びましょう。
