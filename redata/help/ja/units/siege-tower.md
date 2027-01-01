---
title: 攻城塔
order: 10
translation-of: cb16bbfa7590
---

# 攻城塔

<!-- gen:icon -->
![攻城塔](game:interface/icons/characters/unaligned_Seige_tower.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Siege Tower
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 木材200 |
| 建設時間 | 30秒 |
| 食料消費 | 1 |
| 耐久力 | 600 |
| 防御力 | 5（正面15、側面15、背面15） |
| 近接攻撃 | 5、2秒ごと |
| 速度 | 3.5 |
| 視界 | 5 (25m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

攻城塔は、歩兵に城壁を越えさせます。[工兵](sapper.md)が30秒で作ります。耐久力は600、閉じている間の防御力は全方向15で、矢のダメージは4分の1しか受けません。

## 能力 <!-- #abilities -->

- **[攻城塔を城壁に着ける](../commands/siege-tower-dock-with-wall.md)：** 木柵か石の城壁の区画を指定します。攻城塔はそこまで進み、城壁を向いて開きます。別の攻城塔がその区画を使っていれば、25m以内で最も近い空いた区画を選びます。
- **開いている間**は移動できず、防御力は全方向5に下がります。
- **[攻城塔から城壁に登る](../commands/scale-siege-tower.md)：** 歩兵が開いた攻城塔を1人ずつ登り、約10m先、城壁の向こう側に降ります。登れるのは、弓兵、女狩人、銃兵、槍兵、重装兵、女戦士、傭兵、蛮族、工兵、それに斥候です。騎兵は登れません。使えるのは、攻城塔の持ち主の部隊だけです。
- **[攻城塔を閉じる](../commands/close-siege-tower.md)：** 閉じて、再び移動できるようにします。

## 有利な相手 <!-- #strong-against -->

- **城壁：** 壊さずに部隊を向こう側へ送れます。

## 不利な相手 <!-- #weak-against -->

- **開いている間のあらゆる攻撃**（防御力5）。
- **大型の攻城兵器：** トレビュシェットの石弾、ロケット、地雷です。
- 攻撃力はないも同然です（一撃5）。

## 訓練・建設する場所 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **建設するユニット：** [工兵](sapper.md)（この兵器は建物のようにその場で組み立てられ、完成すると動きだします）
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
- [攻城塔を城壁に着ける](../commands/siege-tower-dock-with-wall.md)
- [尋問](../commands/interrogate.md)
- [攻撃](../commands/attack.md)
- [船に乗る](../commands/board-vessel.md)
- [弾薬を補充](../commands/resupply.md)
- [逃走](../commands/run-away.md)
- [移動](../commands/move.md)
- [攻城塔を閉じる](../commands/close-siege-tower.md)
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- 部隊を送り込む前に、射撃部隊で城壁の守備兵を片づけましょう。
- 登る部隊は途切れなく送り、城壁の向こうで集まってから戦わせましょう。
- 部隊が渡り終えたら、すぐに「[攻城塔を閉じる](../commands/close-siege-tower.md)」で防御力を元に戻しましょう。
