---
title: 司祭
order: 10
translation-of: 079456174683
---

# 司祭

<!-- gen:icon -->
![司祭](game:interface/icons/characters/celestial_priest.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Priest
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 食料150、木材150 |
| 食料消費 | 4 |
| 耐久力 | 80 |
| 防御力 | 5（正面5、側面3.75、背面0.5） |
| 近接攻撃 | 15、2秒ごと |
| 速度 | 4 |
| 視界 | 5 (25m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

司祭は帝国の聖職者です。[教会](../buildings/church-stone.md)で訓練し、費用は食料150と木材150です。部隊のダメージを2倍にし、悪魔を焼き、密偵とサキュバスの正体を暴き、農民の働きを高めます。耐久力は80、一撃は15しかありませんが、矢はほとんど効きません。矢のダメージは4分の1しか受けないからです。

## 能力 <!-- #abilities -->

- **マナ：** 術には容量60のマナバーを使います。1秒に約1ずつ回復します。
- **[祝福](../commands/bless.md)**（マナ60、射程50m）：目標と、そこから20m以内にいる近い味方7人までが、30秒間、近接でも飛び道具でも**2倍のダメージ**を与えます。祝福は呪いも解きます。ユニットを[護衛](../commands/guard.md)している司祭は、マナがたまると自分からそのユニットを祝福します。
- **[悪魔祓い](../commands/exorcism.md)**（マナ15、射程70m）：悪魔のユニットに100のダメージを与えます。10m以内にいる同じプレイヤーの悪魔のユニットと分け合います。悪魔のユニットは、[サキュバス](succubus.md)、[女大祭司](high-priestess.md)、[大ドルイド](arch-druid.md)、精霊、[フォモールの怪物](rock-thrower.md)、[デスワーム](infernal-engine.md)、[蜘蛛の悪魔](horde-spewer.md)、[うめく群れ](gibbering-horde.md)、[ベヒモス](behemoth.md)、[アバドン](abaddon.md)です。
- **[異端者を火刑に](../commands/burn-heretic.md)：** 説教する異端者（サキュバスに憑依された農民）を焼き、聞き入っていた農民を解放します。マナは不要です。
- **正体を暴く：** 視界（25m）に入った敵の密偵、サキュバス、憑依された農民は、変装が解けます。
- **聖なる加護：** 司祭から50m以内の自軍には、敵の術（魅了、憑依、狂戦士の怒り）が効きません。
- **[祈り](../commands/pray-at-church.md)：** ほかに誰も使っていない教会を指定します。司祭がそこで祈っている間、農民は7回運ぶごとにその教会で祈り、戻ると資源を1多く運べるようになります。
- **[正義の祈り](../commands/pray-for-righteousness.md)：** 自分の大聖堂か、大天使を召喚する儀式中の建物で祈り、進みを速めます（1.1秒ごとに0.3）。

## 有利な相手 <!-- #strong-against -->

- **悪魔と異教の術者：** 1体だけの[サキュバス](succubus.md)（耐久力100）なら、悪魔祓い1回で耐久力を100奪います。
- **密偵と憑依された農民：** 正体を暴きます。
- **弓兵：** 矢ではほとんど傷つきません。

## 不利な相手 <!-- #weak-against -->

- **間合いに入ったすべての兵士：** 特に騎兵と銃兵が危険です（銃弾は、防御力5を引いただけのダメージをそのまま与えます）。
- 群れの中の悪魔はほかの悪魔とダメージを分け合うので、1体あたりは小さくなります。

## 訓練・建設する場所 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **訓練する建物：** [教会](../buildings/church-stone.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- 訓練する建物と費用のほかに条件はありません。
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- なし。建物、ユニット、研究を解放しません。
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [占領](../commands/capture.md)
- [停止](../commands/halt.md)
- [悪魔祓い](../commands/exorcism.md)
- [尋問](../commands/interrogate.md)
- [異端者を火刑に](../commands/burn-heretic.md)
- [祝福](../commands/bless.md)
- [攻撃](../commands/attack.md)
- [祈り](../commands/pray-at-church.md)
- [兵士を農民に戻す](../commands/military-unit-convert-to-peasant.md)
- [駐留](../commands/garrison.md)
- [船に乗る](../commands/board-vessel.md)
- [正義の祈り](../commands/pray-for-righteousness.md)
- [弾薬を補充](../commands/resupply.md)
- [次に選ぶユニットを護衛](../commands/guard.md)
- [逃走](../commands/run-away.md)
- [移動](../commands/move.md)
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- 敵とぶつかる直前に、前列を[祝福](../commands/bless.md)しましょう。30秒間の2倍のダメージがあれば、たいていの戦いに勝てます。
- 異教徒と戦う軍には必ず司祭を付けましょう。サキュバスの正体を暴き、術を失敗させます。
- 悪魔祓いは、1体だけの悪魔に使いましょう。群れが相手だとダメージが分散します。
- 待機中の司祭は、町で[祈り](../commands/pray-at-church.md)に就かせましょう。
