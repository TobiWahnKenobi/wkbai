---
title: Aba Configurações
order: 20
translation-of: a504bd2dd240
---

# Aba Configurações <!-- #settings-tab -->

O mapa e as regras da partida. Os valores daqui começam com os padrões do jogo original, menos Sem névoa de guerra, que vem desligado.

![A aba Configurações no modo Padrão](shot:frontend-skirmish-settings)

## Prévia do mapa <!-- #map-preview -->

A imagem do mapa escolhido, no alto à esquerda. Um mapa sem imagem mostra o nome no lugar dela.

## Filtro de jogadores <!-- #players-filter -->

**Todos** lista todos os mapas; os botões redondos de **2** a **8** listam só os mapas para esse número de jogadores. O mapa escolhido continua selecionado se ainda estiver na lista filtrada.

## A lista de mapas <!-- #the-map-list -->

Os mapas para jogar, como “Quatro Picos (2)”: o nome e depois o número de posições iniciais. Primeiro vêm os mapas de escaramuça, depois as províncias da campanha Fazedor de reis como mapas de escaramuça e, por fim, os mapas salvos com o [editor de mapas](../map-editor.md) e outras [pastas de mapa](../../editor/map-format.md), com seus próprios nomes (só com Todos). Já um mapa chamado “N Player ...” aparece entre os mapas de escaramuça ([Dar um nome para a escaramuça](../../editor/saving.md#name-it-for-skirmish)). Uma pasta de mapa pode trazer seu próprio dia, suas estações e seu tempo, e a partida começa com eles no lugar das configurações da [aba Estações e tempo](weather.md) que você deixou no padrão ([o dia e o tempo do próprio mapa](../../editor/map-format.md#the-maps-own-day-and-weather)). Clique em um mapa para escolhê-lo; a [aba Jogadores](players.md) redefine as posições. Um mapa cujo nome não começa com “N Player” recebe uma posição para cada ponto de partida que tem.

**Preparando o mapa:** uma pasta de mapa nova ou alterada é compilada primeiro ([a pasta build](../../editor/map-format.md#the-build-folder)). Uma janela “Preparando o mapa”, com uma barra de progresso e a etapa atual, cobre a sala até terminar: cerca de 40 segundos para um mapa grande, uma vez depois de cada alteração. O jogo não congela enquanto isso.

## Comida inicial, Madeira inicial e Ouro inicial <!-- #start-food-wood-and-gold -->

Quanto de cada recurso cada jogador tem no começo (só no modo Padrão). De 0 a 100.000; de início, 500 de comida, 500 de madeira e 200 de ouro. **-** e **+** mudam o valor em passos de 100 (ouro: 50); segure um botão para mudar mais depressa ou segure Shift para passos dez vezes maiores.

## Limite de população <!-- #population-limit -->

O máximo de pessoas (camponeses e soldados) que cada jogador pode ter: de 10 a 10.000, de início 200, em passos de 10 (100 com Shift). Só no modo Padrão.

## Recursos aleatórios <!-- #randomise-resource -->

Se a pedra e o ouro do mapa ficam onde o criador do mapa os colocou. **Desligado:** ficam. **Baixo**, **Médio** (de início) ou **Alto:** são removidos e espalhados de novo ao acaso, perto de cada solar e pelo mapa, nessa quantidade. Um clique passa para a próxima opção.

## Modo padrão e modo Valhalla <!-- #standard-mode-and-valhalla-mode -->

Os dois tipos de partida:

- **MODO PADRÃO:** cada jogador começa com uma cidade e desenvolve uma economia e um exército.
- **MODO VALHALLA:** cada jogador começa com um solar e um exército comprado com Pontos de recursos na [aba Alistamento](army.md). Capturar e manter bandeiras rende pontos de vitória; o primeiro jogador que atinge o limite vence, e quem perde todas as unidades está derrotado. Os controles de recursos dão lugar aos cinco controles próprios do Valhalla.

## Pontos de recursos <!-- #resource-points -->

Só no Valhalla: os pontos que cada jogador tem para alistar um exército. De 0 a 100.000, de início 2.500, em passos de 250.

## Limite de pontos de vitória <!-- #victory-point-limit -->

Só no Valhalla: os pontos de vitória que decidem a partida. Cada bandeira mantida soma pontos a cada segundo para quem a tem. De 1.000 a 1.000.000, de início 10.000, em passos de 1.000.

## Comida no modo Valhalla <!-- #valhalla-mode-food -->

Só no Valhalla: a comida que cada jogador tem para alimentar o exército. De 0 a 1.000.000, de início 20.000, em passos de 1.000.

## Vidas por unidade <!-- #unit-lives -->

Só no Valhalla: quantas vezes uma unidade morta volta. 0 quer dizer **Infinitas**, o padrão; fora isso, de 1 a 100.

## Bandeiras capturáveis <!-- #capturable-flags -->

Só no Valhalla: quantas bandeiras são colocadas no mapa para serem disputadas. De 0 a 20, de início 4.

## Equipes juntas <!-- #team-placement -->

Com equipes escolhidas na aba Jogadores, os companheiros de equipe começam em posições vizinhas ao redor do mapa, e não onde a lista os colocou. Cada jogador mantém a sua cor. Desligado de início.

## Começar em pausa <!-- #start-paused -->

Do próprio wkbai, desligado de início, só para um jogador. Ligado: a partida espera depois de carregar, e a tela mostra “A partida está em pausa. Pressione P para começar.” (com a sua própria [tecla de pausa](../../../controls/keys.md#game), se você a mudou). Até você pressionar a tecla, a IA, as unidades, o tempo e o relógio ficam parados. Enquanto isso, você pode olhar em volta e dar ordens; suas unidades partem assim que a partida começar, mas o preço de uma unidade que você treina é cobrado na hora.

É uma única opção para todas as partidas de um jogador: as escaramuças, a [campanha](../campaign-map.md#start-paused), os [tutoriais](../tutorial.md#start-paused), os [jogos salvos e as gravações](../load.md#start-paused) e um nível reiniciado. Ela aparece em cada uma dessas telas e fica salva na hora para todas as partidas seguintes. As partidas multijogador, os curtos níveis cinematográficos de uma campanha e o editor de mapas nunca esperam.

## Peça do rei <!-- #king-piece -->

Só no modo Padrão. Cada jogador recebe um rei na frente do solar, com um estandarte; se o seu rei morrer, você perde. Desligado de início.

## Sem névoa de guerra <!-- #clear-fog-of-war -->

Ligado: todos veem o mapa inteiro durante toda a partida. Desligado (o padrão do wkbai): você só vê o que suas unidades e construções veem, e o que já explorou fica escurecido. Veja [névoa de guerra](help:mechanic/fog-of-war).

## Permitir diplomacia <!-- #allow-diplomacy -->

Ligado, sem equipes escolhidas: os jogadores podem mudar suas relações durante a partida (oferecer alianças, fazer a paz, declarar guerra). Com equipes escolhidas, elas ficam como estão durante toda a partida, em qualquer caso, e os companheiros de equipe podem enviar tributos uns aos outros. Veja [diplomacia](help:mechanic/diplomacy).

## Reconhecimento em equipe <!-- #team-reconnaissance -->

Ligado: todos os jogadores começam com a pesquisa que permite aos aliados ver o que as unidades uns dos outros veem.

## Tribos bárbaras <!-- #barbarian-tribes -->

Ligado: uma ou duas cabanas bárbaras aparecem em lugares ao acaso aonde se pode chegar a partir de um solar. Os bárbaros são um jogador à parte, hostil a todos. A guarda de uma aldeia sai do círculo de cabanas para combater os inimigos que se aproximam, e os saqueadores partem da borda da aldeia.

## IA agressiva <!-- #aggressive-ai -->

Do próprio wkbai, ligado de início: os generais da IA mantêm menos camponeses e atacam sempre que podem pagar um exército. Desligado, eles jogam só como os scripts do original mandam. Uma [IA em Lua](players.md#ai) precisa desta opção ligada.

## Camponeses grátis para a IA <!-- #free-peasants-for-the-ai -->

Do próprio wkbai, ligado de início (modo Padrão, com IA agressiva ligada): cada general da IA recebe 50 de comida, o preço de um camponês, a cada 30 segundos durante os primeiros 20 minutos. Todos recebem o mesmo, 2.000 de comida no total; os jogadores humanos não recebem nada. Desligado, os generais da IA começam nas mesmas condições que você. De qualquer modo, uma IA que fique com menos de 4 camponeses e sem comida para treinar um recebe a comida para o próximo. Um jogo salvo antes de o wkbai ter esta configuração continua sem os camponeses grátis.

## Gravar partida <!-- #record-game -->

Do próprio wkbai, desligado de início: a partida é gravada para você assistir de novo em [Carregar jogo > Gravações](../load.md#replays). Uma gravação guarda só a preparação e as ordens dadas; por isso, ocupa pouco espaço.

## No multijogador <!-- #in-multiplayer -->

A sala do anfitrião tem mais configurações nesta aba; veja [a sala do anfitrião](../multiplayer/host.md#the-hosts-settings): Trancar servidor, A IA assume o lugar de quem sair, Permitir espectadores e as regras para os mods, as versões e os jogadores agentes dos convidados.

> wkbai: todas as opções e todos os controles do original estão aqui, com os mesmos padrões, exceto Sem névoa de guerra, que o wkbai deixa desligado.
