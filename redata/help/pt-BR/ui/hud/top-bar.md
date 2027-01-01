---
title: Barra superior
order: 20
translation-of: 3c82bc8ee07b
---

# Barra superior <!-- #top-bar -->

![A barra superior: sete botões à esquerda, os recursos à direita](shot:hud-top-bar)

A barra ao longo do alto da tela tem duas metades. Os **botões** ficam na ponta esquerda, os **recursos** na ponta direita, e uma faixa de entrelaçados celtas preenche o espaço entre eles em uma tela larga.

## Estatísticas e Linha do tempo <!-- #statistics-and-timeline -->

Dois botões do próprio wkbai ficam à esquerda dos cinco, onde antes havia entrelaçados: a barra dos cinco começa mais à esquerda e os abriga também.

- **Estatísticas** (um gráfico de barras) abre a [janela de estatísticas](chronicle.md#statistics), como **F6**;
- **Linha do tempo** (uma ampulheta) abre a [linha do tempo](chronicle.md#timeline), como **F7**.

Um botão se ilumina sob o mouse e fica **aceso** enquanto a janela dele está aberta. Clique de novo nele (ou pressione a tecla) para fechar a janela. A dica informa a tecla, conforme definida nos [atalhos de teclado](help:controls/keys/rebind).

> wkbai: o original não tinha estatísticas nem linha do tempo durante a partida; no espaço só havia entrelaçados.

## Os cinco botões <!-- #the-five-buttons -->

Os cinco botõezinhos do original, da esquerda para a direita. Um botão fica **cinza** quando não pode ser usado; clicar em um botão cinza não faz nada (o clique também não chega ao campo de batalha). Um botão **pisca** quando há algo novo na janela dele, até você abri-la. Cada dica diz o que o botão faz ou por que está cinza.

### Configurações <!-- #settings -->

Abre o menu do jogo, como **Esc**: voltar ao jogo, salvar, carregar, reiniciar, opções, sair. Com um só jogador, a partida fica em pausa enquanto o menu está aberto. Veja [o menu do jogo](help:ui/frontend/ingame).

### Objetivos da missão <!-- #mission-objectives -->

Abre a [janela de objetivos](text-windows.md#mission-objectives). Só fica aceso nos níveis que têm objetivos (os tutoriais); nos outros, fica cinza. Pisca quando surge um objetivo novo que você ainda não viu. Tecla: **O**.

### Diplomacia global <!-- #global-diplomacy -->

Abre o relatório da situação de cada jogador com cada um dos outros ([Diplomacia global](diplomacy-window.md#global-diplomacy)). Acende assim que você tem uma **taverna**.

### Diplomacia <!-- #diplomacy -->

Abre a [janela Diplomacia](diplomacy-window.md#diplomacy), onde você oferece alianças ou declara guerra. Fica aceso quando **Permitir diplomacia** estava ligado na sala e há pelo menos um outro jogador. Pisca quando alguém lhe faz uma oferta.

### Tributos <!-- #tributes -->

Abre a [janela Tributos](diplomacy-window.md#tributes), para dar comida, madeira e ouro. Exige um **entreposto comercial** e, além disso, a diplomacia permitida ou uma partida com equipes.

## Os recursos <!-- #the-resources -->

### Sua cor <!-- #your-colour -->

Um pequeno estandarte na sua cor de jogador, à esquerda dos números.

### População <!-- #population -->

Dois números, um acima do outro:

- **em cima:** quantas pessoas você tem agora;
- **embaixo:** o seu limite de população (o Limite de população da sala ou o do nível).

Quando o número de cima alcança o de baixo, você não pode treinar mais ninguém até que alguém morra ou o limite aumente.

### Comida, madeira e ouro <!-- #food-wood-and-gold -->

O que você tem em reserva, arredondado para números inteiros. Os camponeses aumentam esses números quando entregam a carga em uma construção que a recebe.

### A barra de comida <!-- #the-food-bar -->

Abaixo do número da comida, uma pequena barra compara o que o seu povo come com o que os seus lavradores podem alimentar:

- **duas cores, marrom e verde:** a parte marrom é o que o seu povo come; a verde, o que as suas fazendas ainda poderiam alimentar além disso;
- **piscando em vermelho:** o seu povo come tanto quanto os lavradores produzem, ou mais. Construa fazendas ou coloque mais camponeses nelas.

O texto sobre ela mostra *consumido / alimentado*, por exemplo “38/60”. Sem nenhuma fazenda, a barra não aparece.

## Linha de velocidade do jogo <!-- #game-speed-line -->

Abaixo da ponta esquerda da barra, uma linha mostra a velocidade:

- **“Velocidade 1x”**, “Velocidade 2x”, “Velocidade 0,5x”: a velocidade definida com **+** e **−** do teclado numérico;
- **“(real: 1,6x)”** depois dela, quando o computador não consegue acompanhar essa velocidade em um mapa movimentado;
- **“Em pausa”** enquanto a partida está parada (**P**).

Em uma gravação, os [controles da gravação](replay-controls.md) tomam o lugar desta linha.

> wkbai: o original tinha três velocidades. O wkbai reduz à metade ou dobra a velocidade a cada toque, sem limite, e mostra a velocidade que alcança de verdade.

## Linha do tempo atmosférico <!-- #weather-line -->

Abaixo da ponta direita da barra, quando o dia e a noite, as estações, o tempo ou as marés estão ligados na partida (próprios do wkbai), uma linha os resume, por exemplo:

“14:20  Inverno (clima rigoroso)  Neve  −4 °C  Congelado  Campos em pousio”

- **a hora do dia,** com dia e noite;
- **a estação** (“Estação seca” e “Estação chuvosa” em um [clima](../../mechanics/climate.md) de monções ou de floresta tropical), com “(clima ameno)” ou “(clima rigoroso)” quando não é normal; **o tempo** e, com os [tipos de neblina](../../mechanics/seasons-weather.md#the-kinds-of-fog) ligados na sala, também uma neblina que cobre alguns lugares (“Céu limpo, neblina matinal”, “neblina marítima”, “nuvens nas colinas”); **a temperatura**;
- **“Cheia +1,2 m”** ou **“Vazante −0,8 m”** quando os rios subiram ou baixaram;
- **“Congelado”** quando a água congelou o bastante para se andar sobre ela;
- **“Campos em pousio”** no inverno;
- **a maré,** em um mapa com mar aberto, por exemplo “Maré enchente, preamar em 1,5 h (sizígia)”: se ela sobe ou desce, as horas de jogo até a próxima preamar ou baixa-mar e “(sizígia)” ou “(quadratura)” perto das maiores e das menores marés ([Marés](../../mechanics/tides.md)).

A linha pode trazer mais algumas notas do mesmo tipo (lavradores abrigados do inverno, por exemplo). Veja o efeito de cada coisa em [Estações e tempo](help:mechanic/seasons-weather).

## Indicador de vento <!-- #wind-gauge -->

No alto à direita, abaixo dos recursos, quando a partida tem o [vento](../frontend/skirmish/wind.md) da sala ligado (próprio do wkbai):

- **o mostrador** gira com a câmera: o alto dele é para onde a câmera olha, e N, E, S e O marcam os lados do mapa (N é o alto do minimapa);
- **a seta** aponta para onde o vento sopra, de onde ele vem até para onde vai. É mais longa quanto mais forte o vento: verde com vento fraco (até uns 5 m/s), amarela até uns 11 m/s e vermelha com vento mais forte;
- **abaixo do mostrador,** de onde ele vem e a velocidade, por exemplo “OSO 7 m/s”, e o nome do vento na escala Beaufort, de “calmaria” a “tempestade”;
- **a dica** informa também a velocidade da rajada que sopra no momento e o que o vento faz no jogo.

A opção [Indicador de vento (direção e força)](help:option/windGauge) o oculta.
