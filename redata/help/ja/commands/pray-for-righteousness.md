---
title: 正義の祈り
order: 10
translation-of: 9b8a5f1dd505
---

# 正義の祈り

<!-- gen:icon -->
![正義の祈り](game:interface/icons/sic_pray.tga)
<!-- /gen:icon -->

## 役割 <!-- #role -->

聖職者が[大聖堂](../buildings/cathedral-stone.md)で祈り、信仰心を早くためます。信仰心は、[司教](../units/bishop.md)の神の御業に使う蓄えです。[大天使を召喚](../upgrades/sacrifice-for-michael.md)している最中の[大天使像](../buildings/michael-statue.md)で祈ると、大天使が早く現れます。

## 仕組み <!-- #how-it-works -->

- **命じ方：** [司祭](../units/priest.md)、[司教](../units/bishop.md)、[異端審問官](../units/inquisitor.md)のどれかを選び、自分か同盟者の大聖堂、または召喚中の大天使像を右クリックします（祈りのカーソルになります）。聖職者を訓練する建物では、このボタンを押すと、新しい聖職者がそのつどそこへ向かいます（[建物から出る新しいユニット](../controls/orders.md#a-buildings-new-units)を参照）。
- **射程：** 建物のすぐそばに立ちます。
- **効果：** 1.1秒ごとに信仰心を増やします。司祭は0.3、司教は0.6、異端審問官は1です。大天使像では、同じ量が召喚の進み具合に加わります。
- **制限：** 1つの建物で祈れる聖職者の数に限りはありません。バーが満タンの間、祈りは効果がありません。聖職者は、別の命令を受けるまでその場に残ります。
- **消費：** なし。

## 信仰心 <!-- #piety -->

神の御業（司教の[幻視](inflict-vision.md)、[失明の罰](inflict-blindness.md)、[疫病](inflict-plague.md)、[フィンブルの冬](inflict-fimblewinter.md)、[地震](inflict-earthquake.md)、[稲妻](inflict-lightning.md)、[天の怒り](inflict-firestorm.md)、[ニガヨモギの星](inflict-wormwood.md)）には、自分と同盟者のすべての大聖堂の信仰心を合わせて使います。それぞれの大聖堂は、たまっている量に比例して負担します。

- **自然に増える分：** [十字軍](../upgrades/crusade.md)を研究するまで、大聖堂の信仰心は増えません。研究後は、大聖堂1つにつき1.9秒ごとに1.4（1分に約44）増えます。
- **ためられる量：** 最初は100、十字軍の研究後は400、[魔女狩り](../upgrades/malleus-maleficarum.md)の研究後は1000、[大天使像](../buildings/michael-statue.md)を建てた後は1200。
- **祈り：** 聖職者が祈ると、その分が上乗せされます。十字軍の研究前でも、最初の上限の100まではためられます。

## 使えるユニットと建物 <!-- #offered-by -->

<!-- gen:trained -->
- **使えるユニットと建物：** [司教](../units/bishop.md)、[司祭](../units/priest.md)、[異端審問官](../units/inquisitor.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- なし。そのユニットや建物があればいつでも使えます。
<!-- /gen:needs -->

## ヒント <!-- #tips -->

- 司祭三人の祈りで、大聖堂が自然に増やす分とほぼ同じ量になります。
- 十字軍の研究前は、祈りだけが信仰心をためる手段です。そして信仰心100は、ちょうど[幻視](inflict-vision.md)の消費と同じです。
