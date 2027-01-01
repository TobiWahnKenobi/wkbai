---
title: 修道士
order: 10
translation-of: e32dd917e806
---

# 修道士

<!-- gen:icon -->
![修道士](game:interface/icons/characters/celestial_monk.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Monk
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 食料10 |
| 耐久力 | 80 |
| 防御力 | 5（正面5、側面3.75、背面0.5） |
| 近接攻撃 | 8、2秒ごと |
| 速度 | 4 |
| 視界 | 5 (25m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

修道士は治療役です。[修道院](../buildings/monastery.md)か[聖堂会館](../buildings/holy-chapter.md)が完成すると、修道士が1人付いてきます。追加で訓練するボタンはなく、死んでも補充されません。命令はいっさい受け付けず、自分の判断で働きます。

## 能力 <!-- #abilities -->

- **治療：** 修道院の修道士は、4秒ごとに50m以内の負傷した味方を探し、そばへ行ってすばやく治療します（0.5秒ごとに耐久力15、[外科術](../upgrades/surgery.md)のあとは25）。費用はかかりません。全員が全快すると修道院に戻ります。
- **避難：** 敵の兵士が50m以内に来ると、危険が去るまで修道院に閉じこもります。
- **聖なる加護：** 修道士から50m以内の自軍には、敵の術（魅了、憑依、狂戦士の怒り）が効きません。

## 有利な相手 <!-- #strong-against -->

- なし。戦力にはなりません（一撃8）。

## 不利な相手 <!-- #weak-against -->

- **すべての敵：** 耐久力は80です。

## 訓練・建設する場所 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **訓練する建物：** [修道院](../buildings/monastery.md)、[聖堂会館](../buildings/holy-chapter.md)
- **由来：** 建設：[聖堂会館](../buildings/holy-chapter.md)、建設：[修道院](../buildings/monastery.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- 建設：[修道院](../buildings/monastery.md)
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- なし。建物、ユニット、研究を解放しません。
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- 基本の命令だけです。
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- 修道士は戦えず、修道院の近くにとどまります。負傷した部隊をそこへ戻せば、無料で治療してもらえます。
- 前線に近い修道院は無料の野戦病院になりますが、敵が近づくたびに修道士は隠れてしまいます。
