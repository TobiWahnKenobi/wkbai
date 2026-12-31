---
title: 帝国戦象
order: 10
translation-of: 4a1fb6dc8815
---

# 帝国戦象

<!-- gen:icon -->
![帝国戦象](game:interface/icons/characters/Celestial_War_Elephant.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: War Elephant
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 食料1000、金50 |
| 食料消費 | 5 |
| 耐久力 | 500 |
| 防御力 | 15（正面22、側面22、背面22） |
| 近接攻撃 | 50、4秒ごと |
| 飛び道具の攻撃 | 15、射程45m |
| 建物へのダメージ | 100（1撃ごと） |
| 速度 | 3 |
| 視界 | 9 (45m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

帝国戦象は、純粋な帝国の道の生きた攻城兵器です。耐久力500、防御力は全方向22、4秒ごとの一撃は50で、建物には100のダメージを与えます。背中には弓兵が乗っています。[武器庫](../buildings/armoury-stone.md)で訓練し、費用は食料1000と金50、食料消費は5です。[大天使像](../buildings/michael-statue.md)が必要です。

## 能力 <!-- #abilities -->

- **踏みつける一撃：** 一撃ごとに、目標から5m以内の敵ユニット4体までにも同じダメージを与えます。間合いも長めです（槍兵に対して約11m）。
- **背中の弓兵：** 5秒ごとに6本の矢（ダメージ各15）を、45m以内の最も近い敵3体までに放ちます。射撃中止の命令は出せません。
- 散兵戦にした敵の弓兵と弓騎兵は、戦象から離れていきます。
- 矢のダメージは4分の1しか受けません。

## 有利な相手 <!-- #strong-against -->

- **密集した歩兵：** [槍兵](spearman.md)とその周りの兵に一撃42です。
- **騎兵：** [騎士](knight.md)に一撃38を与え、反撃は7だけです。
- **弓兵と銃兵：** 矢はまったく効かず、銃弾は1です。
- **城壁と門：** 一撃で強度を100削ります。

## 不利な相手 <!-- #weak-against -->

- **大型の攻城兵器とロケット：** [トレビュシェット](trebuchet.md)の石弾は53を与え、ロケットは防御力を無視します。
- **巨人：** [石の精霊](stone-elemental-large.md)の一撃は78です。
- **最も重装備のパイク兵：** [太陽の戦士](pagan-pikeman.md)の一撃は18で、大勢でかかられると消耗します。
- **自分の食料：** 費用は食料1000、維持費は5です。

## 訓練・建設する場所 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **訓練する建物：** [武器庫](../buildings/armoury-stone.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- 建設：[大天使像](../buildings/michael-statue.md)
- 帝国または中立の陣営のみ。[メイポール](../buildings/maypole.md)を建てる（異教の道）とボタンは消えます。
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- なし。建物、ユニット、研究を解放しません。
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [占領](../commands/capture.md)
- [停止](../commands/halt.md)
- [自由攻撃](../commands/aggression.md)
- [陣地固守](../commands/passivity.md)
- [闇の門に入る](../commands/enter-dark-portal.md)
- [弾薬を補充](../commands/resupply.md)
- [攻撃](../commands/attack.md)
- [次に選ぶユニットを護衛](../commands/guard.md)
- [逃走](../commands/run-away.md)
- [移動](../commands/move.md)
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- 城壁や門へまっすぐ向かわせましょう。守備兵の矢はものともしません。
- 敵が最も密集した所へ突っ込ませましょう。一撃で5人まで攻撃できます。
- 敵の攻城兵器とロケット発射台に備えて、護衛を付けましょう。
