---
title: Sombras e luz
order: 30
translation-of: ae94f15125e2
---

# Sombras e luz <!-- #shadows-and-light -->

As sombras do sol e as outras luzes que caem sobre a terra: a do fogo, a do céu e a que rebate no solo e nas paredes.

![Gráficos > Sombras e luz](shot:options-lighting)

## Sombras das construções <!-- #building-shadows -->

Ligado (o padrão): construções e árvores projetam sombras do sol. Desligado: nenhuma, e as configurações de sombra que dependem delas ficam cinza.

O wkbai também dá sombras do sol às coisas fixas que o original deixa sem: ruínas e construções destruídas (também as do círculo de pedras), afloramentos de pedra, jazidas de ouro, naufrágios, árvores caídas, pedras, tocos, portais, o observatório, a loja de pedra, a taverna local independente, o pedestal da estátua, o boneco de treino, o carroção de suprimentos quebrado e os gigantes.

## Luz nas sombras das construções <!-- #light-in-building-shadows -->

Com Sombras das construções: quanta luz resta nas sombras, de 0 (preto) a 1 (sem sombra alguma). Padrão 0,71, o do original.

## Sombras dos muros <!-- #wall-shadows -->

Com Sombras das construções; ligado por padrão. Muros e paliçadas também projetam sombras. No original, não projetam nenhuma.

## Detalhe das sombras das construções <!-- #building-shadow-detail -->

Com Sombras das construções: a nitidez das sombras.

- **Original** (o padrão): como no original.
- **Alto:** duas vezes mais fino.
- **Muito alto:** quatro vezes mais fino.

O mapa de sombras mais fino vale a partir do próximo mapa. **Custo:** mais memória de vídeo e um pouco mais de tempo para desenhar as sombras.

## Sombras dos personagens <!-- #character-shadows -->

Ligado (o padrão): as unidades projetam sombras. No wkbai, as galinhas, as ovelhas, as carroças, os camponeses lavradores e os escudeiros também projetam; o original os deixa sem sombra.

## Sombras reais dos personagens <!-- #real-character-shadows -->

Com Sombras dos personagens e Sombras das construções; ligado por padrão. As unidades projetam sombras com sua forma real, que se movem com elas, em vez da mancha escura redonda que o original põe embaixo de cada uma.

## Sombras com ray tracing <!-- #ray-traced-shadows -->

Com Sombras das construções; desligado por padrão. As sombras do sol das construções, árvores e unidades são traçadas raio a raio, em vez de vir de um mapa de sombras; por isso, são exatas a qualquer distância e nunca ficam quadriculadas. Precisa de uma placa de vídeo com ray tracing; veja [Gráficos](index.md#ray-tracing). **Custo:** menos trabalho que antes para o processador, mas mais para a placa de vídeo: no teste de desempenho do wkbai, cerca de 5 a 6 ms a mais de placa de vídeo por quadro que o mapa de sombras que substituem (10 ms ao todo em vez de 4,4, Radeon RX 6900 XT). Quando é o processador que segura o jogo, como naquele computador de teste, o jogo ainda assim fica mais rápido; com uma placa de vídeo mais fraca, pode ficar mais lento.

## Sombras de contato <!-- #contact-shadows -->

Ligado (o padrão): as pequenas sombras onde os pés das unidades, as cercas e as paredes tocam o chão, que as sombras comuns são grosseiras demais para mostrar. **Custo:** pequeno.

## Sombras das árvores no solo <!-- #tree-ground-shadows -->

Ligado do Baixo para cima (desligado no Original). O mapa de sombras do sol só alcança um trecho à frente da câmera; por isso, as árvores mais distantes ficavam sem sombra. Com esta opção, cada uma delas ganha uma sombra suave no chão, ao pé do tronco e a da copa no lado oposto ao sol, tão escura quanto as sombras comuns e que surge aos poucos onde estas terminam. Não é usada com as [sombras com ray tracing](#ray-traced-shadows), que já alcançam todas as árvores. **Custo:** pequeno.

## Luz do fogo <!-- #light-from-fires -->

Ligado (o padrão): o fogo ilumina o solo e os modelos ao redor: construções em chamas, flechas incendiárias, feitiços de fogo, até 16 ao mesmo tempo. Com [Fogo](#fire) no Baixo ou no Alto, a luz é mais alaranjada, tremula e balança com as chamas; no Alto, também é mais forte e chega mais longe quanto mais danificada estiver a construção. Focos de fogo próximos uns dos outros compartilham uma única luz maior, uma árvore em chamas ilumina uma área mais ampla, e as janelas acesas conservam sua luz ao lado de um grande incêndio. De dia, o sol ofusca a luz do fogo; à noite, ela é mais forte. Muitos focos juntos não iluminam o solo mais do que alguns poucos.

## Fogo <!-- #fire -->

A aparência do fogo.

- **Original:** as imagens de chamas do jogo original.
- **Baixo:** chamas desenhadas que sobem e tremulam, metidas dentro da construção em chamas em vez de ficar na frente dela, com fuligem que rareia e some ao subir, e uma coluna de fumaça acima da construção em chamas.
- **Alto** (o padrão): as chamas do Baixo, mais finas, com um clarão em torno de cada foco, uma coluna de fumaça mais densa e o ar quente tremulando acima dela.

No Baixo e no Alto, as chamas se inclinam e são levadas pelo [vento](../../mechanics/seasons-weather.md#wind), e uma árvore em chamas solta uma única coluna de fumaça. A [luz do fogo](#light-from-fires) é mais alaranjada, tremula e balança com as chamas. O Baixo e o Alto precisam dos renderizadores aprimorados; sem eles, o fogo fica como no Original. O fogo é só aparência: não muda nada na partida, e as gravações continuam iguais.

## Luz do céu <!-- #light-from-the-sky -->

Ligado (o padrão): a terra e os modelos são iluminados pelas cores do céu conforme a parte do céu que conseguem “ver”; assim, os vales, os espaços entre as casas e os lados na sombra ficam mais escuros e com a cor do céu. Onde o céu está encoberto, a luz do sol rebatida no solo preenche o lugar. Desligado: a regra simples do original, que mantém toda encosta pelo menos um pouco iluminada. **Custo:** cerca de 0,3 ms.

## Luz indireta (GI dinâmica) <!-- #bounced-light-dynamic-gi -->

Com Luz do céu. A luz do sol, da lua, do céu e do fogo rebate no solo e nas construções e ilumina o que está em volta, com a cor da superfície em que rebateu.

- **Desligado** (o padrão): só o rebatimento simples da Luz do céu.
- **Baixo:** rebate no solo e nas construções, uma vez.
- **Alto:** rebate também nas unidades, duas vezes, e recolhe luz de mais longe.
- **Ultra:** como o Alto, e as janelas acesas, o fogo e as lâmpadas das construções à noite emitem luz de verdade do lugar onde estão, com sua própria cor.

**Custo:** no Baixo, cerca de 0,1 ms; no Alto, cerca de 0,2 a 0,3 ms; as luzes das janelas do Ultra somam alguns centésimos.

## Intensidade da luz indireta <!-- #bounced-light-strength -->

Com a Luz indireta ligada: a força do rebatimento, 0 a 3, padrão 1.

## Intensidade da luz das janelas (Ultra) <!-- #window-light-strength-ultra -->

Com a Luz indireta no Ultra: a força da luz das janelas, do fogo e das lâmpadas, 0 a 3, padrão 1, somada ao rebatimento.

## Alcance das luzes noturnas <!-- #night-light-distance -->

Até que distância do ponto que você está olhando chega a luz das janelas, das lâmpadas, das tochas e do fogo, 100 a 600, padrão 240. As luzes brilham com força total até 70% dessa distância e vão se apagando até o limite; assim, surgem e somem suavemente enquanto você se move. Um alcance maior custa um pouco mais com a Luz indireta no Ultra.

## Bruma do tempo (neblina no ar) <!-- #weather-haze-air-fog -->

Ligado (o padrão): a bruma ao longe acompanha o tempo. O ar seco e limpo depois da chuva deixa ver longe; um dia de verão úmido ou quente é mais enevoado; chuva, neve e garoa encurtam a visão, sobretudo a chuva forte e a nevasca; a poeira de uma seca dá ao ar um tom quente e turvo; e, em uma manhã de névoa, a neblina fica baixa nos vales. As nuvens e as terras distantes se perdem na mesma bruma, que toma a cor do céu em cada direção e é mais clara para o lado do sol. O próprio céu fica mais leitoso quando o ar está turvo. Desligado: a neblina como antes, à mesma distância com qualquer tempo. Não tem efeito quando Sem neblina ou Distâncias próprias da neblina está ligado, nem em uma partida com [dia e noite e estações](../../ui/frontend/skirmish/weather.md) desligados na sala.

- **Custo:** muito pequeno.

## Bancos de neblina (tipos de neblina) <!-- #fog-banks-kinds-of-fog -->

Ligado (do Alto para cima): em uma partida com os [Tipos de neblina](../../ui/frontend/skirmish/weather.md#kinds-of-fog) da sala, a neblina matinal, a neblina marítima e as nuvens no alto das colinas são desenhadas onde estão, como bancos com um topo. Desligado: uma neblina rala e baixa no mapa inteiro representa a neblina matinal e a marítima, e as nuvens nas colinas não são desenhadas. As regras são as mesmas nos dois casos: a visão é curta onde há neblina, desenhada ou não. Precisa da Bruma do tempo; com [Sem neblina](view-fog.md#fog-off) ou [Distâncias próprias da neblina](view-fog.md#own-fog-distances) ligado, nenhuma dessas neblinas é desenhada.

- **Custo:** pequeno, e nenhum enquanto não há esse tipo de neblina.

## Oclusão de ambiente <!-- #ambient-occlusion -->

Ligado (o padrão): os cantos, o chão junto às construções e os espaços entre as coisas ficam um pouco mais escuros, como na luz real. **Custo:** pequeno.

## Intensidade da oclusão de ambiente <!-- #ambient-occlusion-strength -->

Com a Oclusão de ambiente ligada: quanto esses lugares escurecem, 0 (nada) a 1, padrão 0,7. Até onde ela chega é definido no [arquivo de configurações](../config-file.md#ssaoradius).

> wkbai: o original tem as sombras das construções (com o detalhe Original, sem os muros), as sombras redondas das unidades e uma iluminação simples própria. O resto desta página é próprio do wkbai.
