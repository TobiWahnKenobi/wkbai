---
title: Jogos salvos e gravações
order: 220
translation-of: 5dcc459c965d
---

# Jogos salvos e gravações <!-- #saves-and-replays -->

## Salvar <!-- #saving -->

- **Salvar jogo** e **Salvar como** ficam no menu do jogo (Esc). Os jogos salvos vão para a sua pasta pessoal (`saved\Save_Games` em `%APPDATA%\wkbai`), nunca para a pasta do jogo.
- Um jogo salvo guarda a partida inteira: cada unidade e construção com suas ordens (as patrulhas com seus pontos e o próximo deles, o alvo do ponto de encontro de uma construção com o lugar em que foi visto pela última vez), as reservas e pesquisas dos jogadores, as relações, as ofertas e o estado da IA. Também guarda os marcadores de objetivos no minimapa e, para um jogador que um general da IA assumiu, o tipo de jogador que ele era antes, para que uma pessoa que retome o lugar jogue com ele como antes. Uma partida carregada continua como estava: uma formação que está se formando ou marchando segue com cada membro no seu lugar e no seu ritmo; uma unidade que espera o fim de uma ação que não pode ser interrompida (um lança-foguetes sendo atrelado, a subida por uma torre de cerco, o pavio de uma carroça explosiva) ainda recebe a próxima ordem; um ataque a um inimigo inalcançável ainda é abandonado; unidades ociosas ainda acionam os scripts que esperam por elas, quem treina ainda se afasta do boneco, um trabalhador na árvore ou no campo continua exatamente como teria continuado, uma unidade mantém seu tamanho (e suas flechas partem da mesma altura), uma flecha ou um tiro no ar segue voando, e um exército da IA que desistiu de perseguir um inimigo em fuga ainda o deixa em paz pelo resto dos seus 30 segundos; também são guardados os valores que os scripts do jogo mantêm para cada jogador em relação aos outros. A [visão noturna](day-night.md#night-sight) continua tão curta quanto estava, e uma [revelação breve](fog-of-war.md#brief-reveals) termina quando teria terminado; um general da IA mantém seu caráter e suas configurações. Salvar de novo uma partida carregada grava o mesmo arquivo. O wkbai guarda seus próprios dados extras ao lado do jogo salvo: as configurações da IA, o tempo e a estação, os disfarces, o histórico das unidades e a linha do tempo. Com gelo, marés ou correnteza dos rios, uma partida carregada já os tem desde o primeiro momento, assim como um convidado que entra ou volta a entrar numa partida em andamento.
- **Carregar** (no menu principal ou no menu do jogo) leva a câmera de cada pessoa de volta à sua posição inicial.
- **Excluir:** na tela Carregar jogo, você pode excluir os seus jogos salvos; os do próprio jogo não podem ser excluídos.
- **Multijogador:** só o anfitrião salva, e também cada convidado quando o anfitrião sai de uma partida em andamento ([multijogador](multiplayer.md#the-host)). Um jogo salvo guarda os generais da IA com que foi jogado.

O wkbai grava os jogos salvos no formato de texto do original e lê os do original.

## O que um jogo salvo não guarda <!-- #not-kept-by-a-save -->

- O plano que a IA está executando recomeça depois de carregar (suas cidades, seus exércitos e suas ordens permanecem).
- Janelas de texto do jogo abertas no momento de salvar não voltam.
- Unidades e construções que o conjunto de regras não tem (um jogo salvo de um mapa ou mod feito para outro conjunto) são deixadas de fora, com tudo o que houver dentro delas; o resto da partida é carregado.
- Um jogo salvo danificado (uma linha que falta, um número fora do intervalo) ainda é carregado, sem o que não pode ser lido. Se ele foi cortado a ponto de perder o conjunto de regras ou o nível, não dá para jogar: o wkbai diz “O jogo salvo … está danificado ou não é um jogo salvo” e fecha.

## Gravações <!-- #recordings -->

> **wkbai.** Gravar e rever partidas são recursos do próprio wkbai.

- Ligue **Gravar partida** nas configurações da sala. O anfitrião de uma partida multijogador também grava e, numa partida em lockstep, todos os convidados também. Um convidado pode ainda gravar por conta própria as partidas em que entra ([a opção](../options/online.md#record-the-multiplayer-games-i-join-lockstep)).
- Uma gravação não é um filme: ela guarda o início e cada ordem dada, para que a partida possa ser jogada de novo exatamente como foi. Uma partida de 25 minutos sem ordens de pessoas ocupa poucos bytes; com as suas, um pouco mais.
- Como a partida é jogada de novo, uma gravação de outra versão do wkbai pode seguir um rumo diferente da partida original. Isso vale para gravações da 0.9.2 ou anteriores com jogadores da IA ou disparos: a IA agora joga de outro jeito, e os projéteis acertam as unidades com muito mais frequência.
- As gravações ficam em `saved\Recordings`, uma pasta por partida.
- Se não for possível continuar uma gravação (por exemplo, com o disco cheio), ela termina na última parte gravada por inteiro, e a partida continua; o [registro](../troubleshooting.md#the-log) avisa. A gravação então vai até esse ponto. Uma gravação que nem consegue começar não deixa nada na lista.

## Assistir a uma gravação <!-- #watching-a-replay -->

Abra **Carregar jogo → Gravações** ([controles da gravação](../ui/hud/replay-controls.md)). A lista mostra o nome, o mapa, a data e a duração de cada gravação; com *Renomear*, você dá a ela o nome que quiser.

- Você assiste como o jogador gravado, **sem névoa de guerra**, e não pode dar ordens.
- **Controles:** pausar e continuar (P), velocidades de 0,5× a 16× (+ e − do teclado numérico) e um salto para a frente. Uma gravação não volta atrás.
- **A barra de progresso** marca as batalhas da partida (em vermelho) e os novos povoados (em branco); clique em uma marca para saltar até ela.
- **Avisos** no alto da tela: batalhas e cercos, construções concluídas, destruídas ou capturadas, jogadores derrotados e unidades treinadas, com marcadores no minimapa. **L** abre a lista de todos eles; clique num item para mover a câmera.
- Uma gravação danificada roda sem o que não pode ser lido (uma ordem para uma unidade que não existe é deixada de fora). Uma que não pode ser lida de jeito nenhum é recusada com uma mensagem “Erro:”, e o wkbai fecha.

![Uma gravação com seus controles, a barra de progresso e o aviso de uma batalha](shot:mech-replay-viewer)
