---
title: Água
order: 30
translation-of: dc06514a59af
---

# Água <!-- #water -->

O modo **Água** põe água no mapa e diz que tipo de água ela é. As duas primeiras ferramentas criam a própria água: lagos e mares. As outras três só mudam a aparência e o movimento dela: rios que correm, as ondas dos mares e cachoeiras.

![O modo Água, com um curso d’água e duas regiões marítimas desenhados sobre o mapa](shot:editor-water)

## Como a água funciona <!-- #how-water-works -->

A água de um mapa vem de **pontos de lago**. De cada ponto, a água se espalha por todos os quadrados em volta que ficam abaixo do nível dela, enquanto o solo continuar mais baixo. Por isso:

- **Faça primeiro a depressão.** Abaixe o solo no modo [Terreno](terrain.md) e depois adicione um lago na depressão. Em solo plano, até 1 m de água inunda uma grande área.
- **Um mar** é um ponto de lago ao nível do mar, em solo baixo aberto para a borda do mapa.
- **A água acompanha o solo.** Depois de cada pincelada de altura, os lagos se enchem de novo. Cave um canal a partir de um lago e a água entra nele, desde que o canal fique abaixo da água.
- **A água bloqueia as unidades terrestres.** Elas dão a volta; só navios navegam nela ([navios](../../mechanics/naval.md)).

## Adicionar um lago <!-- #add-a-lake -->

Clique no solo: um ponto de lago vai para ali, com o nível da água na altura do solo no lugar do clique mais a **Profundidade**. A água enche tudo o que é mais baixo em volta.

## Profundidade (m) <!-- #depth-m -->

A que altura a água fica acima do solo onde você clicou: de 0,5 a 30 metros (3 no início). Abaixo da ferramenta, o editor conta os lagos do mapa.

## Remover um lago <!-- #remove-a-lake -->

Clique na água: o lago que a criou some e a água escoa. Onde dois lagos do mesmo nível se encontram, um segundo clique remove o outro. Um clique em solo seco diz “Não há água aqui”.

## Superfície <!-- #surface -->

Um pincel que diz o que é a água sob ele. Segure o botão esquerdo e pinte; ele só muda quadrados de água, nunca a terra.

- **Automático:** o wkbai decide pela forma da água, como faz em mapas sem projeto de água.
- **Rio:** água corrente, com aparência de rio.
- **Lago:** água calma, com ondas pequenas.
- **Mar:** as ondas de uma região marítima. Escolha a região em **Região marítima** (veja [Regiões marítimas](#sea-regions-wind)).
- **Raio (m):** o tamanho do pincel, de 2,5 a 100 metros.

Os quadrados pintados aparecem coloridos sobre o mapa: rios em azul-claro, lagos em verde, mares na cor da sua região.

## Cursos d’água <!-- #waterways -->

Um curso d’água é o trajeto de um rio, da nascente à foz. A água dentro da largura dele corre ao longo do trajeto.

1. Clique em **Novo curso d’água**.
2. Clique no solo na nascente do rio e depois em pontos ao longo do trajeto, terminando na foz. Cada clique adiciona um ponto.
3. Um clique com o botão direito apaga o último ponto.
4. Defina a **Largura (m)** (de 2,5 a 100).

A lista mostra os cursos d’água do mapa e os pontos deles. Clique em um para adicionar pontos, mudar a largura ou removê-lo com **Excluir curso d’água**. Sobre o mapa, os cursos d’água são desenhados como linhas com setas que mostram a corrente; o escolhido fica branco.

Um curso d’água só conduz a água que já existe. Para criar o próprio rio, cave o leito abaixo do nível de um lago ou pinte texturas de rio.

## A velocidade dos cursos d’água <!-- #waterway-speeds -->

Com a [correnteza dos rios](../../mechanics/water-and-currents.md) ligada, a corrente de um rio empurra e fere as unidades que estão nele. Sem uma velocidade própria, a água de um curso d’água corre na velocidade que o wkbai calcula pelo terreno. Um criador de mapas pode dar a um curso d’água uma velocidade em metros por segundo: abaixo de 0,5 m/s conta como lenta, abaixo de 1,2 m/s como normal, acima disso como rápida. Um curso d’água também pode ter uma velocidade para cada um dos seus pontos (`speeds`), para um rio preguiçoso na planície que corre rápido por um desfiladeiro; um 0 ali usa a velocidade do próprio curso d’água. A chuva e as enchentes o aceleram, como a qualquer rio.

A velocidade também se vê: as ondulações e a espuma se movem tão rápido quanto o rio corre e, a partir de 2 m/s, a água é desenhada encrespada e revolta, como em corredeiras. Um curso d’água sem velocidade tem a aparência de antes.

O editor ainda não tem um campo para isso. Defina a velocidade no `water.json` da pasta do mapa ([o formato de mapa do wkbai](map-format.md#whats-in-a-map-folder)): `"speed": 1.5` ao lado de `"points"` e `"width"` do curso d’água, ou `"speeds": [0.5, 0.5, 3.5, 1.8]`, uma para cada ponto. O **Salvar mapa** do editor a mantém.

## Cachoeiras <!-- #waterfalls -->

1. Clique em uma ponta da beirada por onde a água cai e depois na outra. A beirada segue as bordas dos quadrados ao longo dessa linha.
2. A água cai para o lado mais baixo: vem da água que houver acima, ou de uma nascente se não houver, e vai para a água abaixo ou para o solo ao pé da encosta.
3. Um clique com o botão direito perto de uma cachoeira a remove.

As cachoeiras colocadas são desenhadas como linhas laranja sobre o mapa.

**Também as cachoeiras encontradas no mapa:** ligado no início. O wkbai encontra cachoeiras sozinho, onde há uma lagoa atrás de uma crista baixa na beira de um penhasco e o solo cai de forma íngreme até a água abaixo. Desligue para ficar só com as que você colocou.

Você só vê cachoeiras com a configuração gráfica [Cachoeiras](help:option/waterfalls) acima de Desligado.

## Regiões marítimas (vento) <!-- #sea-regions-wind -->

Cada região marítima tem o seu próprio vento e, com ele, as suas próprias ondas. Um mapa pode ter até 8. Cada linha mostra:

- **a cor,** usada sobre o mapa para o mar pintado dela;
- **o nome;**
- **o vento:** para onde correm as ondas, em graus (0 vai para o leste, 90 para o sul). Uma seta sobre o mar dela mostra a direção;
- **as ondas:** a altura delas, de x0 (calmo) a x3;
- **x:** remove a região. O mar dela volta para a primeira região. A primeira região não pode ser removida.

**Adicionar uma região** cria uma e a seleciona para o pincel **Superfície**. Pinte o mar de uma região com **Superfície** e **Mar**. Onde duas regiões se encontram, as ondas se misturam. A primeira região também dá o vento dos mares deixados no automático e dos lagos.

Em uma partida com o [vento](../frontend/skirmish/wind.md) da sala ligado, as ondas correm com o vento do jogo, e a força dele e a extensão de água aberta a barlavento determinam a altura e o comprimento delas; as regiões ainda separam a distância que o vento percorre sobre água aberta, e cada uma tem a sua própria [maré](tides.md).

## Salvar projeto da água <!-- #save-water-design -->

Grava o projeto (a superfície, os cursos d’água, as cachoeiras e as regiões marítimas) do mapa aberto no momento, como `Maps\<map>\<map>.water` na sua pasta de usuário (mostrada abaixo do botão). Funciona também com os mapas do próprio jogo, sem mudá-los. **Salvar mapa** também grava o projeto, com o novo nome do seu mapa ([como salvar](saving.md#save-map)).

## Limpar projeto <!-- #clear-design -->

Remove o projeto inteiro: superfície, cursos d’água, cachoeiras e regiões. Os lagos ficam. Salve em seguida para remover também o arquivo. Desfazer traz o projeto de volta.

## As estações mudam a água <!-- #seasons-change-the-water -->

Com as estações ligadas, a água que você projeta vive ao longo do ano: as enchentes engrossam rios e cachoeiras, as secas os esvaziam, e o inverno os congela, e então as unidades podem andar sobre o gelo. Em uma seca, um rio encolhe até virar um fio de um ou dois metros de largura no meio do leito, e um rio largo, até cerca de um terço da largura; o fio de um riacho inclinado segue sem interrupção até a beirada da queda ou até o lago em que deságua. A cachoeira dele, em um período seco, se reduz a alguns filetes tênues; em uma seca forte, só o fio de água escorre pela rocha. A foz dos rios perto do mar continua cheia. Veja [estações e tempo](../../mechanics/seasons-weather.md).

> wkbai: o jogo original não tem projetos de água, cachoeiras nem regiões marítimas. Ele lê os lagos de um mapa, mas só os 63 primeiros.
