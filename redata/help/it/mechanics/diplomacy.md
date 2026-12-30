---
title: Diplomazia
order: 150
translation-of: 7bd4f3d975d9
---

# Diplomazia <!-- #diplomacy -->

## Le tre relazioni <!-- #the-three-relations -->

Tra due giocatori qualsiasi c'è una sola relazione, uguale per entrambi:

| Relazione | Che cosa significa |
|---|---|
| **Alleato** | Le vostre unità non si attaccano mai e possono proteggersi a vicenda. Vedi le unità degli alleati anche nella nebbia. Le chiese, i mulini a vento e gli altri edifici simili degli alleati servono anche ai tuoi contadini. |
| **Neutrale** (in pace) | Le unità si lasciano in pace, ma non si condivide niente. |
| **Nemico** | Le unità combattono appena si vedono. All'inizio ogni giocatore è nemico di tutti, se le squadre non stabiliscono altro. |

## Cambiare relazione <!-- #changing-relations -->

Le scelte fatte nella sala decidono se le relazioni possono cambiare durante la partita ([le impostazioni della sala](../ui/frontend/skirmish/settings.md)):

- **Consenti la diplomazia attivata, nessuna squadra:** ogni giocatore può cambiare le sue relazioni.
- **Squadre scelte:** per tutta la partita i compagni di squadra sono alleati e tutti gli altri nemici.
- **Né l'una né le altre:** tutti sono nemici di tutti, per tutta la partita.

Quando i cambiamenti sono consentiti:

- **Una relazione peggiore la decidi subito tu:** dichiari guerra a un alleato o a un neutrale, o sciogli un'alleanza.
- **Una migliore è un'offerta.** L'altro giocatore la vede e può accettarla; se accetta, la relazione vale per entrambi. Le offerte non scadono. Un'offerta decade se la ritiri o se stabilisci invece una relazione peggiore.
- **La resa non esiste.**

## Le finestre <!-- #the-windows -->

La barra superiore ha tre pulsanti ([le finestre della diplomazia](../ui/hud/diplomacy-window.md)):

- **Diplomazia:** la tua relazione con ogni giocatore e le offerte da fare, accettare o ritirare. È acceso solo quando i cambiamenti sono consentiti.
- **Diplomazia globale:** le relazioni di tutti con tutti. Richiede una [taverna](../buildings/tavern-wood.md).
- **Tributi:** dai cibo, materiali o oro a un altro giocatore. Richiede una [stazione commerciale](../buildings/trading-post.md), e che la diplomazia sia consentita o che siano state scelte le squadre.

## Tributi <!-- #tributes -->

- Scegli le quantità per ogni giocatore e ogni bene: un clic aggiunge 10, Maiusc+clic 50, un clic destro toglie 10. Non puoi dare più di quello che hai.
- **Invia** consegna tutto in una volta, direttamente nelle scorte dell'altro, che riceve un avviso.
- I generali IA possono chiederti un tributo, a volte con una minaccia.

## I generali IA e la diplomazia <!-- #ai-generals-and-diplomacy -->

- I generali IA fanno offerte e rispondono a quelle altrui, tra loro e con te, secondo il loro carattere: alcuni sono servili, altri schietti, altri arroganti. I loro messaggi appaiono in una finestra con il loro ritratto.
- I valori che hanno nell'editor (avidità, slealtà, orgoglio, cordialità, loquacità) guidano il loro comportamento ([avversari IA](ai-opponents.md)).

![La finestra Diplomazia con un'alleanza offerta da un generale IA](shot:mech-diplomacy-offer)

> **wkbai.** Le tre finestre, le offerte, i tributi e i messaggi dell'IA funzionano tutti come nell'originale. Quando uno script cambia una relazione, wkbai mostra sempre un avviso all'altra parte; l'originale aggiornava soltanto la sua finestra.
