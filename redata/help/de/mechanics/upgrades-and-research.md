---
title: Ausbildung und Forschung
order: 65
translation-of: c2d4a624e5a9
---

# Ausbildung und Forschung <!-- #training-and-research -->

## Einheiten ausbilden <!-- #training-units -->

Wähle ein Gebäude aus und klicke auf der Befehlsleiste auf die Schaltfläche einer Einheit ([Befehlsleiste](../ui/hud/command-panel.md)).

- **Der Preis wird beim Klick bezahlt.** Jeder Klick stellt eine weitere Einheit hinten in die Warteschlange. Brichst du eine wartende Einheit ab (klicke auf ihr Bild in der Warteschlange), bekommst du den vollen Preis zurück.
- **Zustände der Schaltfläche:**
  - hell: Du kannst sie jetzt ausbilden.
  - grau: Du kannst sie dir noch nicht leisten, oder du bist an deiner Bevölkerungsgrenze; ausgebildet wird, sobald es geht.
  - Geisterbild: Dir fehlt ein Gebäude oder eine Forschung (der Tooltip sagt, was), oder deine [Gesinnung](alignment.md) schließt sie aus.
  - mit Warnung: Die Ausbildung brächte deine Armee über deine Versorgung ([Nahrung und Nahrungsverbrauch](population-and-food.md)). Du darfst sie trotzdem ausbilden.
- **Ausbildungszeit.** Eine Einheit wächst in ihrem Gebäude, bis sie ihre vollen Trefferpunkte hat, jeden Augenblick um einen festen Betrag; eine große Einheit dauert also länger als eine kleine. Der Fortschrittsbalken des Gebäudes zeigt es an.
- **Die Bevölkerungsgrenze** hält die Warteschlange an, solange du an ihr bist ([Bevölkerung](population-and-food.md#the-population-limit)).
- **Sammelpunkt.** Rechtsklicke bei ausgewähltem Gebäude auf den Boden (oder einen Baum, Hof, ein Vorkommen oder eine Übungspuppe): Neue Einheiten gehen dorthin und beginnen mit der Arbeit, wenn es dort eine gibt.

## Forschung <!-- #research -->

Manche Gebäude bieten statt Einheiten **Forschungen** an (auch Verbesserungen genannt). Eine Forschung kaufst du einmal je Spieler; sie gilt dann für alle deine Einheiten, auch die später ausgebildeten.

- Klicke auf ihre Schaltfläche; der Preis wird sofort bezahlt, und der Balken des Gebäudes füllt sich, jede Sekunde einen Schritt, bis sie fertig ist. Dann ertönt ein Gong.
- Wird das Gebäude zerstört, bevor die Forschung fertig ist, kannst du sie anderswo neu beginnen.
- Was eine Forschung bewirkt, steht im Tooltip der Schaltfläche. Die Seiten der [Verbesserungen](../upgrades/index.md) zählen alle auf.

## Rüstungen und Waffen <!-- #armour-and-weapons -->

Die [Schmiede](../buildings/blacksmith.md) verbessert Rüstungen und Waffen jeder Klasse in drei Stufen. Jede Stufe vervielfacht Angriff oder Rüstung der Klasse:

| Stufe | Faktor | Freigeschaltet durch |
|---|---|---|
| 1 | ×1,15 | die Schmiede selbst |
| 2 | ×1,3 | ein [Kloster](../buildings/monastery.md), einen [Heiligen Hain](../buildings/temple.md) oder ein [Sägewerk](../buildings/sawmill.md) |
| 3 | ×1,45 | die [Universität](../buildings/university.md) |

Die vier Klassen werden getrennt erforscht:

| Klasse | Rüstungen | Waffen |
|---|---|---|
| Schwere Infanterie | [Schuppenpanzer](../upgrades/heavy-infantry-scalemail.md), [Kettenhemd](../upgrades/heavy-infantry-chainmail.md), [Plattenrüstung](../upgrades/heavy-infantry-plate-armour.md) | [Damaszener Stahl](../upgrades/heavy-infantry-damascene-blade.md), [Schweißdamast](../upgrades/heavy-infantry-pattern-welded-blade.md), [Gehärteter Stahl](../upgrades/heavy-infantry-tempered-steel-blade.md) |
| Leichte Infanterie | [Lederrüstung](../upgrades/light-infantry-leather-armour.md), [Gehärtete Lederrüstung](../upgrades/light-infantry-hardened-leather-armour.md), [Ringpanzer](../upgrades/light-infantry-ringmail-armour.md) | [Waffen mit Eisenspitze](../upgrades/light-infantry-iron-tipped-weapon.md), [Waffen mit Stahlspitze](../upgrades/light-infantry-steel-tipped-weapon.md), [Panzerbrechende Waffen](../upgrades/light-infantry-armour-piercing-weapon.md) |
| Schwere Kavallerie | [Rossharnisch aus Leder](../upgrades/heavy-cavalry-leather-barding.md), [Rossharnisch aus Kettengeflecht](../upgrades/heavy-cavalry-mail-barding.md), [Rossharnisch aus Platten](../upgrades/heavy-cavalry-plate-barding.md) | [Hufeisen](../upgrades/horse-shoe.md), [Steigbügel](../upgrades/stirrup.md), [Schlachtross](../upgrades/warhorse.md) |
| Leichte Kavallerie | [Gesteppter Waffenrock](../upgrades/light-cavalry-quilted-hauberk.md), [Rossharnisch aus Kettengeflecht](../upgrades/light-cavalry-mail-barding.md), [Rossharnisch aus Platten](../upgrades/light-cavalry-plate-barding.md) | [Waffen mit Eisenspitze](../upgrades/light-cavalry-iron-tipped-weapon.md), [Waffen mit Stahlspitze](../upgrades/light-cavalry-steel-tipped-weapon.md), [Panzerbrechende Waffen](../upgrades/light-cavalry-armour-piercing-weapon.md) |

Die Faktoren gelten in der Schadensrechnung ([Kampf](combat.md#hand-to-hand-damage)): Bessere Waffen erhöhen den Angriff vor der Rüstung, bessere Rüstung erhöht das, was davon abgezogen wird.

## Forschung für die Wirtschaft <!-- #economy-research -->

| Forschung | Wo | Wirkung |
|---|---|---|
| [Schwerer Pflug](../upgrades/heavy-plough.md), [Pferdegeschirr](../upgrades/horse-harness.md), [Fruchtfolge](../upgrades/crop-rotation.md) | [Gildenhaus](../buildings/guildhall-stone.md) | Versorgung je Feldarbeiter 6, 10, 15 ([Nahrung](population-and-food.md#the-food-support)) |
| [Verbesserte Windmühle](../upgrades/advanced-windmill.md), [Verbessertes Sägewerk](../upgrades/advanced-sawmill.md) | [Universität](../buildings/university.md) | der Bonus der Mühle ×2,5 statt ×2 |
| [Gemeinsame Sicht](../upgrades/reconnaissance.md) | [Handelsposten](../buildings/trading-post.md) | deine Verbündeten sehen, was deine Einheiten sehen ([Kriegsnebel](fog-of-war.md#allies)) |

![Die Befehlsleiste einer Schmiede mit den Forschungen für Rüstungen und Waffen](shot:mech-research-blacksmith)
