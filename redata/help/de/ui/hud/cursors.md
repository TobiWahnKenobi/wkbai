---
title: Mauszeiger
order: 110
translation-of: 8c542a385e99
---

# Mauszeiger <!-- #cursors -->

Ist etwas ausgewählt, zeigt der Mauszeiger, **was ein Rechtsklick an dieser Stelle bewirken würde**. Über einem Baum wird der Zeiger eines Bauern zur Axt, über einem Feind der eines Soldaten zum Schwert. Ist nichts ausgewählt oder dort nichts zu tun, ist er der einfache Pfeil.

Mauszeiger und Rechtsklick stimmen immer überein: Was der Zeiger zeigt, ist der Befehl, den der Rechtsklick gibt.

## Die häufigsten Mauszeiger <!-- #the-common-cursors -->

Die Bilder stammen aus dem Spiel selbst; die Dateien liegen in `Interface\` in deinem Spielordner.

| Zeiger | Datei | Befehl | Erscheint |
|---|---|---|---|
| ![](game:Interface/C_DEFAULT.TGA) | C_Default | – | Hier ist nichts zu tun |
| ![](game:Interface/C_Move.tga) | C_Move | Bewegen | Über freiem Boden |
| ![](game:Interface/c_attack_normal.tga) | c_attack_… | Angreifen | Über einem Feind: siehe [unten](#attack-cursors) |
| ![](game:Interface/c_chop_wood.tga) | c_chop_wood | Material sammeln | Ein Bauer über einem Baum mit Holz, an dem weniger als 5 Holzfäller arbeiten |
| ![](game:Interface/c_minerock.tga) | c_minerock | Abbauen (Stein oder Gold) | Ein Bauer über einem Felsen oder Goldvorkommen |
| ![](game:Interface/C_Food.tga) | C_Food | Bauernhof | Ein Bauer über deinem Bauernhof, auf dem niemand arbeitet |
| ![](game:Interface/C_Deliver.tga) | C_Deliver | Rohstoffe abliefern | Jemand mit einer Last über einem Gebäude, das sie annimmt |
| ![](game:Interface/c_repair.tga) | c_repair | Gebäude fertigstellen, Reparieren | Ein Baumeister über einem unfertigen oder beschädigten Gebäude, das nicht brennt |
| ![](game:Interface/c_entre.tga) | c_entre | Besetzen, Betreten | Über einem Gebäude oder Karren mit freiem Platz |
| ![](game:Interface/C_Defend.tga) | C_Defend | Bewachen | Über jeder eigenen oder verbündeten Einheit und jedem solchen Gebäude |
| ![](game:Interface/C_Train.tga) | C_Train | Üben | Ein Soldat, der noch lernt, über einer Übungspuppe mit freiem Platz |
| ![](game:Interface/c_heal.tga) | c_heal | Heilen, Munition auffüllen | Ein Heiler über einer verwundeten Einheit oder Formation |
| ![](game:Interface/c_shop.tga) | c_shop | Im Laden handeln, Waren zu Gold machen | Ein Händler oder Kaufmann über einem Laden oder Markt |
| ![](game:Interface/c_board.tga) | c_board | An Bord gehen | Über einem Boot mit freiem Platz |
| ![](game:Interface/c_follow.tga) | c_follow | Folgen | Über einer Einheit (**F** halten) |
| ![](game:Interface/c_join_formation.tga) | c_join_formation | In Formation gehen | Ein Soldat über einer Formation |
| ![](game:Interface/c_arson.tga) | c_arson | Brandstiftung | Über einem feindlichen Gebäude |

**Bei deinen eigenen Leuten und Gebäuden ist Bewachen der Ersatzbefehl.** Über einem Bauernhof, auf dem schon jemand arbeitet, über einer Übungspuppe mit fünf Soldaten oder mit einem schon halb ausgebildeten Soldaten zeigt der Mauszeiger Bewachen: Das ist richtig, die anderen Befehle passen dort nicht.

Jeder Befehl der Spieldaten kann seinen eigenen Mauszeiger mitbringen: Zauber, Taten Gottes, das Erobern von Gebäuden, das Aufsprengen von Toren, die Arbeit von Priestern und Druiden. Die Befehle einer Mod bringen ihre eigenen mit.

## Zeiger für den Angriff <!-- #attack-cursors -->

Über einer feindlichen Einheit zeigt ein Kämpfer eines von drei Schwertern:

- **grün:** Dieses Duell begünstigt deine Einheit (nach den Werten der Spieldaten, welche Einheitentypen sich gegen welche gut schlagen);
- **rot:** Es begünstigt den Feind;
- **einfach:** keinen von beiden besonders, oder das Ziel ist ein Gebäude.

## Geschosse und Belagerungsgerät <!-- #missiles-and-siege-engines -->

Bogenschützen, Musketiere und Belagerungsgeräte zeigen:

- **einen Pfeil**, wo sie schießen können;
- **einen brennenden Pfeil** gegen ein Gebäude, wenn sie mit Feuer schießen;
- **„zu nah“** innerhalb der Mindestreichweite eines Belagerungsgeräts;
- **„außer Reichweite“** jenseits ihrer Reichweite.

## Mehr als ein Befehl <!-- #more-than-one-order -->

Oft passen mehrere Befehle zur selben Stelle: Ein Soldat über einem verbündeten Gebäude könnte es bewachen oder besetzen. Der Mauszeiger zeigt den ersten, der passt, in der Reihenfolge der Spieldaten, Bewegen immer zuletzt.

- **E** schaltet zum nächsten passenden Befehl weiter ([Nächster Befehl am Mauszeiger](../../controls/keys.md#selection-and-orders)); nach dem letzten kommt wieder der erste. Die Wahl gilt bis zu deinem nächsten Linksklick.
- **F** gehalten: Folgen, wo es passt; **G** gehalten: Bewachen.

## Zeiger für die Patrouille <!-- #patrol-cursors -->

Hältst du **R** (und ist etwas ausgewählt), wird der Mauszeiger zum Patrouillenzeiger, mit **Umschalt+R** zum Wegpunktzeiger. Ein Rechtsklick schickt die Auswahl dann auf Patrouille. Siehe [Befehle](../../controls/orders.md#patrol).

> wkbai: Der Mauszeiger wird wie im Original gewählt: die Befehle mit einem Zeiger, ohne Zauber und Taten Gottes, Bewegen zuletzt. Eine Formation bietet nur an, was ihre Mitglieder anbieten, dazu ihre eigenen Formationsangriffe.
