---
title: Ferramentas de desenvolvedor e de trapaça
order: 90
translation-of: dbccd16ab578
---

# Ferramentas de desenvolvedor e de trapaça <!-- #developer-and-cheat-tools -->

Estas janelas são para criadores de mods, testadores e curiosos. Elas mostram o estado do jogo inteiro e podem mudá-lo; por isso, são **teclas de trapaça**: só funcionam

- em partidas de **um jogador**,
- fora de gravações,
- com o **modo de trapaça** ligado nas configurações da escaramuça ou em um nível aberto para edição.

Em outros casos, as teclas não fazem nada. As janelas são janelas de ferramentas simples: você pode movê-las e mudar o tamanho delas. Como o [editor de mapas](#map-editor), elas aparecem no [idioma](help:option/language) que você escolheu, quando ele tem os textos delas. Os nomes que vêm dos arquivos do próprio jogo (objetos, atributos, ordens) ficam como estão nos arquivos.

## Janela do servidor (Ctrl+F1) <!-- #server-window-ctrlf1 -->

Ação de tecla [Janela do servidor](keys.md#cheat-keys-cheat-mode-only). O jogo como o servidor o vê, que é a verdade, com ou sem névoa de guerra:

- **Mensagens do servidor:** o que o servidor disse.
- **Árvore de objetos (servidor):** todos os objetos do jogo, jogador por jogador.
- **Propriedades do objeto (servidor):** o objeto escolhido na árvore: seus atributos (valores), associados, ordens e tarefas.
- **Outras janelas**, como a dos quadrados do mapa.

Enquanto está aberta, a janela do servidor ocupa a tela no lugar do jogo. **Ctrl+F1** sempre a fecha de novo. (F1 sozinho abre a ajuda.)

## Depurador (F2) <!-- #debugger-f2 -->

Ação de tecla [Depurador](keys.md#cheat-keys-cheat-mode-only). O jogo como a sua tela o vê:

- **Mensagens do cliente**, **Árvore de objetos (cliente)** e **Propriedades do objeto (cliente)**, como acima, para o que o seu cliente sabe. Um clique com o botão esquerdo no campo de batalha escolhe o objeto sob o mouse.
- **Câmera:** onde está e para onde olha.
- **Posicionar:** escolha qualquer objeto do conjunto de regras e coloque-o para qualquer jogador.
- **Diagnóstico** e **Comandos:** as abas dele dão ordens, criam unidades e erguem construções.
- **Depuração da interface do cliente:** objetos desenhados, a taxa e os tempos de quadro, o **Modo desenvolvedor** (selecionar qualquer coisa, mostrar os marcadores do editor), o terreno ligado ou desligado, a direção do sol e o bump mapping.
- **Testes do som ambiente** (em Depuração da interface do cliente): escolha **Pequeno incêndio florestal**, **Grande incêndio florestal (com rugido)** ou **Queda de raio** e clique no mapa para provocá-lo ali (o botão direito ou Esc encerra a ferramenta; só o anfitrião, com as trapaças ligadas); trovão à frente da câmera a 0,3, 1, 2,5 ou 6 km, sem raio; os sons de animais e da aldeia quando você quiser (gaivota, coruja, lobo, pica-pau, pato, ovelha, uma onda quebrando, o crepitar do fogo, o corte de lenha, um sino de igreja); e **Tocando agora**, o que o [som ambiente](../options/ambience.md) está tocando no momento.

## Painel do ambiente (F9) <!-- #environment-panel-f9 -->

Ação de tecla [Painel do ambiente](keys.md#cheat-keys-cheat-mode-only). O dia e a noite, as estações e o tempo do wkbai, como estão agora (hora, estação, tempo, temperatura, nuvens, chuva, neve, umidade, gelo, nível da água, lua), com controles para mudá-los na hora. O rigor de uma estação definido aqui (por exemplo, um inverno rigoroso) vale imediatamente para o ano atual, não só a partir do próximo. **Tipos de neblina** liga ou desliga os [tipos de neblina](../mechanics/seasons-weather.md#the-kinds-of-fog) (com as estações ligadas), e quatro controles deslizantes abaixo dele fixam a intensidade do tempo com neblina, da neblina matinal, da neblina marítima e das nuvens nas colinas; todo para a esquerda, o tempo volta a decidir. Com as estações ligadas, **Nebulosidade** fixa quanta nuvem há, e **Bancos de nuvens**, a irregularidade com que ela se espalha ([bancos e aberturas](../options/graphics/sky-weather.md#clouds)): 0% é um céu uniforme, 100% a intensidade habitual, 200% a máxima. **Base das nuvens** fixa a altura das nuvens baixas (100 a 400 m), e **Crescimento das nuvens**, até onde elas crescem (25% a 200% do habitual para o tempo que faz; a nuvem de uma trovoada mantém sua própria altura). **Próximo tempo** mostra o tempo que vem depois deste (**Ainda não sorteado** enquanto está em aberto) e permite escolhê-lo em uma partida com [clima](../mechanics/climate.md); **Véus à frente** fixa quanto das nuvens altas que chegam [antes da chuva](../options/graphics/sky-weather.md#clouds) está no céu. Mover um controle fixa o valor dele para todos na partida, e ele é salvo com o jogo; o botão ao lado (**Aleatório**, **Conforme o ar**, **Conforme a hora** ou **Conforme o tempo**) o devolve ao tempo. O vento pode vir de qualquer um dos 16 pontos da bússola. Embaixo, a [maré](../mechanics/tides.md): o nível atual, se sobe ou desce, quanto falta para a sizígia e as horas até a próxima preamar e baixa-mar; **Marés** as liga ou desliga, e **Amplitude na costa aberta** define para a partida a amplitude de sizígia de uma costa aberta.

## Tempos de quadro <!-- #frame-timings -->

**Ctrl+F12** (ação de tecla [Tempos de quadro](keys.md#windows-and-tools), não precisa de trapaça): quanto tempo cada quadro levou no processador e na placa de vídeo nos últimos segundos, e a parcela de cada parte do quadro. Serve para descobrir o que deixa um mapa grande lento.

A linha embaixo dos gráficos diz como chegam os tempos da placa de vídeo:

- **“Tempos da GPU com 2 quadros de atraso”**: quanto depois da imagem eles chegam; alguns quadros são normais. Quando nenhum chega há mais de 60 quadros, a linha fica laranja: **“Sem novos tempos da GPU há ... quadros”**.
- **“... de ... quadros medidos”**: quantos quadros têm os tempos da placa.
- **“ignorados, GPU atrasada demais”**: quadros sem tempos, porque a placa ainda tinha muitos quadros anteriores para terminar.
- **“ilegíveis”**: quadros cujos tempos a placa não devolveu.
- **“passes acima do limite”**: partes de um quadro sem tempo da placa porque o quadro tem partes demais ou desenha aquela muitas vezes. Uma parte que nunca recebeu um tempo mostra “-” na tabela.

Os três últimos só aparecem quando há algum.

## Editor de mapas <!-- #map-editor -->

**F8** (ação de tecla [Editor de mapas](keys.md#windows-and-tools)) abre o editor de mapas sobre o nível em andamento, em partidas de um jogador, em um nível aberto para edição (menu principal, Editores, Editor de mapas). Veja [o editor de mapas](help:ui/editor).

## Controle por agente <!-- #agent-control -->

O wkbai pode deixar um programa (um “agente”, como um assistente de IA) jogar pela tela, quando isso está ligado em **Opções > Controle por agente**. Enquanto está ligado:

- a tela do próprio agente tem uma faixa e uma moldura, e todos os jogadores veem “[AGENT] Controle por agente ligado para:” com os nomes no alto da tela;
- **Ctrl+Alt+F12** (ação de tecla [Controle por agente: assumir o comando](keys.md#game)) tira do agente o mouse e o teclado; pressione de novo para devolvê-los.

Veja [Controle por agente](help:option/agentControl).
