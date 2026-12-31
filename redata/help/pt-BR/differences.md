---
title: O wkbai e o jogo original
order: 5
translation-of: bca05b8546e3
---

# O wkbai e o jogo original <!-- #wkbai-and-the-original-game -->

O wkbai roda *Warrior Kings: Battles* com um novo motor. O jogo em si, com seus mapas, unidades, construções e regras, vem da sua cópia. Esta página resume o que continua igual, o que o wkbai acrescenta e onde ele ainda é diferente. Cada ponto tem um link para a página do assunto; nas páginas, uma nota “wkbai” marca o que é do próprio wkbai.

## O que continua igual <!-- #what-stays-the-same -->

- **As regras.** O wkbai executa os scripts do próprio jogo (o conjunto de regras): custos, pontos de vida, dano, pesquisas, alinhamento, os scripts Fazedor de reis dos generais da IA e as condições de vitória. Algumas correções ficam como patches ao lado do conjunto de regras ([mods](mechanics/mods.md#what-a-mod-can-change)).
- **Os modos de jogo:** escaramuça nos modos Padrão e Valhalla, Peça do rei, a [campanha](mechanics/campaign.md) Fazedor de reis, os [tutoriais](ui/frontend/tutorial.md) e o multijogador.
- **A interface:** a disposição, os menus, os botões, os cursores e as janelas do original ([a tela do jogo](ui/hud/index.md)).
- **As teclas do original,** como padrão ([teclas](controls/keys.md)).
- **Os jogos salvos** são gravados no formato do original, e os do original podem ser carregados ([jogos salvos e gravações](mechanics/saves-and-replays.md)).
- **Os mods** feitos para o original, como o WKB Plus, são carregados como no original ([a tela Mods](ui/frontend/mods.md)).
- **Com os extras do wkbai desligados** (sem estações, sem dia e noite, com as configurações gráficas do original), uma partida é como no original.

## O que o wkbai acrescenta <!-- #what-wkbai-adds -->

**Gráficos**

- Direct3D 12 ou Vulkan, janela de qualquer tamanho, telas de alta resolução ([Sistema](options/system.md)).
- Visão que alcança o mapa inteiro, terra além da borda do mapa, água nova, rios que correm e cachoeiras, penhascos retos na diagonal da malha nos mapas do próprio wkbai ([penhascos na diagonal](ui/editor/map-format.md#cliffs-across-the-diagonal)), nuvens, grama, sombras, luz do fogo e do céu, ray tracing, antisserrilhado e upscaling ([gráficos](options/graphics/index.md)).

**O mundo**

- [Dia e noite](mechanics/day-night.md) e [estações e tempo](mechanics/seasons-weather.md): neve, chuva, enchentes, rios congelados, raios e incêndios florestais; camponeses que dormem à noite e passam o inverno em casa ([camponeses à noite e no inverno](mechanics/peasant-lodging.md)); chuva que apaga construções em chamas; se você quiser, [neblinas que ficam só nos vales, nas costas ou no alto das colinas](mechanics/seasons-weather.md#the-kinds-of-fog); [correnteza dos rios](mechanics/water-and-currents.md) que arrasta as unidades e as faz nadar. Tudo isso fica desligado até você ligar na sala. Com as estações, cada mapa tem um [clima](mechanics/climate.md) conforme a latitude e o terreno: do oceânico ao subártico, deserto, monções, a cheia anual de um oásis fluvial.
- Um [vento](ui/frontend/skirmish/wind.md) que move nuvens, chuva, fumaça, ondas, árvores e grama, levanta as ondas do mar, atiça incêndios florestais, esfria as unidades e acelera ou atrasa os barcos. No início está ligado; a aba dele na sala o desliga.
- [Marés](mechanics/tides.md) no mar aberto: baixios que ficam livres na baixa-mar, unidades isoladas pela água que sobe, barcos encalhados. Ligadas no início, na mesma aba.
- A névoa de guerra lembra das árvores como você as viu pela última vez ([névoa de guerra](mechanics/fog-of-war.md#trees)).

**Jogo**

- Todas as teclas podem ser mudadas, e cada ação tem duas teclas ([Teclado](options/controls/keyboard.md)).
- Partidas maiores: até 10.000 pessoas por jogador ([Limite de população](ui/frontend/skirmish/settings.md#population-limit)) e uma busca de caminhos rápida, que mantém fluidas as partidas de oito jogadores.
- Qualquer velocidade de jogo: cada toque a reduz à metade ou a dobra ([barra superior](ui/hud/top-bar.md)).
- [Histórico das unidades e heróis](mechanics/unit-history.md), [estatísticas e linha do tempo](ui/hud/chronicle.md), barras de vida das construções e nomes dos heróis.
- [Gravações](ui/hud/replay-controls.md) de partidas inteiras, para assistir de novo com uma barra de progresso das batalhas.

**Adversários**

- Novas escolhas para os generais da IA: IA agressiva, a IA ministerial e IAs em Lua ([adversários da IA](mechanics/ai-opponents.md)).
- [Controle por agente](options/agent-control.md): um programa no seu computador pode jogar no seu lugar, à vista de todos.

**Menus e ferramentas**

- Uma [tela Mods](ui/frontend/mods.md) com a ordem de carregamento que você quiser, um [Editor de mapas](ui/frontend/map-editor.md), o [Editor de generais da IA](ui/frontend/general-editor.md) e esta ajuda.
- [Um formato de mapa próprio](ui/editor/map-format.md): pastas de mapa que preservam as edições manuais do autor, qualquer número de lagos e velocidades de rio, com ferramentas para importar os mapas do original, listar o que pode ficar num mapa e descrever um mapa, e um servidor para assistentes de IA que criam mapas.
- [Muito mais opções](options/index.md).
- Multijogador com jogo em rede próprio, lista de partidas locais, senhas, espectadores, entrada em partidas em andamento e uma IA que assume o lugar de quem sai ([Multijogador](mechanics/multiplayer.md)).

## O que ainda não é como no original <!-- #not-yet-as-in-the-original -->

O wkbai ainda está em desenvolvimento. Nesta versão:

- **Jogo online:** o serviço GameSpy do original não existe mais. O wkbai tem o próprio jogo em rede e não joga com o jogo original ([Multijogador](mechanics/multiplayer.md)).
- **Códigos de trapaça:** os códigos do original digitados no bate-papo não existem. Em vez deles, o wkbai tem um modo de trapaça na sala da escaramuça ([Modo de trapaça](ui/frontend/skirmish/weather.md#cheat-mode)).
- **As campanhas** ficam em arquivos do próprio wkbai: os perfis de campanha do original não podem ser carregados ([Campanha](ui/frontend/campaign.md)).
- **Movimento:** todas as unidades terrestres seguem as mesmas regras de terreno ([movimento e terreno](mechanics/movement.md)).
- **Vozes:** as unidades não respondem com a voz quando são selecionadas ([seleção](controls/selection.md)).
- **Disfarces:** a dica de uma unidade disfarçada diz o que ela é de verdade ([disfarces e espiões](mechanics/disguises-and-spies.md)).
- **Jogos salvos:** o plano que a IA está executando recomeça depois de carregar ([jogos salvos e gravações](mechanics/saves-and-replays.md#not-kept-by-a-save)).
- **Padrões da sala:** Sem névoa de guerra está desligado no início ([aba Configurações](ui/frontend/skirmish/settings.md)).
