---
title: Informazioni su wkbai
order: 950
translation-of: ae0a4af35fb5
---

# Informazioni su wkbai <!-- #about-wkbai -->

wkbai è un nuovo motore per il gioco di strategia in tempo reale *Warrior Kings: Battles* (2003). È un progetto indipendente di appassionati, realizzato con l'aiuto dell'IA e studiando come funziona il gioco originale.

## Nessuna affiliazione <!-- #not-affiliated -->

wkbai non è in alcun modo affiliato, approvato o collegato a Black Cactus Games, agli autori, agli editori o ai titolari dei diritti di *Warrior Kings* e *Warrior Kings: Battles*. Non è nemmeno collegato a wkbre2 o al suo autore AdrienTD. *Warrior Kings* è un marchio dei suoi titolari.

wkbai non contiene nessuna parte del gioco: né codice, né mappe, modelli, texture, suoni o testi. Ti serve la tua copia di *Warrior Kings: Battles*, che wkbai legge ([installare wkbai](install.md)). Le immagini della guida vengono catturate sul tuo computer dalla tua copia, e non vengono mai distribuite.

## La licenza <!-- #the-licence -->

wkbai è software libero sotto la **GNU General Public License, versione 3** (GPL-3). Il testo completo è nel file `LICENSE` accanto a `wkbai.exe`. In breve:

- Puoi usare wkbai per qualsiasi scopo e darne copie a chiunque.
- Puoi modificarlo. Se distribuisci una versione modificata, dev'essere sotto la stessa licenza e accompagnata dal suo codice sorgente.
- wkbai è fornito senza alcuna garanzia.

## Il codice sorgente <!-- #the-source-code -->

Il file `SOURCE.txt` accanto a `wkbai.exe` indica la versione esatta del codice sorgente da cui è stata compilata la tua copia, e dove ottenerlo gratuitamente.

wkbai è una versione modificata di **wkbre2**, il motore open source di AdrienTD per *Warrior Kings* e *Warrior Kings: Battles*, anch'esso sotto GPL-3. Tutto il merito di wkbre2 va ad AdrienTD e a chi vi ha contribuito.

## Il lavoro di altri <!-- #other-peoples-work -->

wkbai è costruito con altro software libero, ciascuno sotto la propria licenza, tutte compatibili con la GPL-3. `THIRD-PARTY-NOTICES.md` li elenca con le loro versioni, e la cartella `licenses` contiene i testi completi delle licenze. Tra questi:

| Componente | Che cosa fa in wkbai | Licenza |
|---|---|---|
| Diligent Engine | disegna il gioco con Direct3D 12 e Vulkan | Apache-2.0 |
| SDL | finestra, tastiera e mouse | Zlib |
| OpenAL Soft | suono 3D | LGPL-2.0 o successiva |
| mpg123 | riproduce la musica | LGPL-2.1 |
| Lua | gli script dei menu e dell'interfaccia, le IA in Lua | MIT |
| Dear ImGui | disegna forme e testi di menu e finestre, e gli strumenti per sviluppatori | MIT |
| AMD FidelityFX | upscaling e anti-aliasing FSR | MIT |
| AMD FSR API headers | permettono al plugin FSR 4 di wkbai di comunicare con i file di AMD | MIT |
| ENet | gioco in rete | MIT |
| MD4C, lunasvg | le pagine e i diagrammi di questa guida | MIT |

Le due librerie LGPL sono file DLL separati, quindi si possono sostituire con altre compilazioni della stessa versione.

**Non fanno parte di wkbai:** i file firmati di AMD per FSR 4, che puoi aggiungere tu ([AMD FSR 4](options/graphics/anti-aliasing.md#amd-fsr-4)); il plugin che li usa è codice proprio di wkbai sotto licenza MIT. Il server di gioco Nakama, che puoi ospitare per le partite online, è un programma separato di Heroic Labs sotto licenza Apache-2.0 ([ospitare un server Nakama](multiplayer/nakama-server.md)).

## Riconoscimenti <!-- #credits -->

La schermata [Riconoscimenti](ui/frontend/credits.md) del menu principale mostra chi ha realizzato *Warrior Kings: Battles*, e poi chi ha realizzato wkbai.
