---
title: Teclado
order: 10
translation-of: c5b413e9196b
---

# Teclado <!-- #keyboard -->

Todas as ações de teclado do jogo, agrupadas sob títulos, cada uma com duas teclas. Qualquer uma pode ser alterada, inclusive para combinações com Ctrl, Shift e Alt. O que cada ação faz está descrito na [lista de teclas](help:controls/keys).

![Controles > Teclado](shot:options-keyboard)

## Os grupos <!-- #the-groups -->

- **Câmera:** mover e girar a câmera, saltar para a seleção.
- **Seleção e ordens:** selecionar construções e unidades de um tipo, ordens como parar, patrulhar, seguir e proteger, girar uma construção ao posicioná-la.
- **Grupos de controle:** guardar e selecionar os grupos de 0 a 9.
- **Jogo:** o menu do jogo, Opções, chat, pausa, velocidade do jogo, os objetivos da missão, a tecla para retomar o controle do agente.
- **Janelas e ferramentas:** ocultar a interface, estatísticas, a linha do tempo, tempos de quadro, o editor de mapas.
- **Editor de mapas (F8):** desfazer, refazer, mover e girar objetos no editor.
- **Gravações:** pausa, o registro, mais rápido e mais devagar ao assistir a uma gravação.
- **Teclas de trapaça (só no modo de trapaça):** exibidas em cinza; só funcionam numa escaramuça com [Modo de trapaça](../../ui/frontend/skirmish/weather.md#cheat-mode) ligado.

A roda do mouse rola a lista; “Role para ver mais teclas” aparece quando há mais do que cabe na tela.

## Tecla e Segunda tecla <!-- #key-and-second-key -->

Os dois botões de cada linha: a primeira e a segunda tecla da ação, ou “(nenhum)”. Qualquer uma delas aciona a ação.

## Alterar uma tecla <!-- #changing-a-key -->

Clique no botão de uma tecla: ele passa a mostrar “Pressione uma tecla…”. Pressione a tecla ou, para uma combinação, segure Ctrl, Shift ou Alt e pressione a tecla. **Esc** interrompe a espera e deixa a tecla como estava.

## Limpar <!-- #clear -->

Aparece enquanto o jogo espera por uma tecla: deixa esse espaço sem tecla nenhuma.

## Padrão <!-- #default -->

Devolve à ação as duas teclas originais dela. Fica cinza quando já são as teclas padrão.

## Quando uma tecla já está em uso <!-- #when-a-key-is-already-used -->

Uma tecla que outra ação usa no mesmo momento e lugar tem uma moldura vermelha. Quando você dá uma tecla dessas a uma ação, o jogo pergunta o que fazer:

- **Trocar:** a outra ação recebe a tecla antiga desta.
- **Limpar a outra:** a outra ação perde a tecla.
- **Cancelar:** nada muda.

As teclas só entram em conflito quando as duas ações funcionam ao mesmo tempo: as do editor de mapas e as das gravações podem ser iguais às do jogo, pois funcionam em outros momentos.

## Restaurar todos os padrões <!-- #reset-all-to-defaults -->

Devolve todas as teclas de todas as ações ao padrão, depois de pedir confirmação.

## Dicas <!-- #tips -->

- As mudanças são mantidas quando você clica em OK e desfeitas com Cancelar, como em todas as outras configurações.
- As teclas são salvas no arquivo de configurações, em `keyBindings`.

> wkbai: as teclas do original não podem ser alteradas. Os padrões do wkbai seguem os do original quando ele tem uma tecla para a ação (O para os objetivos da missão, por exemplo), e todas as teclas podem ser alteradas.
