---
title: Carregar jogo
order: 30
translation-of: ba703abaa134
---

# Carregar jogo <!-- #load-game -->

Abre um jogo salvo ou reproduz uma partida gravada. Você chega aqui pelo [menu principal](main.md) e pelo [menu do jogo](ingame-menu.md).

![Carregar jogo com a lista de jogos salvos](shot:frontend-load)

## As abas <!-- #the-tabs -->

- **Escaramuça:** todos os jogos salvos: os que você salvou e os cenários salvos que vêm com o jogo (como “Torre de menagem de Marjoria”).
- **Campanha** e **Multijogador:** em cinza por enquanto. Os jogos salvos ainda não são separados por modo; por isso, estão todos em Escaramuça.
- **Gravações:** as partidas gravadas; veja abaixo.

## A lista <!-- #the-list -->

Uma linha por jogo salvo, por nome. Clique em um para selecioná-lo; um clique duplo o carrega na hora. A roda do mouse rola a lista; quando há mais jogos do que cabem, a barra de rolagem à direita também.

## Gravações <!-- #replays -->

As partidas gravadas com **Gravar partida**, na [aba Configurações](skirmish/settings.md#record-game) da sala de escaramuça, da mais recente para a mais antiga, em quatro colunas:

- **Nome:** o nome da gravação (de início, o mapa, a data e a hora).
- **Mapa:** o mapa em que se jogou.
- **Data:** quando foi gravada.
- **Duração:** quanto tempo a partida durou.

Uma gravação reproduz a partida inteira dentro do próprio jogo, tal como aconteceu, sem névoa de guerra. Durante a reprodução, você pode pausar, mudar a velocidade e avançar; veja [assistir a uma gravação](help:ui/hud/replay).

![A aba Gravações](shot:frontend-load-replays)

## Carregar <!-- #load -->

Carrega o jogo salvo selecionado ou inicia a gravação selecionada. Um clique duplo em uma linha faz o mesmo.

## Renomear <!-- #rename -->

Só na aba Gravações: dá um novo nome à gravação selecionada. Abre-se uma caixa com o nome a mudar; **OK** (ou Enter) confirma o novo nome, **Cancelar** (ou Esc) deixa como estava. Só muda o nome exibido, não a pasta da gravação.

## Excluir <!-- #delete -->

Exclui o jogo salvo selecionado, depois de perguntar. Só dá para excluir jogos que você mesmo salvou; os jogos salvos e os níveis que vêm com o jogo, não, e para eles o botão fica cinza. Os arquivos que acompanham o jogo salvo são excluídos junto.

## Começar em pausa <!-- #start-paused -->

A opção à direita de Voltar, desligada de início. Ligada: um jogo salvo ou uma gravação espera depois de carregar. Um jogo salvo mostra o tempo, o vento e a maré com que foi salvo e continua quando você pressiona a tecla de pausa (P). Uma gravação começa com a sua própria [tecla de pausa](../../controls/keys.md#replays) (de início, também P) ou com o botão de reproduzir; um avanço a leva adiante e a deixa em pausa. É a mesma opção da sala de escaramuça; veja [Começar em pausa](skirmish/settings.md#start-paused).

## Voltar <!-- #back -->

Volta à tela de onde você veio. Esc faz o mesmo.

## Dicas <!-- #tips -->

- Seus jogos salvos ficam na sua pasta de usuário, `%APPDATA%\wkbai\saved\Save_Games`, nunca na pasta do jogo.
- Uma partida multijogador salva continua a partir de [Multijogador > Carregar jogo](multiplayer/index.md#load-game), não daqui, para que os outros jogadores possam retomar seus lugares.

> wkbai: as gravações são do próprio wkbai. Os jogos são salvos no formato de texto do jogo original.
