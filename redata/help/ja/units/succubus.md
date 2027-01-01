---
title: サキュバス
order: 10
translation-of: 80f8b0ba334f
---

# サキュバス

<!-- gen:icon -->
![サキュバス](game:interface/icons/characters/pagan_succubus.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Succubus
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 食料100、金50 |
| 食料消費 | 2 |
| 耐久力 | 100 |
| 防御力 | 5（正面5、側面3.75、背面0.5） |
| 近接攻撃 | 15、2秒ごと |
| 速度 | 3.6 |
| 視界 | 5 (25m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

サキュバスは、[環状列石](../buildings/henge.md)で呼び出す異教の誘惑者です。費用は食料100と金50です。農民の女に変装して歩き回り、敵の兵士を奪い、狂乱させ、農民を異端者に変えます。耐久力は100、一撃は15。ミニマップには映りません。

## 能力 <!-- #abilities -->

- **マナ：** 術には容量60のマナバーを使います。1秒に約1ずつ回復します。どの術も射程は50mで、唱えてから4秒後に効果が出ます。
- **[魅了](../commands/charm.md)**（マナ45）：敵の兵士1人を永久に自分のものにします。騎士を含むほとんどの部隊が対象です。聖なるユニット、聖職者、大天使、精霊、サキュバス、アンデッド軍団には効きません。
- **[狂戦士の怒り](../commands/make-baresark.md)**（マナ60）：近くの兵士4人までを、目標に近い順に50秒間狂戦士にします。持ち主の命令を聞かなくなり、敵味方を問わず周りのすべてのユニットを攻撃します。耐久力、ダメージ、攻撃速度は4分の1上がり、防御力は4分の1下がります。時間が過ぎると持ち主のもとへ戻ります。どの陣営の兵士も巻き込まれるので、自軍は離しておきましょう。農民は狂戦士になりません。
- **[憑依](../commands/possess.md)**（満タンのマナバーが必要）：敵の農民1人が、農民の姿のまま自分のものになります。この農民に「[異端を広める](../commands/become-heretic.md)」を命じると、50m以内の敵の農民は仕事をやめ、司祭に焼かれるまでその周りにひざまずきます。
- **[冒瀆](../commands/desecrate.md)：** 敵の[大聖堂](../buildings/cathedral-stone.md)のそばに立ち、神の御業のためにたまったマナを奪います。
- **変装：** 敵の[司祭](priest.md)、司教、異端審問官、女大祭司、大ドルイド、密偵に見られると正体が暴かれます。誰からも見えなくなると、再び変装します。
- **術の失敗：** 目標の50m以内に、その陣営の聖なるユニットや神殿の建物（司祭、修道士、聖戦士、大ドルイド、教会、大聖堂、修道院など）があると失敗します。マナは同じように使われます。

## 有利な相手 <!-- #strong-against -->

- **費用の高い敵の兵士：** 50m離れた所から1人ずつ魅了します。
- **密集した敵部隊：** 狂戦士の怒りで同士討ちをさせます。
- **敵の経済：** 憑依した農民と異端で乱します。

## 不利な相手 <!-- #weak-against -->

- **聖職者：** 正体を暴き、術を失敗させます。悪魔祓いのダメージは100で、サキュバス1体分です。
- **間合いに入ったすべての兵士：** サキュバスの耐久力は100、防御力は5です。

## 訓練・建設する場所 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **訓練する建物：** [環状列石](../buildings/henge.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- 異教または中立の陣営のみ。[教会](../buildings/church-stone.md)を建てる（帝国の道）とボタンは消えます。
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- なし。建物、ユニット、研究を解放しません。
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [占領](../commands/capture.md)
- [冒瀆](../commands/desecrate.md)
- [停止](../commands/halt.md)
- [闇の門に入る](../commands/enter-dark-portal.md)
- [尋問](../commands/interrogate.md)
- [狂戦士の怒り](../commands/make-baresark.md)
- [憑依](../commands/possess.md)
- [攻撃](../commands/attack.md)
- [兵士を農民に戻す](../commands/military-unit-convert-to-peasant.md)
- [駐留](../commands/garrison.md)
- [船に乗る](../commands/board-vessel.md)
- [魅了](../commands/charm.md)
- [弾薬を補充](../commands/resupply.md)
- [次に選ぶユニットを護衛](../commands/guard.md)
- [逃走](../commands/run-away.md)
- [移動](../commands/move.md)
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- 司祭や教会から離れた、敵の最良のユニットを[魅了](../commands/charm.md)しましょう。
- 自軍を遠ざけてから、敵軍の真ん中に[狂戦士の怒り](../commands/make-baresark.md)をかけましょう。
- 敵の町の外れにいる農民に憑依し、説教をさせましょう。
- サキュバスを止めるには、軍に司祭を付けましょう。司祭からは隠れられず、近くでは術も失敗します。
