---
title: Menus
order: 20
translation-of: 1fc7ffee463d
---

# Menus <!-- #menus -->

Os menus são tudo o que você vê antes de uma partida começar e quando pressiona Esc durante uma. Eles usam a arte, as fontes e os sons do jogo original, com uma disposição pensada para as telas largas de hoje.

![O menu principal sobre o pôr do sol em movimento](shot:frontend-main)

## As telas <!-- #the-screens -->

| Tela | Para que serve | Página |
|---|---|---|
| Menu principal | O começo de tudo | [Menu principal](main.md) |
| Carregar jogo | Jogos salvos e gravações | [Carregar jogo](load.md) |
| Campanha | Suas campanhas Fazedor de reis | [Campanha](campaign.md) |
| Mapa da campanha | As províncias de uma campanha | [Mapa da campanha](campaign-map.md) |
| Escaramuça | Uma partida contra generais da IA em qualquer mapa | [Sala de escaramuça](skirmish/index.md) |
| Multijogador | Criar, buscar ou entrar em partidas pela rede | [Multijogador](multiplayer/index.md) |
| Tutorial | O tutorial interativo e quatro lições | [Tutoriais](tutorial.md) |
| Opções | Gráficos, controles, som e muito mais | [Opções](../../options/index.md) |
| Mods | Ligar e desligar mods e definir a ordem deles | [Mods](mods.md) |
| Editor de mapas | Abrir um mapa para mudá-lo | [Editor de mapas](map-editor.md) |
| Editor de generais da IA | Criar seus próprios generais da IA | [Editor de generais da IA](general-editor.md) |
| Créditos | As pessoas por trás do jogo e do wkbai | [Créditos](credits.md) |
| Menu do jogo | Pausar, salvar, carregar, reiniciar, sair | [Menu do jogo](ingame-menu.md) |
| Salvar como | Dar nome a um jogo salvo durante a partida | [Salvar como](save.md) |

## Como os menus funcionam <!-- #how-the-menus-work -->

- **Botões:** um clique em um botão aceso o aciona. Um botão cinza ainda não pode ser usado; a página dele diz o que falta (escolher um mapa, digitar um nome e assim por diante).
- **Listas:** um clique seleciona uma linha; um clique duplo equivale ao botão principal da tela (Carregar, Editar, Entrar). A roda do mouse rola a lista. Quando há mais linhas do que cabem, aparece uma barra de rolagem na borda direita: arraste-a ou clique na faixa acima ou abaixo dela.
- **Campos de texto:** clique em um para digitar nele; a barra piscante mostra qual campo recebe o texto. Backspace apaga; Enter confirma nas telas que têm um botão de confirmação. Nos campos de nome, os caracteres que um nome de arquivo não aceita (`\ / : * ? " < > |`) são ignorados.
- **Abas:** a fileira de abas no alto de uma tela alterna entre as páginas dela. Uma aba cinza ainda não está disponível.
- **Esc** volta uma tela (no menu principal, não faz nada). Em Opções, Esc equivale a Cancelar.
- **Tamanho:** os menus são desenhados para uma janela de 1920 x 1080 e acompanham a altura da janela; por isso, têm o mesmo aspecto em qualquer resolução. Janelas largas mostram mais do fundo nas laterais.

## Perguntas e mensagens <!-- #questions-and-messages -->

- **Perguntas:** antes de algo que não dá para desfazer (sair, excluir, substituir, reiniciar), uma caixa de moldura dourada pergunta **Sim** ou **Não**. Esc equivale a Não. Fechar a janela leva à mesma pergunta: no menu principal, com a pergunta de Sair; em uma partida, abrindo o [menu do jogo](ingame-menu.md#exit-to-windows).
- **Mensagens:** um aviso curto, como “Jogo salvo”, aparece perto da borda inferior da tela por alguns segundos e some sozinho.

## O fundo e a música <!-- #the-background-and-music -->

- O céu do pôr do sol e o mapa atrás do exército se movem devagar; no mapa da campanha, o fundo é o mar.
- Sempre que não há música tocando nos menus, começa uma das quatro faixas de abertura do original, escolhida ao acaso. O botão de ligar a música e o volume em [Som](../../options/sound.md) também valem aqui.
- Antes do primeiro menu, o vídeo de introdução do original é exibido, se estiver na pasta do jogo. Esc, Espaço, Enter ou um clique pula o vídeo.

> wkbai: o jogo original não tem as telas Mods, Editor de mapas e Gravações nem a aba Estações e tempo; elas são do próprio wkbai. A tela Opções também é do wkbai, com muito mais configurações que a do original.

## Para criadores de mods <!-- #for-modders -->

Um mod pode acrescentar telas próprias e itens ao menu principal: os scripts na pasta `Lua\FrontEnd` de um mod são executados depois dos menus do jogo e têm acesso a eles pela tabela `UI` (`UI.Screens`, `UI.push`, `MainMenuItems`).
