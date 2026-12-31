---
title: Sala de escaramuça
order: 50
translation-of: e59c020da9d3
---

# Sala de escaramuça <!-- #skirmish-lobby -->

Prepare uma partida em qualquer mapa contra generais da IA: quem joga em cada posição inicial, o mapa e as regras e, próprios do wkbai, o dia e a noite, as estações, o tempo e o vento. Depois, clique em Iniciar.

A mesma sala, com uma lista de convidados e um bate-papo, é a sala do anfitrião de uma [partida multijogador](../multiplayer/host.md).

![A sala de escaramuça, aba Jogadores](shot:frontend-skirmish-players)

## As abas <!-- #the-tabs -->

- **[Jogadores](players.md):** as posições iniciais: você, generais da IA ou ninguém, com cores e equipes.
- **[Configurações](settings.md):** o mapa, os recursos iniciais, o modo de jogo e as opções de regras.
- **[Estações e tempo](weather.md):** o dia e a noite, as estações, o tempo, o céu e a correnteza dos rios.
- **[Vento e marés](wind.md):** a direção e a força do vento, se ele afeta o jogo e as marés.
- **[Alistamento](army.md):** só no modo Valhalla: as companhias com que seu exército começa.

## Iniciar <!-- #start -->

Inicia a partida com esta preparação. Fica cinza enquanto algo impede a partida de começar; o motivo aparece em vermelho ao lado.

## Por que Iniciar está cinza <!-- #why-start-is-grey -->

- **Nenhum mapa escolhido:** escolha um na [aba Configurações](settings.md#the-map-list).
- **Generais da IA em um mapa de ilhas:** a IA não sabe jogar em “Três Ilhas” e “Quatro Ilhas”; deixe as posições dela para humanos ou vazias, ou escolha outro mapa.
- **Dois jogadores com a mesma cor:** cada jogador precisa de uma cor só sua; clique em uma cor na [aba Jogadores](players.md#colour) para mudá-la.
- **Valhalla sem exército:** no modo Valhalla, cada jogador humano precisa alistar um exército na [aba Alistamento](army.md).
- **Nenhuma posição humana:** uma posição tem de ser sua.
- No multijogador, também: um convidado que não está pronto ou uma posição ocupada por um convidado que saiu.

## Perguntas ao iniciar <!-- #questions-at-the-start -->

Algumas preparações são permitidas, mas o jogo pergunta antes:

- **Só um jogador:** começar sem nenhum adversário.
- **Todos em uma só equipe:** ninguém para enfrentar.
- **Convidados demais** (multijogador): os convidados sem posição que passam do número de espectadores permitido são removidos quando a partida começa.

## Voltar <!-- #back -->

Volta ao [menu principal](../main.md). Esc faz o mesmo. A sala guarda a preparação para a próxima vez que você a abrir, até o wkbai ser fechado.

## Dicas <!-- #tips -->

- A sala lembra o último mapa escolhido; um mapa novo redefine as posições (você na primeira, General da IA aleatório nas outras).
- Passe o mouse sobre um general da IA na lista para ler a história dele antes de escolhê-lo.

> wkbai: as verificações antes do início são as do original, na mesma ordem. Estações e tempo, a IA em Lua, a IA ministerial, IA agressiva e Gravar partida são do próprio wkbai.
