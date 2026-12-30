---
title: Cursori
order: 110
translation-of: 8c542a385e99
---

# Cursori <!-- #cursors -->

Quando è selezionato qualcosa, il puntatore del mouse mostra **che cosa farebbe un clic destro** in quel punto. Sopra un albero il puntatore di un contadino diventa un'ascia, sopra un nemico quello di un soldato diventa una spada. Se non è selezionato nulla, o lì non c'è nulla da fare, è la semplice freccia.

Il cursore e il clic destro vanno sempre d'accordo: l'ordine indicato dal cursore è quello che dà il clic destro.

## I cursori comuni <!-- #the-common-cursors -->

Le immagini sono quelle del gioco; i file si trovano in `Interface\` nella tua installazione.

| Cursore | File | Ordine | Compare quando |
|---|---|---|---|
| ![](game:Interface/C_DEFAULT.TGA) | C_Default | – | Qui non c'è nulla da fare |
| ![](game:Interface/C_Move.tga) | C_Move | Muovere | Sopra il terreno libero |
| ![](game:Interface/c_attack_normal.tga) | c_attack_… | Attaccare | Sopra un nemico: vedi [sotto](#attack-cursors) |
| ![](game:Interface/c_chop_wood.tga) | c_chop_wood | Abbattere un albero | Un contadino sopra un albero che ha ancora legna, con meno di 5 taglialegna |
| ![](game:Interface/c_minerock.tga) | c_minerock | Estrarre (pietra o oro) | Un contadino sopra una roccia o un giacimento d'oro |
| ![](game:Interface/C_Food.tga) | C_Food | Coltivare | Un contadino sopra una tua fattoria in cui non lavora nessuno |
| ![](game:Interface/C_Deliver.tga) | C_Deliver | Consegnare risorse | Chi porta un carico, sopra un edificio che lo accetta |
| ![](game:Interface/c_repair.tga) | c_repair | Terminare l'edificio, Riparare | Un costruttore sopra un edificio non finito o danneggiato che non è in fiamme |
| ![](game:Interface/c_entre.tga) | c_entre | Presidiare, Salire sul carretto | Sopra un edificio o un carretto con posto libero |
| ![](game:Interface/C_Defend.tga) | C_Defend | Proteggere | Sopra qualsiasi unità o edificio tuo o di un alleato |
| ![](game:Interface/C_Train.tga) | C_Train | Allenarsi | Un soldato che ha ancora da imparare, sopra un fantoccio da addestramento con posto libero |
| ![](game:Interface/c_heal.tga) | c_heal | Curare, Rifornire di munizioni | Un guaritore sopra un'unità o una formazione ferita |
| ![](game:Interface/c_shop.tga) | c_shop | Commerciare alla bottega, Cambiare merci in oro | Un bottegaio o un mercante sopra una bottega o un mercato |
| ![](game:Interface/c_board.tga) | c_board | Salire a bordo | Sopra una barca con posto libero |
| ![](game:Interface/c_follow.tga) | c_follow | Seguire | Sopra un'unità (tieni premuto **F**) |
| ![](game:Interface/c_join_formation.tga) | c_join_formation | Unirsi alla formazione | Un soldato sopra una formazione |
| ![](game:Interface/c_arson.tga) | c_arson | Appiccare il fuoco | Sopra un edificio nemico |

**Sopra ciò che è tuo, Proteggere è l'ordine di riserva.** Sopra una fattoria in cui si lavora già, sopra un fantoccio da addestramento con cinque soldati, o con un soldato già addestrato a metà, il cursore è quello della guardia: è giusto così, lì gli altri ordini non sono possibili.

Ogni ordine nei dati di gioco può avere un cursore proprio: gli incantesimi, gli atti di Dio, la cattura degli edifici, far saltare le porte, il lavoro di sacerdoti e druidi. Gli ordini di una mod portano i loro.

## Cursori d'attacco <!-- #attack-cursors -->

Sopra un'unità nemica, un combattente mostra una di tre spade:

- **verde:** lo scontro favorisce la tua unità (secondo i valori dei dati di gioco su quali tipi di unità sono efficaci contro quali altri);
- **rossa:** favorisce il nemico;
- **semplice:** non favorisce di molto nessuno dei due, o il bersaglio è un edificio.

## Truppe da tiro e macchine d'assedio <!-- #missiles-and-siege-engines -->

Arcieri, moschettieri e macchine d'assedio mostrano:

- **una freccia** dove possono tirare;
- **una freccia infuocata** contro un edificio, se tirano proiettili incendiari;
- **«troppo vicino»** al di sotto della gittata minima di una macchina d'assedio;
- **«fuori gittata»** oltre la portata.

## Più di un ordine <!-- #more-than-one-order -->

Spesso nello stesso punto sono possibili più ordini: un soldato sopra un edificio alleato potrebbe fargli la guardia o presidiarlo. Il cursore mostra il primo ordine adatto, nella sequenza in cui li elencano i dati di gioco, con «Muovere» sempre per ultimo.

- **E** passa al prossimo ordine possibile in quel punto ([Ordine successivo sotto il cursore](../../controls/keys.md#selection-and-orders)); dopo l'ultimo ricomincia dal primo. La scelta vale fino al tuo prossimo clic sinistro.
- **F** tenuto premuto: l'ordine Seguire, dove è possibile; **G** tenuto premuto: Proteggere.

## Cursori di pattuglia <!-- #patrol-cursors -->

Tenendo premuto **R** (con qualcosa selezionato) il cursore diventa quello di pattuglia; con **Maiusc+R**, quello del punto di passaggio. Un clic destro avvia allora la pattuglia. Vedi [Ordini](../../controls/orders.md#patrol).

> wkbai: il cursore viene scelto come nell'originale: gli ordini che hanno un cursore, senza incantesimi e atti di Dio, con «Muovere» per ultimo. Una formazione offre solo ciò che offrono i suoi membri, più i propri attacchi di formazione.
