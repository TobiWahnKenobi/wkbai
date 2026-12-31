---
title: Formazioni
order: 90
translation-of: b14d96dd7a54
---

# Formazioni <!-- #formations -->

Otto o più soldati di un tipo possono schierarsi in un blocco. Una formazione si muove unita, combatte unita e si divide i colpi che riceve. Come dare l'ordine è spiegato in [l'ordine di formazione](../commands/formation.md); questa pagina parla delle regole.

## Schierarsi <!-- #forming-up -->

- **Almeno 8** unità. In una formazione si possono mescolare fanti e cavalieri, arcieri e picchieri ([formazioni miste](#mixed-formations)).
- **Quattro forme:** linea, colonna, cerchio e cuneo. Il cuneo è riservato alle unità pesanti.
- **Aggregarsi:** altre unità del tipo possono [unirsi](../commands/join-formation.md) a una formazione, che si schiera di nuovo insieme a loro.
- **Scioglimento:** una formazione che scende sotto gli **8** membri si scioglie in unità singole.

| Forma | Come si dispone |
|---|---|
| **Linea** | almeno due righe, fino a 12 per riga |
| **Colonna** | circa dieci righe in profondità, stretta |
| **Cuneo** | uno in punta, poi 2, 3, 4 ... |
| **Cerchio** | anelli rivolti all'esterno; il raggio dell'anello esterno è di 12 m o più |

## Bonus <!-- #bonuses -->

Una formazione moltiplica l'attacco e l'armatura dei suoi membri e cambia la loro velocità di marcia:

| Forma | Attacco | Armatura | Velocità (a piedi / a cavallo) | Divide un colpo con | Danni totali subiti |
|---|---|---|---|---|---|
| Linea | ×1,2 | ×1,2 | −10% / −10% | i 5 più vicini | 60% |
| Colonna | ×0,7 | ×0,5 | +40% / ±0 | i 2 più vicini | 20% |
| Cuneo | ×1,5 | ×0,5 | ±0 / +10% | i 4 più vicini | 40% |
| Cerchio | ×1,0 | ×1,5 | ±0 / ±0 | gli 8 più vicini | 80% |

- **Un'armatura sopra 1 protegge di più:** l'armatura si sottrae all'attacco, quindi con ×1,5 toglie a ogni colpo una volta e mezza il suo valore.
- **Danni divisi.** Un colpo da più di 4 punti vita a un membro schierato non ricade solo su di lui: la parte indicata si distribuisce in modo uguale tra i membri più vicini, compreso quello colpito. Una linea colpita per 10 perde in tutto 6 punti vita, 1,2 per ciascuno di 5 uomini. Una formazione non ancora schierata (che si sta ancora disponendo) non divide i danni.
- **Il primo colpo del cuneo** infligge il triplo dei danni, una volta per ogni ordine di cuneo.
- **La fanteria pesante in cerchio** subisce il 30% in meno dai proiettili, e un cerchio risponde agli attacchi da ogni lato.
- **L'esperienza** è la media della formazione per tutti quelli che stanno sotto la media ([esperienza](experience.md)).

## Combattere <!-- #fighting -->

- **Se riceve l'ordine di attaccare**, una formazione marcia in blocco verso il bersaglio e attacca appena arriva: ogni membro sceglie una vittima entro 40 m e la affronta, andandole incontro a piedi o a cavallo se non è ancora a portata. Ogni membro che non ha ancora una vittima viene mandato contro una, quindi combatte l'intera formazione, in una linea o in una colonna come in un cuneo, non solo i primi che entrano in contatto. Ogni 2,5 secondi chi si trova a più di 30 m viene richiamato, e a scontro finito il blocco si schiera di nuovo dov'è.
- **Senza ordini**, una formazione da corpo a corpo non carica chi si avvicina. Reagisce ai colpi:
  - un colpo al **fronte** di un membro (o in qualsiasi punto di un cerchio) fa rispondere l'intera formazione;
  - un colpo al **fianco o alle spalle** di un membro lo fa uscire dalla formazione e combattere da solo; dopo 5 secondi anche il resto della formazione entra nello scontro. Il membro rientra quando è inattivo.
- **Le formazioni da tiro** tirano dai loro posti e non lasciano mai il blocco per farlo. Da ferme tirano a tutto ciò che è a portata e ignorano Non tirare. Se vengono attaccate corpo a corpo, si difendono.
- **La carica di un cuneo** funziona allo stesso modo: colpiscono per primi i cavalieri in punta, e gli altri si uniscono nel giro di pochi secondi, anche quando il cuneo riceve l'ordine di muovere attraverso il nemico.
- **Cavalcare in mezzo al nemico:** un cavaliere che finisce tra i soldati nemici, per esempio dopo che un cuneo ha attraversato una linea di giavellottisti o di altri tiratori leggeri, li combatte invece di restare fermo in mezzo a loro.
- **Dopo un cambio di formazione**, la formazione conta come inattiva appena si è schierata, quindi i suoi arcieri e le altre truppe da tiro tornano a tirare ai nemici che vedono.
- **Le truppe leggere in formazione non arretrano tirando.**
- **I membri gravemente feriti** (15% dei punti vita o meno) escono e corrono a casa.
- Il morale non esiste: una formazione non va in rotta.

## Muoversi <!-- #moving -->

- Una formazione marcia a tre quarti del passo del suo membro più lento, così chi è rimasto indietro può raggiungerla.
- Un **cerchio** non può muoversi. Non accetta ordini di marciare, seguire, proteggere o attaccare: cambiane prima la forma. Combatte solo i nemici entro 8 m.
- Su un terreno accidentato i membri possono uscire per un po' dai loro posti e poi raggiungere gli altri.

## Formazioni miste <!-- #mixed-formations -->

Nell'originale una formazione mista regolava la distanza tra i posti sulla prima unità che capitava e metteva ogni membro dove si trovava per caso, quindi gli arcieri finivano in prima fila e i cavalieri stavano addosso ai lancieri.

Con le **Formazioni miste migliorate** di wkbai (attivate per impostazione predefinita, [l'opzione](../options/controls/mouse.md#improved-mixed-formations)):

- le distanze tra i posti sono quelle del membro più ingombrante, ma mai oltre 25 m dal centro, così le estremità restano nello scontro;
- in una linea, una colonna o un cuneo i cavalieri occupano i lati esterni, le truppe da corpo a corpo le righe davanti, e arcieri e moschettieri quelle dietro;
- la formazione valuta per ogni tipo di membro se il bersaglio è a portata, e quando viene mandata a combattere i suoi arcieri e moschettieri tirano invece di sguainare la spada.

In entrambi i casi è il membro più lento a dettare il passo della formazione.

![Una linea di armigeri che resiste alla cavalleria, con un cerchio alle spalle](shot:mech-formations-line-orb)

> **wkbai.** Nelle versioni precedenti di wkbai combattevano solo i primi tre membri di una formazione, mentre gli altri stavano a guardare; ora combattono tutti, come nell'originale.
