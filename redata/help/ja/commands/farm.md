---
title: 畑を耕す
order: 10
translation-of: 2d881a4eab21
---

# 畑を耕す

<!-- gen:icon -->
![畑を耕す](game:interface/icons/sic_farm.tga)
<!-- /gen:icon -->

## 役割 <!-- #role -->

[農民](../units/peasant.md)に畑を耕させ、食料を得ます。農場を右クリックします。カーソルが食料カーソルに変わります。畑を耕す農民は食料供給も増やします。食料供給は、養える軍の大きさを決めます。

## 仕組み <!-- #how-it-works -->

- **対象：** 誰も耕していない、自分か同盟者の農場です。一つの農場で耕せるのは一人です。ふさがっていれば、たどり着ける最も近い自分の空き農場を探し、なければあきらめます。
- **収穫：** 鍬を一振りするごとに、農場の土地に応じて食料が増えます。肥沃な農場で1.5、[普通の農場](../buildings/standard-farm.md)で1、やせた農場で0.5です。荷は10でいっぱいになります。
- **風車：** 帰り道の40m以内に自分か同盟者の[風車](../buildings/windmill.md)があれば、そこに6秒間立ち寄り、荷が二倍になります（[改良型風車](../upgrades/advanced-windmill.md)の研究後は×2.5）。
- **メイポール：** 安息日（七回に一度）に、50m以内の[メイポール](../buildings/maypole.md)で踊った農民は、以後1.5倍の速さで耕します（[ベルテインの祭り](../upgrades/festival-of-beltane.md)の研究後は1.8倍、[サウィンの祭り](../upgrades/festival-of-samhain.md)の研究後は2.2倍、[女神の祝福](../upgrades/sacrifice-for-fertility.md)の研究後は2.5倍）。代わりに教会で祈ると、この効果はなくなります（[教会とメイポール](../mechanics/peasants-and-work.md#church-and-maypole)）。
- **食料供給：** 耕している農民は、一人につき軍の維持費4に当たる食料を支えます（[重い犂](../upgrades/heavy-plough.md)の研究後は6、[馬具](../upgrades/horse-harness.md)の研究後は10、[輪作](../upgrades/crop-rotation.md)の研究後は15）。[食料、人口、維持費](../mechanics/population-and-food.md)を参照してください。
- **届けるときの維持費：** 荷の一部は軍の食事に回ります。その割合は、食料供給に対する軍の維持費の割合と同じです（[維持費の負担](../mechanics/population-and-food.md#the-upkeep-penalty)）。
- **制限：** [憑依](possess.md)されたユニットには命じられません。

## 使えるユニットと建物 <!-- #offered-by -->

<!-- gen:trained -->
- **使えるユニットと建物：** [農民](../units/peasant.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- なし。そのユニットや建物があればいつでも使えます。
<!-- /gen:needs -->

## ヒント <!-- #tips -->

- 農場が完成すると、建てた農民の一人が自動で耕し始めます。
- 畑を耕す農民は、食料そのものよりも食料供給のほうで役立ちます。軍を大きくする前に、十分な人数を働かせておきましょう。
- 肥沃な土地では、やせた土地の三倍の食料がとれます。農場は良い土地に置きましょう（[農場と地面](../mechanics/resources.md#farms-and-the-ground)）。
