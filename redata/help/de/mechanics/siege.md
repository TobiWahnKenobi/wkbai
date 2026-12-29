---
title: Belagerung
order: 110
translation-of: 9c3900930f2a
---

# Belagerung <!-- #siege -->

Gebäude und Mauern sind zäh. Ein Schwert oder Speer richtet nur **0,1** Gebäudeschaden pro Schlag an; eine Armee ohne Belagerungsgeräte kann also ewig an einem einzigen Haus sitzen. Um eine Stadt zu knacken, brauchst du das richtige Werkzeug.

## Gebäudeschaden <!-- #structural-damage -->

Schaden an Gebäuden zählt getrennt vom Schaden an Einheiten. Einige Beispiele aus den Spieldaten:

| Angreifer | Gebäudeschaden |
|---|---|
| Soldaten, Bauern | 0,1 pro Schlag |
| [Sappeur](../units/sapper.md) | 20 pro Schlag |
| [Rammbock](../units/battering-ram.md), [Fomorische Bestie](../units/rock-thrower.md) | 40 pro Schlag |
| Kugel des [Mangonels](../units/mangonel.md) | 40 |
| Kugel der [Bombarde](../units/bombard.md) | 50 |
| Kugel des [Triboks](../units/trebuchet.md) | 65 |
| [Raketenwerfer](../units/rocket-launcher.md) | 135 pro Schlag, Raketen 250 nahe dem Einschlag |
| [Imperialer Kriegselefant](../units/war-elephant.md), große Elementare | 80 bis 100 |
| [Erzengel](../units/michael.md), [Abaddon](../units/abaddon.md) | 150 |

Auch Feuer richtet stetig Schaden an ([Gebäude und Bauen](buildings-and-construction.md#fire)).

## Belagerungsgeräte <!-- #siege-engines -->

- **Reichweiten.** Belagerungsgeräte schießen weit (ein Mangonel 90 m, eine Bombarde 150 m, ein Tribok 160 m, Raketen 200 m), treffen aber nichts in der Nähe: 15 m beim Mangonel, 20 m bei Tribok und Bombarde, 25 m bei Raketen.
- **Aufbau.** Ein Tribok wird vor Ort gebaut und bleibt dort: Er kann sich nicht bewegen. Ein Raketenwerfer muss zum Bewegen zusammengepackt ([Aufprotzen](../commands/limber.md), 5 Sekunden) und zum Schießen [abgeprotzt](../commands/unlimber.md) werden. Mangonels und Bombarden schießen sofort.
- **Streuschaden.** Steine treffen jeden im Umkreis von 8 m um den Einschlag, auch deine eigenen Leute ([Kampf](combat.md#splash-and-friendly-fire)). Auch Bauleute und Reparierende an einem getroffenen Gebäude werden verletzt.
- **Griechisches Feuer** (Forschung für den Tribok) setzt Gebäude im Umkreis von 10 m in Brand.
- **Munition** geht aus; ein [Vorratswagen](../units/supply-wagon.md) füllt sie wieder auf.
- **Schütze sie.** Belagerungsgeräte sind langsam und im Nahkampf schwach. Leichte Kavallerie und Nahkämpfer machen mit einem unbewachten kurzen Prozess.

## Über und durch Mauern <!-- #getting-over-and-through-walls -->

- **[Belagerungsturm](../units/siege-tower.md):** An eine Mauer geschoben, lässt er die Truppen darin sie [erklimmen](../commands/scale-siege-tower.md) und auf der anderen Seite hinuntersteigen.
- **[Sappeure](../units/sapper.md)** graben [Sprengminen](../buildings/explosive-mine.md) (Forschung in der Waffenkammer) unter Mauern und Gebäude und zünden sie. Ein feindlicher Sappeur kann eine Mine [entschärfen](../commands/defuse-mine.md).
- **[Spione](../units/spy.md)** können Gebäude in Brand setzen ([Brandstiftung](../commands/arson.md)) und [Tore aufsprengen](../commands/blow-open-gates.md).
- **Ein versperrter Weg:** Kommen Soldaten nicht an ihr Ziel, weil eine feindliche Mauer oder ein feindliches Gebäude im Weg steht, greifen sie diese Mauer oder dieses Gebäude an. Bogenschützen und Musketiere schießen darauf.

## Verteidigen <!-- #defending -->

- **Mauern** kommen mit der Stadt. Die Forschungen des Gildenhauses machen aus deiner Palisade Steinmauern und dann die Mauern der Renaissance und des Imperiums ([Ausbau zur befestigten Mauer](../upgrades/stockade-to-unaligned-wall.md), [Ausbau zur Zinnenmauer](../upgrades/unaligned-wall-to-technological-wall.md), [Ausbau zur Wallmauer](../upgrades/technological-wall-to-celestial-wall.md)).
- **Torhäuser** lassen deine Truppen hinaus und halten Feinde vor der Mauer. Öffne und schließe sie über ihre Befehlsleiste.
- **Türme und Festungen** schießen, wenn sie besetzt sind ([Garnisonen](buildings-and-construction.md#garrisons)). Fällt ihr Gebäude unter 10 %, wird die Besatzung unverletzt hinausgeworfen.
- **Repariere** Mauern mit Bauern ([Mauer reparieren](../commands/repair-wall.md)), auch unter Beschuss.

![Ein Tribok und Mangonels beschießen eine Steinmauer, während Waffenknechte sie bewachen](shot:mech-siege-trebuchet)

> **wkbai.** Weder das Original noch wkbai hat begehbare Mauerkronen: Die Truppen des Belagerungsturms landen auf dem Boden hinter der Mauer.
