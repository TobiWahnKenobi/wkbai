---
title: 聖戦士
order: 10
translation-of: 37a2c303dee1
---

# 聖戦士

<!-- gen:icon -->
![聖戦士](game:interface/icons/characters/celestial_knight_upgrade.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Monastic Knight
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 食料100、金20 |
| 食料消費 | 2 |
| 耐久力 | 180 |
| 防御力 | 12（正面16、側面9、背面6） |
| 近接攻撃 | 37、2.5秒ごと |
| 速度 | 8.5 |
| 視界 | 4 (20m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

聖戦士は、[聖堂会館](../buildings/holy-chapter.md)で訓練する聖なる騎士です。耐久力180、2.5秒ごとに37の一撃、速度8.5で、どの方向の防御力も高めです（正面16、側面9、背面6）。費用は食料100と金20です。治療もでき、悪魔とも戦える重騎兵です。

## 能力 <!-- #abilities -->

- **[治療](../commands/monastic-knight-heal.md)：** 1秒にマナ10を使い、5m以内の味方1人の耐久力を1秒に15（[外科術](../upgrades/surgery.md)のあとは25）回復します。満タンのマナバー（30）で3回、耐久力45分です。相手が全快すると、30m以内で最も近い負傷した味方に移ります。攻城兵器など、修理して直すユニットは治療できません。
- **自分を治療：** 傷ついていて、待機中で、30m以内に敵がいなければ、マナがある限り自分を治療します。
- **[悪魔祓い](../commands/exorcism.md)：** 70m以内の悪魔のユニットに20のダメージを与えます。目標から10m以内に仲間の悪魔がいれば、ダメージは分散します。マナを15使います。
- **聖なる加護：** 聖戦士から50m以内の自軍には、敵の術（魅了、憑依、狂戦士の怒り）が効きません。聖戦士自身も魅了されません。
- マナバーは1秒に約1ずつ回復します。

## 有利な相手 <!-- #strong-against -->

- **弓兵と銃兵：** [弓兵](archer.md)に一撃35です。
- **攻城兵器：** [マンゴネル](mangonel.md)に一撃32です。
- **飛び道具：** 防御力16には、矢はほとんど効きません（[弓兵](archer.md)は1、[暁の女狩人](pagan-archer.md)は4）。
- **異教の術者と悪魔：** たとえば[サキュバス](succubus.md)には大きな一撃を与え、術も封じます。

## 不利な相手 <!-- #weak-against -->

- **隊形を組んだパイクの正面：** [太陽の戦士](pagan-pikeman.md)の一撃は24です。くさび形でなければ、横隊に突っ込んでも一撃だけで引き返します。
- **怪物と巨人：** [石の精霊](stone-elemental-large.md)や[帝国戦象](war-elephant.md)にはかないません。

## 訓練・建設する場所 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **訓練する建物：** [聖堂会館](../buildings/holy-chapter.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- 建設：[聖堂会館](../buildings/holy-chapter.md)
- 帝国または中立の陣営のみ。[メイポール](../buildings/maypole.md)を建てる（異教の道）とボタンは消えます。
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- なし。建物、ユニット、研究を解放しません。
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [占領](../commands/capture.md)
- [荷車を引き取る](../commands/take-cart.md)
- [隊形に加わる](../commands/join-formation.md)
- [停止](../commands/halt.md)
- [自由攻撃](../commands/aggression.md)
- [陣地固守](../commands/passivity.md)
- [尋問](../commands/interrogate.md)
- [攻撃](../commands/attack.md)
- [兵士を農民に戻す](../commands/military-unit-convert-to-peasant.md)
- [駐留](../commands/garrison.md)
- [船に乗る](../commands/board-vessel.md)
- [食料を配る（アルトス男爵、隊形）](../commands/artos-formation-supply.md)
- [治療](../commands/monastic-knight-heal.md)
- [悪魔祓い](../commands/exorcism.md)
- [整列](../commands/formation.md)
- [稽古](../commands/train.md)
- [弾薬を補充](../commands/resupply.md)
- [次に選ぶユニットを護衛](../commands/guard.md)
- [逃走](../commands/run-away.md)
- [移動](../commands/move.md)
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- 戦いの合間に[治療](../commands/monastic-knight-heal.md)で軍を立て直しましょう。敵の手が届かない場所で待機させれば、自分を治療します。
- 異教徒と戦う軍に同行させましょう。いるだけで敵のサキュバスの術が失敗します。
- 弓兵や攻城兵器には[くさび形](../commands/formation.md)で突撃しましょう。最初の一撃が3倍になります。
