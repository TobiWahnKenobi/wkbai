---
title: Menu do jogo
order: 120
translation-of: cc437b3f359b
---

# Menu do jogo <!-- #in-game-menu -->

Pressione **Esc** durante uma partida (a tecla é [`openMenu`](help:key/openMenu) e pode ser mudada). Uma coluna de botões com moldura dourada se abre sobre o campo de batalha escurecido. Pressione Esc de novo ou clique em Voltar ao jogo para fechá-la.

![O menu do jogo sobre uma partida em andamento](shot:frontend-ingame)

## Jogo pausado <!-- #game-paused -->

Com um só jogador, a partida para enquanto o menu está aberto, e o menu avisa isso no alto. No multijogador, a partida continua para todos.

## Voltar ao jogo <!-- #return-to-game -->

Fecha o menu e volta à partida.

## Salvar jogo <!-- #save-game -->

Salva o jogo. Na primeira vez, pede um nome ([Salvar como](save.md)); depois, salva direto por cima do mesmo nome. Fica cinza quando você não pode salvar: como convidado na partida de outro jogador.

## Salvar como <!-- #save-game-as -->

Salva com um novo nome; veja [Salvar como](save.md).

## Carregar jogo <!-- #load-game -->

Abre [Carregar jogo](load.md) para você carregar um jogo salvo ou uma gravação no lugar da partida atual.

## Reiniciar nível <!-- #restart-level -->

Pergunta antes e então recomeça o mesmo mapa desde o início, com a mesma preparação.

## Opções <!-- #options -->

Abre as [Opções](../../options/index.md). A maioria das configurações vale assim que você clica em OK, com a partida ainda aberta ao fundo.

## Ir para o menu principal <!-- #exit-to-main-menu -->

Pergunta antes e então encerra a partida e volta ao [menu principal](main.md). Em uma província da campanha, sair assim não a conquista.

## Sair para o Windows <!-- #exit-to-windows -->

Pergunta antes e então fecha o wkbai.

Fechar a janela do wkbai (pelo botão de fechar, com Alt+F4 ou pela barra de tarefas) durante uma partida abre este menu com a mesma pergunta, como Esc faria (com um só jogador, a partida entra em pausa): **Sim** encerra o jogo; **Não** (ou Esc) fecha o menu, e a partida continua.

## Dicas <!-- #tips -->

- Esc fecha primeiro o que estiver aberto: uma pergunta, depois uma tela aberta a partir deste menu e, por fim, o próprio menu.
- As janelas de instruções e de objetivos de um nível ficam por baixo do menu enquanto ele está aberto e não recebem cliques até ele se fechar; veja [a tela de jogo](help:ui/hud).

> wkbai: o menu tem os itens e o visual do original. Reiniciar nível, Ir para o menu principal e Sair para o Windows perguntam antes de agir, como no original.
