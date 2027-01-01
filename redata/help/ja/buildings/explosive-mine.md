---
title: 爆薬地雷
order: 10
translation-of: 68c802b68d86
---

# 爆薬地雷

<!-- gen:icon -->
![爆薬地雷](game:interface/icons/Upgrades/set_mines.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Explosive Mine
```

<!-- facts:static -->
| | |
|---|---|
| 強度（建物の頑丈さ） | 100 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

爆薬地雷は、[爆薬地雷](../upgrades/explosive-mine.md)の研究後に工兵が埋める、隠された爆薬です。敵の足元で爆発します。

## 効果 <!-- #what-it-does -->

- **埋める：** 武器庫で[爆薬地雷](../upgrades/explosive-mine.md)を研究すると、[工兵](../units/sapper.md)が指定した場所に地雷を埋めます。工兵一人が同時に持てる地雷は一つです。
- **起爆：** 工兵の[地雷を起爆](../commands/detonate-mine.md)ボタンで、地雷まで続く導火線に火がつきます。火が届くと、30m以内のすべてを巻き込んで爆発します。中心では建物の強度を最大300、ユニットの耐久力を最大480削ります。威力は中心から離れるほど弱まり、30mでなくなります。
- **解除：** 敵の工兵は[地雷を解除](../commands/defuse-mine.md)できます。

## 建設するユニット <!-- #built-by -->

<!-- gen:trained -->
- **建設するユニット：** [工兵](../units/sapper.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- 費用のほかに条件はありません。
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- 新しいものはありません。ユニットの訓練も研究もできません。
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- 固有の命令はありません。
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- 敵が町に攻めてくる通り道に埋めましょう。
- 城壁や城門の下に埋めれば、普通の兵士には開けられない突破口が開きます。
- 起爆するときは、自軍の兵を30m以上離しておきましょう。
