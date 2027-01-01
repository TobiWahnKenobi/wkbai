---
title: Controles da gravação
order: 100
translation-of: 457ac40b6cd2
---

# Controles da gravação <!-- #replay-controls -->

![Os controles da gravação abaixo da barra superior](shot:hud-replay-controls)

Uma partida gravada é reproduzida na tela normal do jogo, com uma barra de controles abaixo da barra superior, no meio. Você pode mover a câmera, selecionar unidades para vê-las e abrir as [estatísticas e a linha do tempo](chronicle.md), que mostram todos os jogadores. Você não pode dar ordens: não há botões de comando. Carregue uma gravação em **Carregar jogo > Gravações** (veja [Carregar jogo](help:ui/frontend/load)).

## Os controles <!-- #the-controls -->

Da esquerda para a direita:

- **Reproduzir / pausar** (**P**). Também inicia uma gravação que [começou em pausa](../frontend/load.md#start-paused).
- **As velocidades** 0,5x, 1x, 2x, 4x, 8x e 16x; a que está em uso fica acesa. **+** e **−** do teclado numérico as percorrem.
- **“>> 1:00”** avança um minuto.
- **Registro** abre o [registro de eventos](#the-event-log) (**L**).
- **O tempo já reproduzido / a duração total**, por exemplo “12:40 / 25:03”.

Abaixo deles, uma linha diz o que está acontecendo: “Em pausa”, “Avançando até 15:00…”, “Fim da gravação” ou “Velocidade 16x (real: 6,2x)” quando o computador não consegue reproduzir tão rápido.

## A barra <!-- #the-bar -->

Abaixo dos botões, uma barra se enche conforme a gravação avança. Marcas nela indicam eventos: **vermelhas** para combates, **brancas** para povoados e jogadores. Coloque o mouse sobre uma marca para ler o evento; clique nela para ver o lugar.

## Avançar <!-- #jumping-ahead -->

Clique na barra **à frente** da parte já reproduzida para avançar até lá, ou clique em “>> 1:00”. O jogo corre até esse ponto o mais rápido que consegue enquanto você assiste, com o destino em cor mais clara na barra. Uma gravação não pode voltar.

## O registro de eventos <!-- #the-event-log -->

![O registro de eventos da gravação com todos os filtros ligados](shot:hud-replay-log)

**L** ou **Registro** abre uma janela com todos os eventos anunciados até agora, do mais recente ao mais antigo, cada um com a hora e o ícone. Os botões no alto a filtram: **Combates**, **Povoados**, **Construções**, **Unidades**. Clique em uma linha para ver o lugar.

As linhas aparecem no [idioma](help:option/language) que você escolheu. Depois de uma troca de idioma, as que já estão no registro ficam como estavam; as novas seguem o novo idioma.

## Eventos <!-- #events -->

Conforme a gravação avança, cada evento é anunciado em uma linha no alto da tela (que some depois de 6 segundos) e marcado no minimapa por algum tempo:

- batalhas (espadas cruzadas; um barco para uma batalha naval), cercos, incursões e, quando uma batalha termina, quem perdeu quantos;
- povoados fundados, construções concluídas, destruídas ou capturadas;
- unidades treinadas (somadas por jogador a cada 15 segundos de jogo);
- jogadores derrotados (uma cruz vermelha);
- heróis que surgem e tombam.

> wkbai: as gravações e a reprodução delas são do próprio wkbai. “Gravar partida”, nas configurações da sala, liga a gravação.
