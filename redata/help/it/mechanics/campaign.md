---
title: La campagna Kingmaker
order: 200
translation-of: fc7443968517
---

# La campagna Kingmaker <!-- #the-kingmaker-campaign -->

La campagna è la conquista della terra di Orbis, provincia dopo provincia. Ogni provincia è una battaglia su una mappa propria contro uno o più generali IA. Ciò che vinci in una provincia lo porti con te nella successiva. Le schermate sono descritte in [le schermate della campagna](help:ui/frontend/campaign).

## Iniziare una campagna <!-- #starting-a-campaign -->

- **Nuova campagna:** dalle un nome. Puoi stabilirne l'inizio: cibo, materiali e oro di partenza e fino a 3 **progressi** per ciascun tipo, pagano, imperiale e rinascimentale. Una nuova campagna comincia con la storia e con Angland già scelta.
- **Carica campagna:** continua una campagna salvata. Ogni campagna conserva le province conquistate, ciò che si porta dietro e il proprio seme casuale.

## La mappa <!-- #the-map -->

- **Dove puoi attaccare:** all'inizio solo la provincia di partenza; poi ogni provincia confinante con una che possiedi. Sono quelle con il segno del bersaglio.
- **Le province conquistate** hanno i colori della loro regione. Puoi rigiocarne una, ma la seconda volta non dà alcun bonus.
- **Il pannello** mostra la provincia sotto il mouse (o quella scelta): i suoi generali IA con i loro livelli, che cosa ottieni conquistandola e la sua storia.
- **I generali** che incontri sono distribuiti in base al seme della campagna: quelli della storia nelle loro province, gli altri secondo il livello (Recluta, Veterano, Élite; [avversari IA](ai-opponents.md)).

## Giocare una provincia <!-- #playing-a-province -->

- Parti dalla posizione 1 con ciò che la tua campagna si porta dietro: il suo **cibo, i materiali e l'oro**, il suo **limite di popolazione** e i suoi **progressi**.
- **Angland**, la prima provincia, stabilisce da sé le risorse di partenza la prima volta che la giochi: 600 di cibo, 600 di materiali, 300 d'oro e un limite di popolazione di 100. I tuoi progressi restano.
- **I progressi** decidono quali edifici puoi costruire: un edificio richiede abbastanza progressi del suo tipo ([allineamento](alignment.md#in-the-campaign)).
- **Ogni provincia ha obiettivi propri** e scene della storia. All'inizio una finestra ti presenta la missione; gli obiettivi della missione (O, o il pulsante della barra superiore) elencano che cosa fare, e un anello dorato sulla minimappa può indicare dove.
- La nebbia di guerra è sempre attiva. Giorno e notte, stagioni e tempo di wkbai sono disattivati.
- **Se perdi** torni al menu principale; la provincia resta da conquistare e puoi riprovare.

## Il bottino di guerra <!-- #spoils-of-war -->

Vincere in una provincia significa conquistarla e riceverne il bonus. I bonus sono per lo più:

- un **limite di popolazione** più alto (+20 o +40 per la maggior parte delle province);
- un **progresso** (pagano, imperiale o rinascimentale);
- **cibo** o **materiali** in più (+50 o +100) per le province successive.

Le scorte che hai alla fine di una provincia non si conservano; passano avanti solo i valori della campagna stessa, aumentati da ogni bonus.

![La mappa della campagna con le province conquistate e i prossimi bersagli](shot:mech-campaign-map)

## Altre campagne <!-- #other-campaigns -->

Kingmaker viene letta dal file della campagna originale quando la carichi, e si gioca come sempre. Una mod può portare altre campagne, o modificare Kingmaker, con file `campaign.json`: una mappa di conquista come quella di Kingmaker, capitoli in ordine, o una campagna ramificata in cui la missione successiva dipende da come hai vinto l'ultima. Come si fanno è spiegato in [creare campagne e missioni](campaigns-and-missions.md).

> **wkbai.** Le campagne sono salvate in file propri di wkbai; i profili `.usr` dell'originale non si possono caricare. La mappa di ogni provincia è inoltre nell'elenco delle schermaglie fin dall'inizio.
