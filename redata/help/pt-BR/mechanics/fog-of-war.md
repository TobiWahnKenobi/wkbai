---
title: Névoa de guerra e visão
order: 120
translation-of: b353353108ee
---

# Névoa de guerra e visão <!-- #fog-of-war-and-sight -->

Você só vê o que as suas unidades e construções veem. O resto do mapa fica mais escuro, e as unidades inimigas ali ficam escondidas, no mapa e no minimapa.

## O que fica escondido <!-- #what-is-hidden -->

- **As unidades inimigas** (e suas flechas e disparos) fora da sua visão não aparecem.
- **As construções inimigas** só aparecem depois que você as viu, e então **como você as viu pela última vez**: uma construção destruída longe dos seus olhos continua no seu mapa até você olhar de novo. As construções neutras que fazem parte do mapa aparecem sempre.
- **As árvores** aparecem como você as viu pela última vez (abaixo).
- **O terreno** em si é sempre desenhado, só que mais escuro.
- **As unidades dos seus aliados** aparecem sempre, mas não iluminam o mapa para você, a menos que eles compartilhem a visão (abaixo).

## Árvores <!-- #trees -->

Você conhece todas as árvores do mapa como estão no começo. Depois disso, só vê uma árvore mudar onde você, ou um aliado que compartilha a visão com você, consegue enxergá-la:

- **Derrubada, esgotada ou removida longe dos seus olhos:** continua desenhada de pé, no mapa e no minimapa, até você ver de novo o lugar dela.
- **Nova ou crescida de novo longe dos seus olhos:** não aparece até você vê-la.
- Uma árvore na névoa cai sem som e sem efeitos.

Assim, os lenhadores de um inimigo podem derrubar um bosque atrás da névoa sem que o seu mapa mostre. A sua memória das árvores é guardada no jogo salvo. No multijogador, a memória de um convidado fica no computador dele e não é salva.

## Até onde uma unidade enxerga <!-- #how-far-a-unit-sees -->

- Cada tipo tem um **campo de visão** (um camponês, 7, ou seja, 35 m; muitos soldados, mais). Ele é contado em quadrados de 5 m, nas três dimensões.
- **Altura.** Cada metro que uma unidade está acima do ponto mais baixo do mapa acrescenta 0,6 m à sua visão. Um batedor em uma colina de 50 m enxerga 30 m mais longe do que um no vale. As construções ganham da mesma forma.
- **O alcance dos projéteis é o campo de visão.** Um arqueiro dispara até onde enxerga; por isso, um terreno alto aumenta também o alcance dele ([combate](combat.md#missiles)).
- **A noite e o tempo** (do próprio wkbai, quando a sala os liga) encurtam a visão longe da luz: à noite, para um valor entre 0,40 e 0,70, conforme a lua e as nuvens ([a visão à noite](day-night.md#night-sight)); na neblina, para 0,6; em uma nevasca, para a metade ([a visão com mau tempo](seasons-weather.md#sight-in-bad-weather)). Com os [tipos de neblina](seasons-weather.md#the-kinds-of-fog) da sala ligados, a neblina mais densa deixa apenas 0,25, e uma neblina também pode cobrir só uma parte do mapa e encurtar a visão só ali.
- Alguns poderes e construções mudam a visão: a pesquisa do observatório, os Atos de Deus *Visões* e *Cegueira* e outros, indicados nas suas páginas.

## Aliados <!-- #allies -->

- Com **Reconhecimento em equipe** ligado na sala, os aliados veem o que os outros veem desde o começo.
- Sem isso, um jogador só compartilha a visão com os aliados depois da pesquisa [Visão compartilhada](../upgrades/reconnaissance.md) (no entreposto comercial).

## Revelações breves <!-- #brief-reveals -->

Alguns acontecimentos mostram o inimigo a você por um momento, mesmo na névoa:

- uma unidade atingida por um projétil vê quem disparou por cerca de 3 segundos;
- a artilharia que bombardeia você e o Ato de Deus de um sacerdote contra você aparecem por 10 segundos, em volta de quem os lançou;
- a ordem [Espionar infantaria](../commands/spy-on-infantry.md) de um espião revela as tropas do inimigo por 10 segundos.

## Configurações <!-- #settings -->

- **Sem névoa de guerra** (sala) mostra o mapa inteiro a todos durante a partida toda. Fica desligado por padrão. A campanha sempre tem a névoa.
- **Quando a partida termina** para você (com vitória ou derrota) e outros ainda jogam, a névoa se levanta e você assiste a tudo. A partir daí, só pode conversar com os outros que assistem.
- **As gravações e os espectadores** veem o mapa inteiro.

![O mesmo vale visto por um batedor em uma colina e por outro ao pé dela](shot:mech-fog-hill-scout)

> **wkbai.** Versões anteriores do wkbai mostravam todas as árvores na névoa como estavam de verdade. A escuridão exata da névoa do original não foi lida dos arquivos dele; a do wkbai é uma estimativa feita a partir de capturas de tela.
