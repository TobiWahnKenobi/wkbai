---
title: Controle por agente
order: 70
translation-of: cfb1105b2d2f
---

# Controle por agente <!-- #agent-control -->

Permite que um programa neste computador, como um assistente de IA ou um script de teste, jogue o wkbai do mesmo jeito que você: ele move o cursor, clica e pressiona teclas, e o jogo transforma isso em ordens exatamente como faz com as suas. Ele nunca dá ordens ao jogo de outra forma. Desligado por padrão.

Quando o controle por agente está ligado, todos podem ver: “[AGENT]” depois do nome do jogador na sala, uma linha embaixo da sala e outra embaixo da barra superior do jogo com o nome de quem o ligou, uma mensagem no chat quando ele é ligado ou desligado e, na sua própria tela, uma faixa e o cursor desenhado com a etiqueta “AGENT”. O anfitrião pode recusar esses jogadores (veja [Jogadores agentes](../ui/frontend/multiplayer/host.md#agent-players)).

![A página Controle por agente](shot:options-agent)

## Controle por agente <!-- #agent-control -->

O texto da opção é “Controle por agente (um programa neste computador joga por você)”. Ligado: o wkbai espera por um programa neste computador, na porta indicada abaixo. Desligado (o padrão): nada pode se conectar. Vale quando você clica em OK.

Enquanto o programa está no controle, seu mouse e seu teclado são ignorados na janela do jogo, exceto **Ctrl+Alt+F12** ([`agentTakeOver`](help:key/agentTakeOver)), que devolve o controle a você; pressione de novo para entregá-lo outra vez ao programa.

## Porta do agente <!-- #its-port -->

O texto da opção é “Porta do agente (só 127.0.0.1)”: a porta de rede à qual o programa se conecta, de 1024 a 65535. Vazio: 7790. Só programas neste mesmo computador podem se conectar.

## Limite humano: ações por minuto <!-- #human-limit-actions-per-minute -->

O texto da opção é “Limite humano: ações por minuto (vazio: nenhum)”: no máximo esse número de ações por minuto (até 2.000), para que o programa não jogue mais rápido do que uma pessoa conseguiria. Uma ação é pressionar um botão do mouse ou uma tecla (exceto Ctrl, Shift e Alt). Vazio: sem limite.

## Alterar um mapa <!-- #changing-a-map -->

Onde as trapaças funcionam (no editor de mapas, em partidas de um jogador com o modo de trapaça ligado e em execuções de teste), um programa também pode alterar o mapa pelo controle por agente: elevar, rebaixar, aplainar e suavizar o terreno ou criar uma rampa, pintar o terreno, adicionar e remover lagos, colocar, remover e mover objetos, verificar o mapa, mover a câmera, desfazer, refazer e salvar. Cada alteração é um passo de desfazer do [editor de mapas](../ui/editor/index.md#undo-and-redo), e Ctrl+Z também a reverte. Numa partida normal, nada disso funciona.

## Limite humano: tempo de reação <!-- #human-limit-reaction-delay -->

O texto da opção é “Limite humano: tempo de reação em ms (vazio: nenhum)”: cada coisa que o programa pede só começa depois desse número de milissegundos (até 5.000), pois uma pessoa precisa de tempo para reagir. Vazio: sem atraso.

> wkbai: o controle por agente é próprio do wkbai, para testar o jogo e para jogadores de IA que jogam limpo.
