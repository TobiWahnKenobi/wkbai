---
title: Computergegner
order: 180
translation-of: 3509acef2d3f
---

# Computergegner <!-- #ai-opponents -->

Computerspieler sind **Computergeneräle**: Fürsten mit Namen, jeder mit einem Porträt, einer Geschichte und einem eigenen Charakter. Du wählst sie in der Lobby aus oder überlässt die Wahl dem Zufall ([die Gefechtslobby](help:ui/frontend/skirmish)).

## Stufen <!-- #tiers -->

Jeder General hat eine Stufe. Sie bestimmt vor allem, wie groß seine Armee und seine Stadt werden dürfen:

| Stufe | Bevölkerungsgrenze |
|---|---|
| **Rekrut** | die Hälfte von der des menschlichen Spielers |
| **Veteran** | drei Viertel von der des menschlichen Spielers |
| **Elite** | die volle Grenze |

## Charakter <!-- #personality -->

Der Charakter eines Generals besteht aus einer Reihe von Werten, jeder von 0 bis 100. Im [KI-General-Editor](help:ui/frontend/generaleditor) erschaffst du damit eigene Generäle:

- **Krieg:** Wirtschaft oder Militär, Überfälle oder Belagerung, der bevorzugte Weg (heidnisch, Renaissance oder imperial), Infanterie oder Kavallerie, schwere oder leichte Truppen, Führung, Eifer.
- **Diplomatie:** kriecherische, neutrale oder arrogante Nachrichten, wie oft er sich meldet und Angebote macht, Gier, Verrat, Stolz, Freundlichkeit, Redseligkeit ([Diplomatie](diplomacy.md)).

## Wie die KI spielt <!-- #how-the-ai-plays -->

Die KI von *Warrior Kings: Battles* besteht größtenteils aus Skripten der Spieldaten, der „Kingmaker“-KI. wkbai lässt sie unverändert laufen:

- Sie legt Städte und Dörfer an, schickt Bauern an die Arbeit und baut entlang des Weges, den sie gewählt hat.
- Sie bildet für jede Aufgabe die beste Einheit aus, die sie bekommen kann, und weicht auf billigere aus, wenn ihr das Gebäude, die Forschung oder das Geld fehlt.
- Sie sammelt Armeen für Verteidigung, Überfälle und Belagerungen, besetzt Türme und ruft bei einem Angriff die Miliz zu den Waffen.
- Sie setzt die Kräfte der Priester, Spione und Diplomatie so ein, wie es ihrem Charakter entspricht.

## Die KI-Auswahl in wkbai <!-- #wkbais-ai-choices -->

> **wkbai.** Neben den ursprünglichen Skripten bietet wkbai weitere Spielweisen für einen Computergeneral:

| Auswahl | Wo | Was läuft |
|---|---|---|
| **Die Kingmaker-Skripte** (Standard) | | die Skripte des Originals mit der Kriegsführung von wkbai: Sie verteidigt Palast, Städte und Bauern, schickt Angriffswellen, deren Größe sich nach der Bevölkerungsgrenze richtet, schlägt zurück und zieht sich zurück, wenn sie unterlegen ist |
| **Eine Lua-KI** | die KI-Schaltfläche im Reiter „Spieler“, für den ausgewählten KI-Platz ([Spieler](help:ui/frontend/skirmish/players/luaai)) | ein Lua-Skript spielt diesen General (das mitgelieferte *Advanced* oder eines aus einem Mod); die Kriegsführung von wkbai ist für ihn aus |
| **Ministerien** | dieselbe Schaltfläche, für den ausgewählten KI-Platz; auch zusammen mit einer Lua-KI | der General wird zu einer Regierung aus Ministerien unter einem Strategen, zusätzlich zu den Skripten ([siehe unten](#the-ministry-ai)) |

- **Aggressive KI** (Einstellung in der Lobby, standardmäßig an): Die Kingmaker-KI baut zuerst Kaserne und Ställe (mit der [Ministerien-KI](#the-ministry-ai) eine Kaserne und dann Bauernhöfe vor den Ställen), hält eine Mindestzahl an Bauern, richtet ihre Angriffe auf den nächsten Feind und verteilt Feldarbeiter zwischen ihren Siedlungen. Ausgeschaltet spielt die KI nur nach den Skripten des Originals und damit viel zurückhaltender.
- **Gratis-Bauern für die KI** (Einstellung in der Lobby, standardmäßig an): Jede KI bekommt in den ersten 20 Minuten alle 30 Sekunden den Preis eines Bauern, also 50 Nahrung. Schalte es aus, wenn die KI unter denselben Bedingungen beginnen soll wie du ([Einstellungen](help:ui/frontend/skirmish/settings/aiFreePeasants)).
- **Wetter und Nacht:** Die KIs von wkbai suchen Schutz vor der Kälte, legen Nahrung für den Winter zurück, löschen Brände und warten manchmal die Nacht ab, um anzugreifen ([Jahreszeiten und Wetter](seasons-weather.md)).
- **Zur See:** Jede KI setzt Schiffe ein, wenn auf der Karte Wasser zwischen ihr und ihren Feinden liegt ([siehe unten](#the-ai-at-sea)).
- **Bogenschützen und Hinhaltetaktik:** Ein Soldat der KI gibt eine Verfolgung auf, bei der er nicht näher kommt, und KI-Armeen beachten Feinde nicht, die ihre Soldaten nicht erreichen können. Du kannst sie also nicht mehr im Kreis herumführen oder am Wasser festhalten. Eigene Bogenschützen einer KI, die im Zurückweichen schießen, gelten weiterhin als frei für die Verteidigung ihrer Heimat.
- **Spieler, die ein Mehrspielerspiel verlassen,** kann ein Computergeneral ersetzen ([Mehrspieler](multiplayer.md)).

## Die Ministerien-KI <!-- #the-ministry-ai -->

> **wkbai.** Du wählst sie für jeden KI-Platz mit der KI-Schaltfläche im Reiter „Spieler“ ([Spieler](help:ui/frontend/skirmish/players/luaai)).

Der General wird zu einer Regierung aus Ministerien (Wirtschaft, Arbeit, Bau, Forschung, Krieg, Kundschafter, Diplomatie und auf See eine Admiralität) unter einem Strategen, zusätzlich zu den Kingmaker-Skripten. Die Ministerien handeln nur nach dem, was die eigenen Einheiten und Gebäude des Generals gesehen haben.

- **Was sie sieht:** deine Einheiten, solange sie in Sichtweite einer ihrer eigenen Einheiten oder eines ihrer Gebäude sind (die eines Verbündeten zählen nicht), und deine Gebäude, sobald sie sie einmal gesehen hat. Eine Armee, die sie nicht gesehen hat, beunruhigt sie nicht, ihre Plünderer und Bogenschützen gehen nicht auf Einheiten los, die ihnen verborgen sind, und ihre Spione müssen deinen Palast erst gefunden haben. Zwei Dinge weiß sie, ohne nachzusehen: wo jeder Spieler beginnt, wie es die Lobby zeigt, und das, wonach [die KI zur See](#the-ai-at-sea) ihre Landeplätze und Ziele auswählt. Das ist für jede KI gleich und nicht durch die Sicht begrenzt.
- **Was sie sich merkt:** Sie merkt sich deine Einheiten, auch wenn sie außer Sicht sind, traut einer Sichtung aber umso weniger, je älter sie ist: Die einer marschierenden Armee verblasst nach ein bis zwei Minuten, die eines Gebäudes hält viele Minuten. Sie bedenkt, wohin eine Armee unterwegs war; eine, die auf ihre Gebäude zumarschiert, macht ihr also mehr Sorgen als eine, die sich entfernt. Ist ihr Bild von einer Armee nahe der Heimat verblasst, schickt sie einen schnellen Soldaten, der noch einmal nachsieht. Sie vergisst eine Einheit, die sie sterben sah, eine, die nicht mehr da ist, wenn sie den Ort wieder sieht, und jede, die sie drei Minuten lang nicht gesehen hat. Miliz stellt sie nur dann als Späher auf, wenn sie sonst niemanden hat und ein Feind nahe ist.

- **Krieg:** Ihr Kriegsministerium schickt ihre Generäle auf Missionen: eine Stadt schleifen, Bauern töten, den Feind binden. Einen feindlichen Palast greift es nur mit mindestens 20 freien Soldaten an; kleinere Armeen schleifen stattdessen andere Gebäude und machen Überfälle. Zuerst verteidigt es die eigenen Städte und Bauern und ruft bei einem Angriff die Miliz, aber nur so viele, wie an Soldaten fehlen. Kommen Feinde auf ihren Palast zu, sammeln sich die Verteidiger erst dort (im Umkreis von etwa 80 m), rufen Nachzügler zurück und schlagen erst zu, wenn die Versammelten stark genug sind, statt einzeln hineinzurennen. Mönche und Horden zählt sie zu ihren Kämpfern, bei der Verteidigung wie beim Angriff. Sie bildet Soldaten aus, bevor sie weitere Gebäude baut, und stellt einen Späher als Wache auf den Weg in ihr Land. Landet irgendwo auf ihrer Heimatinsel eine feindliche Armee, verstärkt sie ihre Wache, und sie holt ihre Missionen heim, wenn die gelandete Armee stärker ist als das, was zu Hause steht. Wie früh sie ihre Missionen heimruft (bei einer Bedrohung zu Hause, einer anrückenden Armee, einer Landung), hängt von ihrem Charakter ab: Ein militärischer General hält länger durch, ein wirtschaftlicher kehrt früher um. In einem Spiel zu zweit zieht sie zu Beginn höchstens 60 Bauern auf, bis ihre Heimatwache steht, sodass ihre Soldaten früher kommen; ab drei Spielern bremst sie die Bauern nicht. Auch die Entfernung des nächsten Feindes zu Beginn ändert die Eröffnung: Zwischen 400 und 600 m hört sie in einem Spiel zu zweit ohne Nächte bei 25 statt 60 Bauern auf; unter 400 m baut sie ab Minute 2 früh eine [Taverne](../buildings/tavern-wood.md) (und den Laden, den diese braucht) für [Söldner](../units/mercenary.md), die Gold, aber keine Nahrung kosten. **Ein früher Überfall auf die Heimat:** Kommen sechs oder mehr Feinde auf 250 m an ihren Palast heran und sind sie anderthalbmal so stark wie die Verteidigung, greifen alle Bauern bis auf fünf als Miliz zu den Waffen und kämpfen weiter, bis der letzte Feind seit einer Minute nicht mehr gesehen wurde; solange fünf oder mehr ihrer Soldaten frei sind, lässt die Kriegsführung sie kämpfen, statt sie wieder an die Arbeit zu schicken. Ist die Gefahr vorbei, werden Milizionäre ohne Feind in der Nähe wieder zu Bauern und gehen zurück auf die Felder. **Vor dem Palasttor:** Ist der Feind dort stärker als alle ihre Soldaten, laufen die Bauern in der Nähe davon, statt mitten unter den Feinden weiterzuarbeiten. Nach einem Überfall, der mehrere Gebäude beschädigt hat, reparieren bis zu fünf Bauern gleichzeitig.
- **Feldzüge gegen den Palast:** Etwa ab Minute 25 stellt sie, sobald sie weiß, wo ein feindlicher Palast steht, eine Feldarmee von mindestens 30 Soldaten gegen ihn auf, gegen eine starke Wache eine größere. Ihr General bekommt eine Liste: die noch fehlenden Soldaten, ein bis zwei Sappeure und zwei bis drei Rammböcke, dazu ein Mangonel für einen General, der Belagerungen mag. Der General legt nur für diese Liste einen Teil der Einnahmen zurück, den nichts anderes ausgeben darf, und kauft davon ein. Während die Armee sich sammelt, bauen die Sappeure am Treffpunkt die Rammböcke (oder einen Tribok, wo er erforscht ist), und die Armee marschiert mit ihnen los, wenn die Liste erledigt ist oder nach etwa 8 Minuten. Bis dahin ziehen nur Überfälle und Ablenkungsangriffe aus, um dich zu beschäftigen, und ihre Spione warten mit dem Feuerlegen, bis sie marschiert.
- **Charakter:** Wie weit sie aufbaut, bevor sie zuschlägt, und wie viel sie mit List arbeitet, kommt vom Charakter und der Gesinnung des Generals. Ein Baumeister bereitet einen größeren Feldzug vor und verzichtet bis dahin auf kleine Angriffe; ein listiger General schickt einen Ablenkungsangriff los, wenn der Feldzug beginnt.
- **Wirtschaft:** Ist „Aggressive KI“ an, legt sie nach der ersten Kaserne bis zu zehn Bauernhöfe an, bevor sie die Ställe baut. Später baut sie weitere Bauernhöfe, sobald sie 250 Holz übrig hat, und ein untätiger eigener Bauer geht zuerst zu einem unbestellten eigenen Hof im Umkreis von etwa 200 m, bevor er Holz fällt. Sobald ihr Gutshof ein Bergfried geworden ist, baut sie eine [Windmühle](../buildings/windmill.md) bei einem Lager, an das viele Höfe liefern, und ein [Sägewerk](../buildings/sawmill.md) bei einem, an das viele Holzfäller liefern, auf der Seite der Arbeiter, damit ihr Heimweg daran vorbeiführt; wenn die Mühle es braucht, kommt zuerst ein Gildenhaus. Das Holz dafür spart sie an.
- **Alle Einheiten ihrer Gesinnung:** Sobald ihre Linientruppen stehen, bildet sie auch Unterstützer (Priester, Mönche, Druiden, Sukkuben), Belagerungsgeräte, Ungeheuer und Spione aus. Sie bildet nicht mehr Unterstützer aus, als ihr Plan verlangt: Ein imperialer Computerspieler hält 2 oder 3 Mönche je Kloster, nicht Dutzende. Ihre Sappeure bauen Raketenwerfer und Triboke. Ihre Einheiten nutzen ihre Kräfte: Besessenheit, Entweihen, die Flüche und Stürme, die Beschwörungen, Sprengen. Unterstützer und Spione ziehen mit, wenn sie Paläste und Städte angreift, die Belagerungsgeräte voran. Die Gebäude und Forschungen, die diese Einheiten brauchen, zieht sie ihrem üblichen Plan vor. So bringt sie sie früher ins Feld und ist in Spielen zu viert stärker. Ihre Unterstützer bleiben hinter der Kampflinie und weichen zurück, wenn ein Soldat nahe kommt, ihre Belagerungsgeräte beschießen zuerst Türme und Festungen, und ihre Spione arbeiten allein: Sie kundschaften die Kasernen aus und stecken dann die am schwächsten bewachten Gebäude in Brand.
- **Die höchste Stufe:** Sie spart Nahrung, Holz und Gold für das nächste Gebäude ihres Plans und für die wichtigsten Forschungen (Untote Legion, die Opfer für Abaddon und den Erzengel, Kreuzzug, Schießpulver, imperiales Schießpulver, Raketentechnik), schürft beim Sparen mehr Gold und baut das Observatorium und das Arkanum, die die Untote Legion braucht. In langen Spielen bringt sie ihre stärksten Einheiten deshalb früher heraus.
- **Überfälle:** Ihre Plünderer gehen zuerst auf die Mönche des Feindes los, weil diese die Verwundeten heilen, dann auf die Bauern. Ihre Bogenschützen weichen vor Soldaten zurück, die zu nahe kommen, bevor sie wieder schießen.
- **Winter:** Mit Jahreszeiten und Feldarbeitern, die im Haus überwintern, rechnet sie im Spätherbst aus, wie viele Feldarbeiter sie braucht, um das 1,5-Fache ihrer verbrauchten Nahrung zu haben, und schickt die übrigen bis zum Frühling zum Holzfällen ([Bauern im Winter](peasant-lodging.md#winter)).
- **Ihre Kolonien:** Sie hält das Gold zurück, das ein Gutshof für eine Kolonie oder ihre Burg braucht, und schürft dafür ([die KI zur See](#the-ai-at-sea)).
- **Nächtliche Angriffe:** Schlafen die Bauern nachts und sind sie schon im Haus (ihre eigenen und damit auch die ihrer Feinde), macht sie keine Überfälle auf Bauern, greift aber früher und mit geringerem Vorsprung an.
- **Bauen:** Sie hält mit ihren Baustellen etwa 275 m Abstand zum Palast eines Feindes und legt kein Dorf auf Land an, das ihre Bauern nicht zu Fuß erreichen.
- **Diplomatie:** Sie hat ein Gedächtnis. Was sie an einen Spieler verliert, hinterlässt einen Groll (doppelt so tief, wenn sie dem Spieler vertraut hat), und Tribut von einem Spieler hinterlässt Dankbarkeit; beides verblasst im Lauf einiger Minuten. Tiefer Groll führt zum Krieg und zieht ihre Angriffe an; Vertrauen bringt Friedensangebote und Bündnisse, und Angebote an sie nimmt sie an, wenn sie dir genug vertraut. Ein verräterischer General bricht vielleicht ein Bündnis mit jemandem, dem er nicht traut ([Diplomatie](diplomacy.md)).

## Die KI zur See <!-- #the-ai-at-sea -->

> **wkbai.** Die KI des Originals benutzt nie Schiffe.

Jede KI (die Kingmaker-Skripte, die Aggressive KI, eine Lua-KI und die Ministerien-KI) liest die Karte. Liegt Wasser zwischen ihr und ihren Feinden und ist der Seeweg kürzer oder der einzige, baut sie einen [Hafen](../buildings/dock-wood.md), lässt [Koggen](../units/cog.md) und Kriegsschiffe bauen, setzt ihre Armeen über, landet sie an einem sicheren Ufer, sammelt sie neu und greift an. Ihre Kriegsschiffe bekämpfen feindliche Schiffe, greifen feindliche Häfen an und beschießen die Küste.

- **Kolonien:** Eine KI kann andere Inseln wegen ihrer Rohstoffe besiedeln. Entweder baut sie einen eigenen Gutshof auf der Insel, wo sie das darf und die Insel genug einbringt, oder sie richtet eine Nachschublinie übers Meer ein: vom Dorf auf der Insel mit einem Karren zum Hafen, mit einer Kogge zum heimischen Hafen und mit einem Karren zum Gutshof ([Nachschublinien](../commands/set-up-oversea-supply-route.md)).
- **Siedler auf See:** Sie gehen an Bord einer Kogge, die nahe bei ihnen hält, und die Kogge fährt dicht ans Ufer zu denen, die noch warten; kann sie das nicht, gehen die Siedler zum Ufer an der Kogge. Kriegsschiffe begleiten die Kogge der Siedler, und sind Siedler an einer Insel verloren gegangen, fährt keiner mehr ohne zwei Kriegsschiffe dorthin.
- **Eine Burg früher:** Lohnt sich auf einer Insel ein Gutshof, darf die KI ihn aber noch nicht bauen, errichtet sie nach den Regeln des Spiels zuerst das Gebäude, das den Bergfried freischaltet, und dann das für die Burg; das für die Burg wartet, bis genug Gold dafür da ist.
- **Spielstände** bewahren die Schiffe, Fähren und Kolonien jeder KI (und die Missionen der Ministerien-KI auf See), sodass ein geladenes Spiel mit ihnen weitergeht.
- **Inselkarten:** „Drei Inseln“ und „Vier Inseln“ lassen in der Lobby weiterhin keine Computergeneräle zu, wie im Original.

![Die Spielerliste der Lobby mit drei Computergenerälen verschiedener Stufen](shot:mech-ai-lobby)
