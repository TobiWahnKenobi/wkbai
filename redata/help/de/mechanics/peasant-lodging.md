---
title: Bauern bei Nacht und im Winter
order: 35
translation-of: 45610cde73b3
---

# Bauern bei Nacht und im Winter <!-- #peasants-at-night-and-in-winter -->

> **wkbai.** All das gibt es nur in wkbai. Das Originalspiel kennt weder Tag und Nacht noch Jahreszeiten. Es geschieht nur, wenn du es in der Lobby im Reiter *Jahreszeiten & Wetter* einschaltest ([der Reiter für das Wetter](../ui/frontend/skirmish/weather.md)).

Zwei Schalter entscheiden darüber:

| Schalter | Braucht | Voreinstellung der Lobby |
|---|---|---|
| **Bauern schlafen nachts** | Tag und Nacht an | an |
| **Feldarbeiter überwintern im Haus** | Jahreszeiten an | an |

## Nacht <!-- #night -->

- **In der Abenddämmerung** (wenn das Tageslicht unter die Hälfte fällt) geht jeder Bauer zur nächsten eigenen Unterkunft: einem Haus, einem Dorf, dem Gutshof, Bergfried, der Burg oder dem Palast. Ein Fundament zählt nicht, ebenso wenig ein Gebäude unter 10 % seiner Festigkeit. Der Aufbruch verteilt sich über eine halbe Minute.
- **Unterwegs und im Haus** lässt sich der Bauer nicht auswählen und nimmt keine Befehle an. Unterwegs können Feinde ihn trotzdem angreifen.
- **Bauleute, Reparierende, Löschende** und Bauern auf dem Weg zur Miliz beenden erst ihre Aufgabe und gehen dann hinein.
- **Im Morgengrauen** kommen sie heraus und kehren zu ihrer Arbeit zurück: zum selben Baum, Vorkommen, Hof oder Laden oder, wenn es ihn nicht mehr gibt, zum nächsten seiner Art im Umkreis von 40 m.
- **Nachts wird nichts gesammelt.** Ein Bauer im Haus bringt nichts ein.
- **Am Gebäude zu sehen:** Unter dem Festigkeitsbalken jeder deiner Unterkünfte mit Bauern darin zeigt ein Abzeichen einen Mond (die Nacht) oder eine Schneeflocke (den Winter) und wie viele darin sind. Wählst du das Gebäude aus, sagt seine Anzeige zum Beispiel „4 Bauern schlafen hier“ oder „3 Bauern über den Winter im Haus“. In deiner Statistik zählen sie weiter mit.
- **Die Wege werden beschleunigt.** Hin- und Rückweg gehen schneller (bis zum doppelten Tempo), sodass sie höchstens ein Zwanzigstel des Tages brauchen.
- **Keine Unterkunft:** Hat ein Spieler keine, bleibt sein Bauer stehen, wo er ist, bis eine gebaut wird.
- **Unterkunft verloren:** Fällt sein Gebäude unter 10 % oder wird es zerstört, kommt der Bauer heraus und sucht die nächste Unterkunft (oder geht tagsüber an die Arbeit).
- **Feuer:** Brennt eine Unterkunft, kommen ihre Schläfer und alle, die dorthin unterwegs sind, heraus, löschen das Feuer und reparieren dann das Gebäude. Danach gehen sie wieder hinein, wenn es noch Nacht ist, sonst an ihre Arbeit. In eine brennende Unterkunft geht niemand.
- **Der Alarm:** Nachts oder im Winter weckt ein feindlicher Soldat im Umkreis von 30 m um eine Unterkunft die Bauern, die in diesem Gebäude schlafen, und nur diese. Bauern auf dem Weg dorthin gehen zu einer anderen Unterkunft ([vom Feind geweckt](#woken-by-the-enemy)).
- **Siedlung entfernt:** Wird ein Dorf oder eine Stadt entfernt, kommen die darin schlafenden Bauern zu einer anderen deiner Siedlungen und gehen zur nächsten Unterkunft, statt mit ihr verloren zu gehen.

## Vom Feind geweckt <!-- #woken-by-the-enemy -->

Bauern, die ein Feind vor der Tür weckt, tun das Erste davon, was ihnen möglich ist:

1. **Ein Feuer löschen** in einer deiner Unterkünfte im Umkreis von 60 m.
2. **Eine beschädigte Unterkunft reparieren** im Umkreis von 60 m, wenn dort für jeden feindlichen Soldaten mindestens fünf ihrer Bauern sind.
3. **Fliehen** zur nächsten sicheren Unterkunft und dort weiterschlafen. In der Nähe einer sicheren Unterkunft ist kein Feind, und sie brennt nicht.
4. **Weglaufen** vor dem Feind, wenn es keine sichere Unterkunft gibt. Sie gehen wieder schlafen, wenn der Feind fort ist.

**Nachts arbeiten sie nicht.** Bauern, die wegen eines Feindes oder eines Feuers nachts wach sind, weigern sich bis zum Morgengrauen, Felder zu bestellen, Holz zu fällen, Bergbau zu treiben, im Laden zu arbeiten oder neue Gebäude zu errichten, auch wenn du es befiehlst. Du kannst sie aber bewegen, Feuer löschen und reparieren lassen und zur Miliz rufen. Im Winter geweckte Feldarbeiter verweigern die Arbeit genauso.

## Winter <!-- #winter -->

- **Feldarbeiter** gehen in der ersten Abenddämmerung des Winters hinein und kommen im ersten Morgengrauen des Frühlings heraus. Andere Bauern behalten ihren gewohnten Tag.
- **Die Versorgung läuft weiter.** Ein Feldarbeiter im Haus zählt weiter zu deiner Versorgung, für den Winter verringert wie bei jedem Feldarbeiter ([Felder im Winter](seasons-weather.md#fields-in-winter)).
- **Winterhandwerk.** Jeder Feldarbeiter im Haus gibt auf Holz und Gold, das deine Bauern abliefern, **0,2 %** dazu, höchstens **5 %** (25 Feldarbeiter). Auch Stein bekommt den Bonus, als Material. Nahrung nicht. Die obere Leiste zeigt ihn, zum Beispiel „Handwerk +1,4 %“.

## Was das für dich heißt <!-- #what-it-means-for-you -->

- Nachts versiegen deine Einnahmen. Sammle bei Tag, was die Nacht nicht bringt, und lege Nahrung für den Winter zurück.
- Felder und Bergwerke einer schlafenden Stadt sind leer: Die Nacht ist eine gute Zeit für Überfälle, für dich und deine Feinde. Ein Überfall auf ein Haus oder Dorf weckt nicht den Rest der Stadt, stelle also Soldaten in die Nähe deiner abgelegenen Unterkünfte.
- In der Zahl der untätigen Bauern fehlen die, die gerade hineingehen, im Haus sind oder warten.

![Bauern gehen in der Abenddämmerung heim in ein Dorf](shot:mech-peasants-dusk)
