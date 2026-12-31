---
title: As construções e a construção
order: 50
translation-of: 59bd1e56ecc8
---

# As construções e a construção <!-- #buildings-and-construction -->

## Posicionar uma construção <!-- #placing-a-building -->

Escolha uma construção no menu Militar, Alinhamento ou Economia da barra superior (ou nos botões de construção de um camponês) e mova-a sobre o terreno. Os quadrados ficam verdes onde ela pode ficar e vermelhos onde não pode; uma caixa vermelha sob o cursor diz por quê. `[` e `]` (as duas teclas à direita do P) giram a construção um quarto de volta antes de você posicioná-la.

- **O custo é pago quando você coloca o alicerce.** Uma construção com botão cinza está esperando recursos; um botão fantasma informa a construção ou pesquisa que ainda falta ([alinhamento](alignment.md), [treinamento e pesquisa](upgrades-and-research.md)).
- **As construções urbanas** (quartel, igreja, lojas e outras) precisam se ligar à sua **cidade**: o contorno delas tem de entrar na área da cidade ou tocar os muros. A cidade começa como o terreno do solar e cresce com cada construção urbana, de modo que uma longa rua de construções pode ir bem longe do solar.
- **Os muros crescem sozinhos.** Cada nova construção urbana empurra para fora a paliçada da cidade; os trechos antigos que ficam dentro são removidos. Não é permitido construir sobre um portão.
- **Um portão se encaixa num muro.** Aponte-o para um trecho reto do seu próprio muro: ele se alinha com o muro e ocupa o lugar dos trechos que estão embaixo dele ([posicionar construções](../controls/building-placement.md#a-gatehouse-in-a-wall)).
- **Uma [aldeia](../buildings/village-wood.md)** funda um povoado próprio: precisa ficar afastada de qualquer cidade.
- **As fazendas e outras construções rurais** ficam fora dos muros; uma cidade não pode crescer em volta de uma delas.
- O terreno sob uma nova construção é nivelado.

## Erguer a construção <!-- #building-it -->

- Camponeses com a ordem [Construir](../commands/build.md) erguem um alicerce passo a passo. Cada golpe acrescenta uma parte fixa da solidez, então dois construtores terminam na metade do tempo.
- A armação do alicerce sobe com o trabalho; ao chegar à solidez total, vira a construção pronta e pode cumprir sua função.
- Algumas construções só liberam outras quando estão prontas; algumas, já quando o alicerce é colocado ([alinhamento](alignment.md)).

## Solidez, danos e reparos <!-- #strength-damage-and-repair -->

A saúde de uma construção é a sua **solidez estrutural** (a barra acima dela e no painel).

- **A aparência:** acima de 75%, inteira; acima de 33%, danificada; abaixo disso, em ruínas.
- **Quem consegue feri-la:** soldados comuns mal arranham uma construção (0,1 por golpe). O trabalho fica com as máquinas de cerco, os sapadores e o fogo ([cerco](siege.md)).
- **[Reparar](../commands/repair.md):** os camponeses fazem um passo de reparo por segundo. Reparar uma construção do nada até a solidez total custa **metade do preço**; cada passo custa a sua parte. Se faltam recursos, eles esperam e tentam de novo a cada 3 segundos.
- **Destruída:** uma construção que chega a 0 desaba e vira uma ruína que não pertence a ninguém.
- **Derrubar as suas:** uma construção que você exclui devolve metade do preço de reparo, conforme a solidez que lhe restava; um alicerce devolve o que foi pago por ele.

## Fogo <!-- #fire -->

- Flechas incendiárias, fogo grego, foguetes, incêndios provocados por espiões e raios põem fogo nas construções.
- Uma construção em chamas perde solidez sem parar, e o fogo cresce. Ele pode saltar para outras construções num raio de 25 m. Os muros não pegam fogo.
- Um incêndio não se apaga sozinho: destrói a construção, a menos que os camponeses o apaguem. Quanto melhor a proteção contra fogo da construção, menos vezes uma flecha incendiária a acende.
- **Com as estações do wkbai ligadas**, a chuva apaga sozinha as construções em chamas (cerca de 2,5 minutos de chuva, um minuto de chuva forte), e a neve no telhado faz o fogo arder com menos força e passar menos vezes para aquela construção ([chuva e neve sobre construções em chamas](seasons-weather.md#rain-and-snow-on-burning-buildings)).
- Camponeses com a ordem [Apagar fogo](../commands/extinguish.md) o apagam. O minimapa marca as suas construções em chamas com um círculo laranja.

## Guarnições <!-- #garrisons -->

As unidades podem [guarnecer](../commands/garrison.md) algumas construções. As unidades de tiro disparam de dentro delas. No solar e nas fases seguintes (torre de menagem, castelo, palácio) só entram camponeses, pelo [Santuário (tocar o sino)](../commands/ring-bell.md), e o Barão Artos; seus soldados vão para fortes, torres e igrejas. A página de cada construção diz quem cabe nela e como ela dispara.

| Construção | Lugares |
|---|---|
| Solar, torre de menagem, castelo, palácio | 50 |
| Igreja | 20 |
| Fortaleza santa | 20 |
| Forte | 10 |
| Torre de vigia, outras torres | 5 |

- Um forte só dispara enquanto houver alguém dentro.
- Quando uma construção cai abaixo de **10%** da solidez ou é destruída, todos os que estão dentro correm para fora, de 10 a 20 m. Ninguém morre lá dentro com ela.

## Captura <!-- #capture -->

No jogo original, só as bandeiras do modo Valhalla podem ser capturadas: leve uma unidade até perto de uma delas (a 5 m ou menos) com [Capturar](../commands/capture.md) ([vitória e derrota](victory-conditions.md#valhalla-mode)). Fora isso, as construções só mudam de mãos por scripts, num nível de campanha.

![Uma cidade crescendo: uma nova construção no fim de uma rua, com a paliçada avançando para fora](shot:mech-city-placement)

> **wkbai.** A regra da cidade do original é seguida à risca: um canto dentro da cidade conta em dobro. O wkbai mostra o motivo da recusa na caixa vermelha do original. No tempo atmosférico do wkbai, um raio só arranha uma construção (6% da solidez), mas põe fogo nela.
