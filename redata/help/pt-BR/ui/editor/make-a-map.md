---
title: Crie um mapa de escaramuça
order: 5
translation-of: 90d8be1924fd
---

# Crie um mapa de escaramuça <!-- #make-a-skirmish-map -->

Este passo a passo leva você de um mapa vazio a um mapa que dá para jogar contra generais da IA em Escaramuça. Salve com frequência: **Salvar mapa** nunca muda o mapa de que você partiu.

## 1. Escolha um mapa como ponto de partida <!-- #1-choose-a-map-to-start-from -->

O editor não pode adicionar nem remover jogadores, então o seu mapa terá os jogadores do mapa de que você partir. Escolha um com o número de jogadores que você quer.

1. No menu principal, clique em **Editores** e depois em **Editor de mapas**.
2. Escolha um mapa. O número entre parênteses é o de jogadores: “Quatro Picos (2)” tem dois.
3. Clique em **Editar**. O mapa abre em pausa, com a janela **Editor de mapas (F8)** à esquerda.

## 2. Dê um nome ao seu mapa <!-- #2-name-your-map -->

Na parte de baixo da janela, digite um nome em **Nome do mapa**. Comece com o número de jogadores e a palavra inglesa “Player”, por exemplo **2 Player Green Vale**. Assim, Escaramuça dá duas posições iniciais a ele ([por quê](saving.md#name-it-for-skirmish)).

## 3. Limpe o terreno <!-- #3-clear-the-land -->

Você pode construir sobre o mapa como ele está ou começar com um terreno vazio:

- **Mesmo tamanho:** clique em **Novo mapa em branco…** e depois em **Limpar o mapa**. O solo fica plano e nu, e todos os objetos somem, menos os jogadores.
- **Outro tamanho:** clique em **Novo mapa de outro tamanho…**, defina a **Largura** e a **Altura** em quadrados (128 quadrados são 640 m) e clique em **Criar**. O novo mapa abre no editor.

As câmeras iniciais dos jogadores, onde a visão de cada um começa, ficam onde estão. Antes de limpar o mapa, anote onde fica a cidade de cada jogador, para construir as novas cidades nos mesmos lugares (veja [o passo 7](#7-set-up-the-start-positions)).

## 4. Modele o terreno <!-- #4-shape-the-land -->

Clique em **Terreno**.

1. Escolha **Elevar**, ajuste o **Raio (m)** para cerca de 40 e a **Intensidade** para cerca de 20.
2. Segure o botão esquerdo do mouse e passe sobre o solo para erguer colinas. Solte e comece de novo: cada pincelada é um passo que você pode desfazer (**Ctrl+Z**).
3. Use **Abaixar** para fazer vales e as depressões que os lagos vão encher.
4. Use **Suavizar** para arredondar as colinas e **Nivelar** para deixar plano o solo onde ficarão as cidades. Nivelar mantém a altura do ponto onde a pincelada começou.

Deixe cada área inicial ampla e plana: uma cidade precisa de espaço. Faça encostas suaves por onde os exércitos devem passar. Veja [Terreno](terrain.md).

## 5. Adicione água <!-- #5-add-water -->

Clique em **Água** e depois em **Adicionar um lago**.

1. Ajuste a **Profundidade (m)**: 2 ou 3 m formam uma lagoa; mais que isso, um lago fundo.
2. Clique no fundo de uma depressão. A água a enche até essa altura acima do solo naquele ponto.
3. Água demais? Pressione **Ctrl+Z** e clique mais acima ou com menos profundidade. Em solo plano, até 1 m de água se espalha para longe.
4. **Remover um lago** e um clique na água fazem um lago desaparecer.

Para rios que correm, ondas do mar e cachoeiras, veja [Água](water.md).

## 6. Pinte o solo <!-- #6-paint-the-ground -->

Clique em **Texturas**.

1. Escolha um **Grupo** (por exemplo, um de grama) e uma textura da lista.
2. Marque **Giro aleatório** para que os quadrados não formem um padrão repetido.
3. Segure o botão esquerdo do mouse e pinte. **Raio (m)** define o tamanho do pincel.
4. Pinte rocha ou montanha nas encostas íngremes, areia nas margens e um grupo de transição (dois nomes unidos por “-”) ao longo de cada divisa.

O solo de montanha e o de água bloqueiam as unidades terrestres: use-os para criar barreiras e passagens. Veja [Texturas](textures.md).

## 7. Prepare as posições iniciais <!-- #7-set-up-the-start-positions -->

Uma posição inicial é um jogador do tipo **Human Player** (jogador humano) com uma cidade para começar. Cada um precisa de pelo menos um solar e alguns camponeses.

1. Clique em **Objetos** e depois em **Colocar**.
2. **Classe:** Construções. **Jogador:** o primeiro (“1027 Human Player”; os números variam). **Filtro:** digite “manor”. Clique em **Manor** (solar) na lista.
3. Clique no solo onde vai ficar a cidade desse jogador.
4. **Classe:** Personagens. **Filtro:** “peasant”. Clique em **Peasant** (camponês) e depois algumas vezes ao lado do solar: um camponês por clique.
5. Repita com cada Human Player, com as mesmas construções e unidades, para que o começo seja justo.

**As câmeras iniciais:** o editor não pode mover a câmera inicial de um jogador, o lugar onde a visão dele começa. Ela fica onde estava no mapa de que você partiu (em um novo mapa de outro tamanho, ela vai para dentro do mapa se estava fora). Por isso, construa a cidade de cada jogador onde ficava a dele no mapa de que você partiu. Para conferir, use **Salvar e jogar**: a sua visão começa na câmera do primeiro jogador.

Para mover uma construção ou unidade que você colocou, escolha **Selecionar, mover, girar**, clique nela, pressione **G**, mova o mouse e clique. Só dá para selecionar o que é do seu próprio jogador, a menos que você ligue o **Modo desenvolvedor** ([Objetos](objects.md#select-move-turn)).

## 8. Adicione árvores, pedra e ouro <!-- #8-add-trees-stone-and-gold -->

Ainda em **Objetos** e **Colocar**:

1. **Classe:** Fontes de recursos (árvores…).
2. **Filtro:** “tree” para árvores, “stone” para afloramentos de pedra, “gold” para ouro.
3. Clique no solo para cada um. Um bosque são muitas árvores bem próximas.
4. Dê o mesmo a cada posição inicial: um bosque perto e pedra e ouro a uma curta caminhada.

Como dono (**Jogador**), use o mesmo que tinham as árvores no mapa de que você partiu ([Objetos](objects.md#player)).

Atenção: em Escaramuça, a configuração **Recursos aleatórios** (Médio, se você não mudar) troca os afloramentos de pedra e as jazidas de ouro do mapa por novos. Deixe-a em Desligado para jogar com os seus ([aba Configurações](../frontend/skirmish/settings.md#randomise-resource)).

## 9. Configure os jogadores <!-- #9-set-the-players -->

Clique em **Jogadores**. Para cada jogador, defina a **Comida**, os **Materiais** (a madeira), o **Ouro** e a **Pedra** com que ele começa e se ele é **Aliado**, **Neutro** ou **Inimigo** em relação a cada um dos outros. Em uma escaramuça, valem as configurações e as equipes da sala, então os valores padrão servem para a maioria dos mapas. Veja [Jogadores](players.md).

## 10. Verifique e salve <!-- #10-check-and-save -->

1. Clique em **Verificar**. Corrija o que aparecer em laranja: um jogador sem unidades nem construções ou uma posição inicial sem acesso por terra. “Nenhum problema encontrado” quer dizer que está tudo certo.
2. Clique em **Salvar mapa**. A mensagem diz “Arquivo salvo: Maps\2 Player Green Vale.wkbai (em Escaramuça)”.
3. Clique em **Salvar e jogar** para testá-lo na hora.

## 11. Jogue em Escaramuça <!-- #11-play-it-in-skirmish -->

1. Saia da partida e volte ao menu principal.
2. Clique em **Escaramuça**. Com o filtro de jogadores em **Todos**, o seu mapa está no fim da lista de mapas como “2 Player Green Vale”.
3. Escolha-o, configure os jogadores e a partida e clique em **Iniciar**.

Para mudá-lo de novo: menu principal, **Editores**, **Editor de mapas**, o seu mapa, **Editar**. Salve com o mesmo nome para atualizá-lo.

## 12. Compartilhe o mapa <!-- #12-share-it -->

- **Com quem joga o wkbai:** envie a pasta do seu mapa, `2 Player Green Vale.wkbai` ([compartilhar um mapa](saving.md#sharing-a-map)).
- **Com quem joga o original:** use [Exportar para o original](saving.md#export-for-the-original).
