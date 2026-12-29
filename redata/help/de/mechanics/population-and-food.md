---
title: Nahrung, Bevölkerung und Nahrungsverbrauch
order: 30
translation-of: adbd4673bdd7
---

# Nahrung, Bevölkerung und Nahrungsverbrauch <!-- #food-population-and-upkeep -->

Soldaten essen. Jede Militäreinheit hat einen **Nahrungsverbrauch** (die meisten Fußsoldaten 1, Kavallerie und Belagerungsgeräte 2, Priester und große Kreaturen mehr; Bauern und Miliz 0). Deine Feldarbeiter liefern die **Versorgung**. Solange die Versorgung den Verbrauch deckt, ist alles gut; reicht sie nicht, schrumpft dein Nahrungsvorrat, und ist er leer, hungern deine Soldaten.

## Die Versorgung <!-- #the-food-support -->

Versorgung = **4 + Zahl der arbeitenden Feldarbeiter × Versorgung je Feldarbeiter**.

| Forschung (im [Gildenhaus](../buildings/guildhall-stone.md)) | Versorgung je Feldarbeiter |
|---|---|
| keine | 4 |
| [Schwerer Pflug](../upgrades/heavy-plough.md) | 6 |
| [Pferdegeschirr](../upgrades/horse-harness.md) | 10 |
| [Fruchtfolge](../upgrades/crop-rotation.md) | 15 |

Ein Feldarbeiter zählt nur, solange er auf dem Bauernhof arbeitet (der Weg zum Abliefern gehört dazu). Der Nahrungsbalken der oberen Leiste vergleicht den Verbrauch mit der Versorgung.

## Der Abzug durch den Verbrauch <!-- #the-upkeep-penalty -->

Zweierlei geschieht, sobald deine Armee mehr als nur ein wenig isst:

1. **Beim Abliefern geht Nahrung ab.** Von jeder Last Nahrung, die ein Bauer abliefert, wird der Anteil Verbrauch ÷ Versorgung abgezogen. Isst die Armee die Hälfte deiner Versorgung, bringen Feldarbeiter nur die Hälfte ihrer Nahrung ein; ist der Verbrauch so hoch wie die Versorgung oder höher, bringen sie nichts ein. (Liegst du darüber, erscheint beim Abliefern eine „0“ über den Bauern.)
2. **Der Vorrat schrumpft.** Ist der Verbrauch höher als die Versorgung, wird alle 3,1 Sekunden ein Zehntel des Fehlbetrags aus deinem Nahrungsvorrat genommen.

Eine kleine, gut genährte Armee kostet also wenig; eine Armee nahe deiner Versorgung isst den größten Teil deiner Ernte auf.

## Hunger <!-- #starving -->

Ist der Nahrungsvorrat leer und der Verbrauch noch immer höher als die Versorgung:

- Alle 3,1 Sekunden verlieren essende Soldaten Trefferpunkte: insgesamt ein Zehntel des Fehlbetrags, verteilt auf so viele von ihnen, wie der Fehlbetrag groß ist (eine Armee, die 20 über der Versorgung liegt, schadet 20 Soldaten um je 0,1).
- Nur Einheiten über einem Zehntel ihrer Trefferpunkte leiden, und **Hunger tötet nie**: Bei 1 Trefferpunkt ist Schluss.
- Dagegen helfen mehr Feldarbeiter, die Forschungen für die Landwirtschaft, weniger Soldaten oder Nahrung aus Tribut.

Bildest du eine Einheit aus, die dich über deine Versorgung bringen würde, zeigt ihre Schaltfläche eine Warnung, hindert dich aber nicht daran.

## Die Bevölkerungsgrenze <!-- #the-population-limit -->

- **Was zählt:** jede Figur, die dir gehört, auch die in Gebäuden und auf Schiffen (Geister der Geisterarmee zählen nicht). Bauern zählen wie Soldaten.
- **Die Grenze** legst du in der Lobby fest (Standard 200, in wkbai bis 10.000). An der Grenze wartet die Ausbildung: Die Warteschlange eines Gebäudes steht still, bis ein Platz frei wird.
- **KI-Generäle** der Stufe Rekrut bekommen die Hälfte der Grenze des Menschen, Veteranen drei Viertel; Elitegeneräle die volle Grenze ([Computergegner](ai-opponents.md)).
- **In der Kampagne** wächst die Grenze mit den Provinzen, die du eroberst ([Kampagne](campaign.md)).

![Der Nahrungsbalken und die Bevölkerung in der oberen Leiste, mit einer Armee über ihrer Versorgung](shot:mech-food-support)

> **wkbai.** Im Winter liegen mit den Jahreszeiten von wkbai die Felder brach, und die Versorgung je Feldarbeiter sinkt (auf die Hälfte in einem milden Winter, ein Viertel in einem normalen, nichts in einem strengen). Eine Stadt lebt dann von der Nahrung, die sie eingelagert hat. Siehe [Jahreszeiten und Wetter](seasons-weather.md#fields-in-winter).
