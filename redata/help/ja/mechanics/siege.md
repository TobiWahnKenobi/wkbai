---
title: 攻城戦
order: 110
translation-of: d3fe60d2ce65
---

# 攻城戦 <!-- #siege -->

建物と城壁は頑丈です。剣や槍では、一撃で**0.1**の構造ダメージしか与えられません。攻城兵器のない軍では、家一軒にも途方もない時間がかかります。町を落とすには、それに合った道具が必要です。

## 構造ダメージ <!-- #structural-damage -->

建物へのダメージは、ユニットへのダメージとは別に数えられます。ゲームセットの例を挙げます。

| 攻撃する側 | 構造ダメージ |
|---|---|
| 兵士、農民 | 一撃ごとに0.1 |
| [工兵](../units/sapper.md) | 一撃ごとに20 |
| [破城槌](../units/battering-ram.md)、[フォモールの怪物](../units/rock-thrower.md) | 一撃ごとに40 |
| [マンゴネル](../units/mangonel.md)の弾 | 40 |
| [射石砲](../units/bombard.md)の弾 | 50 |
| [トレビュシェット](../units/trebuchet.md)の弾 | 65 |
| [ロケット発射台](../units/rocket-launcher.md) | 一撃ごとに135、ロケットは着弾点の近くに250 |
| [帝国戦象](../units/war-elephant.md)、大型の精霊 | 80～100 |
| [大天使](../units/michael.md)、[アバドン](../units/abaddon.md) | 150 |

火も、建物にじわじわとダメージを与えます（[建物と建設](buildings-and-construction.md#fire)）。

## 攻城兵器 <!-- #siege-engines -->

- **射程：** 攻城兵器は遠くまで届きますが（マンゴネル90m、射石砲150m、トレビュシェット160m、ロケット200m）、近すぎる目標には当てられません。最低でもマンゴネルは15m、トレビュシェットと射石砲は20m、ロケットは25m離れている必要があります。
- **設置：** トレビュシェットはその場で組み立てられ、動かせません。ロケット発射台は、移動するには片付け（[牽引準備](../commands/limber.md)、5秒）、撃つには[設置](../commands/unlimber.md)する必要があります。マンゴネルと射石砲はすぐに撃てます。
- **範囲ダメージ：** 石は、着弾点から8m以内の全員に当たります。味方も例外ではありません（[戦闘](combat.md#splash-and-friendly-fire)）。弾が当たった建物で建設や修理をしている農民も傷つきます。
- **ギリシア火**（トレビュシェットの研究）は、10m以内の建物を燃やします。
- **弾薬**には限りがあります。[補給馬車](../units/supply-wagon.md)で補充します。
- **護衛を付けましょう。** 攻城兵器は遅く、接近されると弱い兵器です。守りのない攻城兵器は、軽騎兵や近接兵にあっさり倒されます。

## 城壁を越える、破る <!-- #getting-over-and-through-walls -->

- **[攻城塔](../units/siege-tower.md)：** 城壁まで押していくと、中の部隊が城壁を[登り](../commands/scale-siege-tower.md)、向こう側に降ります。
- [**工兵**](../units/sapper.md)は、城壁や建物の下に[爆薬地雷](../buildings/explosive-mine.md)（武器庫で研究）を掘って起爆します。敵の工兵は、地雷を[解除](../commands/defuse-mine.md)できます。
- [**密偵**](../units/spy.md)は、建物に火を放ち（[放火](../commands/arson.md)）、[城門を爆破](../commands/blow-open-gates.md)できます。
- **道がふさがれているとき：** 敵の城壁や建物が邪魔で目標にたどり着けないと、兵士はその城壁や建物を攻撃します。弓兵と銃兵はそれを撃ちます。

## 守り <!-- #defending -->

- **城壁**は都市とともにできます。ギルド会館の研究で、木柵が石の城壁になり、さらにルネサンスの城壁、帝国の城壁になります（[強化城壁へのアップグレード](../upgrades/stockade-to-unaligned-wall.md)、[胸壁へのアップグレード](../upgrades/unaligned-wall-to-technological-wall.md)、[城塁へのアップグレード](../upgrades/technological-wall-to-celestial-wall.md)）。
- **城門**は、味方の部隊を外に出し、敵を城壁の前で食い止めます。開閉は城門のパネルで行います。
- **塔と砦**は、部隊が駐留していると撃ちます（[駐留](buildings-and-construction.md#garrisons)）。建物の強度が10%を下回ると、駐留している部隊は無傷で外に出されます。
- **修理：** 攻撃されている間でも、農民に城壁を直させましょう（[城壁を修理](../commands/repair-wall.md)）。

![重装兵に守られ、石の城壁を砲撃するトレビュシェットとマンゴネル](shot:mech-siege-trebuchet)

> **wkbai：** 城壁の上は、オリジナル版でもwkbaiでも歩けません。攻城塔の部隊は、城壁の向こう側の地面に降ります。
