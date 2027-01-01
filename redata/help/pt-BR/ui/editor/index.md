---
title: O editor de mapas
order: 30
translation-of: 9c2cbe50b3c4
---

# O editor de mapas <!-- #the-map-editor -->

O editor de mapas do wkbai muda um mapa enquanto ele está aberto no jogo: as colinas e os vales, o solo, a água, os objetos e os jogadores. Você salva o resultado como um novo mapa seu, que depois pode jogar em Escaramuça.

![A janela do editor de mapas ao lado do mapa, no modo Terreno](shot:editor-terrain)

- **É a sua primeira vez?** [Crie um mapa de escaramuça](make-a-map.md) mostra o caminho do começo ao fim.
- **Cada modo:** [Terreno](terrain.md), [Texturas](textures.md), [Água](water.md), [Objetos](objects.md), [Jogadores](players.md), [Zonas](zones.md), [Scripts](scripts.md) e [Regiões](regions.md).
- **Para guardar o trabalho:** [salvar, testar e compartilhar](saving.md) e, para criadores de mapas, [o formato de mapa do wkbai](map-format.md).

## Abrir e fechar o editor <!-- #opening-and-closing-it -->

1. No menu principal, clique em **Editores** e depois em **Editor de mapas**.
2. Escolha um mapa na [lista de mapas](../frontend/map-editor.md) e clique em **Editar** (ou dê um clique duplo no mapa).

O mapa abre em pausa, com a janela do editor à esquerda. As suas edições mudam o jogo na hora; nada é gravado no disco até você [salvar](saving.md#save-map).

- **F8** ([`mapEditor`](help:key/mapEditor)) esconde a janela do editor e a mostra de novo. O X na barra de título da janela também a esconde.
- F8 só funciona em um mapa aberto dessa forma, para um jogador. Em um jogo normal, em uma escaramuça, no multijogador ou em uma gravação, a tecla não faz nada.
- Para sair, use o menu do jogo (Esc), como em qualquer partida. O que você não salvou se perde.

Enquanto o editor está ligado:

- **Sem névoa de guerra:** você vê o mapa inteiro.
- **Sem Estender o mapa:** as terras além da borda do mapa não são desenhadas, então você vê onde o mapa realmente termina.
- **As ferramentas de desenvolvedor funcionam:** a [janela do servidor (Ctrl+F1), o depurador (F2) e o painel do ambiente (F9)](../../controls/developer-tools.md), como no modo de trapaça.

## A janela do editor de mapas <!-- #the-map-editor-window -->

A janela se chama **Editor de mapas (F8)**. Você pode movê-la e mudar o tamanho dela. De cima para baixo:

1. **Os modos:** uma fileira de botões para escolher em que você trabalha (veja abaixo).
2. **O painel do modo:** as ferramentas e configurações dele. Cada modo tem a sua própria página.
3. **A parte comum:** [o sol e a latitude](latitude.md), [o clima](climate.md), [as marés](tides.md), o nome do mapa, desfazer e refazer, salvar e os botões que valem para o mapa inteiro. Veja [Nome do mapa](#map-name), [Desfazer e refazer](#undo-and-redo) e [como salvar](saving.md).
4. **Mensagens:** o que a última ação fez e os resultados de **Verificar** (veja abaixo).

## Os modos <!-- #the-modes -->

| Modo | Em que você trabalha | Página |
|---|---|---|
| **Terreno** | As alturas: elevar, abaixar, suavizar e nivelar o solo | [Terreno](terrain.md) |
| **Texturas** | As imagens do solo, quadrado por quadrado (grama, rocha, areia, neve…) | [Texturas](textures.md) |
| **Água** | Lagos e mares, e a aparência e o movimento da água | [Água](water.md) |
| **Objetos** | Construções, unidades, árvores, afloramentos, adereços e marcadores: colocar, mover, girar, remover, editar | [Objetos](objects.md) |
| **Jogadores** | Os recursos iniciais e a diplomacia de cada jogador | [Jogadores](players.md) |
| **Zonas** | Áreas de quadrados que os scripts de uma missão podem consultar | [Zonas](zones.md) |
| **Scripts** | O arquivo do conjunto de regras do nível e os aliases | [Scripts](scripts.md) |
| **Regiões** | As áreas com nome que a linha do tempo (F7) usa | [Regiões](regions.md) |

## Mouse e teclas <!-- #mouse-and-keys -->

A câmera se move como no jogo: veja [a câmera](../../controls/camera.md).

| O quê | Como | Onde |
|---|---|---|
| Usar um pincel (pintar alturas, texturas, superfície da água, zonas, regiões) | Segure o botão esquerdo do mouse sobre o solo e mova | Terreno, Texturas, Água (Superfície), Zonas, Regiões |
| Colocar um lago, um objeto, um ponto de um curso d’água, a ponta de uma cachoeira | Clique no solo com o botão esquerdo | Água, Objetos |
| Apagar o último ponto do curso d’água; remover a cachoeira mais próxima | Clique com o botão direito | Água |
| Selecionar | Clique ou arraste um retângulo, como no jogo | Objetos (Selecionar, mover, girar), Scripts |
| Mover a seleção | **G**; depois, botão esquerdo para soltar, botão direito para devolver ao lugar | Objetos |
| Girar a seleção em 15° | **R**; **Shift+R** gira no sentido contrário | Objetos |
| Remover a seleção | **Delete** | Qualquer modo |
| Desfazer | **Ctrl+Z** | Qualquer modo |
| Refazer | **Ctrl+Y** ou **Ctrl+Shift+Z** | Qualquer modo |
| Mostrar ou esconder o editor | **F8** | Qualquer modo |

Enquanto o mouse está sobre a janela do editor, os cliques e os pincéis não chegam ao mapa. As teclas não agem enquanto você digita em um campo de texto. Você pode trocar essas teclas: veja [a lista de teclas](../../controls/keys.md#map-editor-f8) e [como trocar as teclas](../../controls/keys.md#changing-the-keys).

## Nome do mapa <!-- #map-name -->

**Nome do mapa** é o nome com que o seu mapa é salvo (no início, “My map”). É também o nome dele na lista do [Editor de mapas](../frontend/map-editor.md) e em Escaramuça.

- Um nome não pode conter `\ / : * ? " < > |`.
- Um nome no formato **“4 Player Green Vale”** dá ao seu mapa quatro posições iniciais na sala. Veja [Um nome para Escaramuça](saving.md#name-it-for-skirmish).

## Desfazer e refazer <!-- #undo-and-redo -->

**Desfazer (Ctrl+Z)** desfaz a sua última mudança, **Refazer (Ctrl+Y)** a faz de novo. Ao lado deles, “3 / 1 passos” conta os passos que você pode desfazer e refazer.

- **O que é guardado:** os últimos 30 passos em cada sentido. Uma nova mudança depois de desfazer apaga os passos a refazer.
- **O que é um passo:** uma pincelada (do momento em que você aperta o botão até soltá-lo), um lago adicionado ou removido, objetos colocados, removidos, movidos ou girados, uma mudança no nome, no dono ou nos atributos de um objeto, uma mudança em um alias, no projeto da água ou em uma região.
- **O que não é desfeito:** os recursos e a diplomacia do modo Jogadores e as mudanças nas zonas. [Novo mapa em branco](saving.md#new-blank-map) e [Novo mapa de outro tamanho](saving.md#new-map-of-another-size) apagam todos os passos.
- **Um objeto removido e trazido de volta ao desfazer** retorna com o tipo, o dono, o lugar e a direção, mas sem os atributos e as ordens.

## Mensagens <!-- #messages -->

Abaixo dos botões, o editor diz o que a última ação fez: “Lago adicionado”, “Colocado: Manor”, “Arquivo salvo: Maps\My map.wkbai (em Escaramuça)”, ou o que deu errado (“Nome inválido”, “Primeiro selecione objetos”). Os resultados de **Verificar** aparecem acima, em laranja. Veja [Verificar](saving.md#check).

## Limites <!-- #limits -->

- **Só para um jogador,** em um mapa aberto pela lista do Editor de mapas.
- **Jogadores:** não dá para adicionar nem remover jogadores. Um mapa mantém os jogadores do mapa de que você partiu. Escolha um mapa com o número de jogadores que você quer.
- **Câmeras iniciais:** não dá para mover a câmera inicial de um jogador (onde a visão dele começa). Veja [posições iniciais](make-a-map.md#7-set-up-the-start-positions).
- **Tamanho:** de 16 a 1024 quadrados por lado, cada quadrado com 5 m ([Novo mapa de outro tamanho](saving.md#new-map-of-another-size)).
- **Lagos:** até 1024; o jogo original vê os 63 primeiros.
- **Alturas:** 256 degraus inteiros; alturas mais finas só no wkbai ([Alturas finas](terrain.md#fine-heights)).
- **Fora do editor:** as ordens de uma unidade e os gatilhos de uma missão. Os gatilhos são escritos no arquivo do conjunto de regras do nível ([Scripts](scripts.md)).

> wkbai: o jogo original não tem editor de mapas dentro do jogo. Os mapas do editor do wkbai são gravados nos formatos de arquivo do original, e [Exportar para o original](saving.md#export-for-the-original) os empacota para que o original possa carregá-los.
