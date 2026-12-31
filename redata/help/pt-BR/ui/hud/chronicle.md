---
title: Estatísticas e linha do tempo
order: 90
translation-of: 36dc19d6b508
---

# Estatísticas e linha do tempo <!-- #statistics-and-timeline -->

Duas janelas do próprio wkbai acompanham a partida enquanto ela acontece. Abra e feche cada uma com **F6** e **F7** ou com os [botões Estatísticas e Linha do tempo](top-bar.md#statistics-and-timeline) da barra superior. Você pode movê-las e mudar o tamanho delas.

## Estatísticas <!-- #statistics -->

![A janela de estatísticas com o gráfico do ouro](shot:hud-statistics)

**F6.** Uma tabela com os números mais recentes, uma linha por jogador:

| Coluna | O que mostra |
|---|---|
| Comida, Materiais, Ouro | O que tem em reserva |
| Camponeses, Soldados, Construções | Quantos tem |
| Unid. perdidas, Constr. perdidas | Desde o começo (mortas, destruídas ou tomadas) |

Os números são registrados a cada 10 segundos de jogo.

### O gráfico <!-- #the-graph -->

Abaixo da tabela, escolha um valor em **Gráfico** (Comida, Materiais, Ouro, Camponeses, Soldados ou Construções). A linha de cada jogador é traçada na cor dele ao longo da partida até agora. O valor mais alto fica no alto à esquerda; o tempo de jogo, embaixo à direita.

**Quem aparece:** você e seus aliados. Depois que você vence ou é derrotado (e continua assistindo), e em uma gravação, todos os jogadores.

## Linha do tempo <!-- #timeline -->

![A linha do tempo contada como crônica](shot:hud-timeline)

**F7.** Os acontecimentos da partida: batalhas, cercos, incursões, aldeias fundadas e destruídas. Cada um leva o nome da região em que ocorreu (“Batalha de Ergor”, “Cerco de Karak Ungor”, “Incursão em Fenmoor”). O wkbai dá nomes próprios às regiões de cada mapa.

Durante a partida, você só vê os acontecimentos que presenciou (com a névoa de guerra ligada): os que estavam à vista ou tiveram a participação das suas unidades. Em uma gravação, e depois do fim da partida, todos.

**No seu idioma:** as duas visões, a exportação e os anúncios são contados no [idioma](help:option/language) que você escolheu, e a linha do tempo aberta muda com ele na hora. Os nomes das regiões não mudam. Se a crônica de um idioma não está completa, ela aparece em inglês.

Há duas visões, que você alterna no alto da janela (a escolha fica guardada; opção [Linha do tempo (F7) contada como crônica](help:option/timelineChronicle)):

### Visão Crônica <!-- #chronicle-view -->

O relato de um historiador, do mais antigo ao mais recente, como um diário. Cada registro tem a data, o título e um parágrafo com os jogadores nas suas cores. A janela acompanha o registro mais novo enquanto você está lendo no fim dela.

### Visão Estatísticas <!-- #statistics-view -->

Só os números, do mais recente ao mais antigo: a hora, o acontecimento e, para cada lado, quantos lutaram e o que perdeu, por tipo (“Santa Jane: 23 em combate, perdas: 7 (4 lanceiros, 3 arqueiros)”). Abaixo, quando for o caso: **Mais abates**, **Quem destruiu**, **Presentes** (os heróis que estavam lá) e **Mortos** (os heróis que morreram lá).

### Clicar <!-- #clicking -->

- **No título de um registro:** a câmera mostra o lugar.
- **No nome de uma unidade** (um link): se for sua e ainda estiver viva, ela é selecionada e a câmera a mostra; se for de outro jogador, a câmera a mostra quando você pode vê-la; do contrário, a câmera vai até onde o fato ocorreu.

### Exportar <!-- #export -->

**Exportar…**, à direita do seletor de visões, salva a linha do tempo em um arquivo, para guardar ou compartilhar:

- **Markdown (.md):** texto simples com marcas leves (nomes em negrito, unidades em itálico), para fóruns, wikis e anotações;
- **Página da web (.html):** abre em qualquer navegador, com os jogadores nas suas cores em uma página escura.

O arquivo contém o que a janela mostra (os acontecimentos que você viu ou, em uma gravação e depois da partida, todos) e reúne as duas visões: a data, o título e o parágrafo de cada acontecimento e, depois, os números. Ele vai para a pasta **chronicles** da [pasta do próprio wkbai](../../files.md#your-own-folder) (`%APPDATA%\wkbai\chronicles`), com a data e a hora no nome (“Chronicle 2026-11-24 21-05-12.html”). A linha abaixo do seletor passa então a mostrar o nome dele: **Abrir** mostra o arquivo; **Pasta**, a pasta; **x** oculta a linha.

## Anúncios <!-- #announcements -->

Quando surge ou tomba um herói do seu lado (ou do lado de um aliado), uma linha com o nome dele entra deslizando no alto da tela e some depois de 6 segundos. Em uma gravação, todos os acontecimentos são anunciados assim: veja [Controles da gravação](replay-controls.md#events).
