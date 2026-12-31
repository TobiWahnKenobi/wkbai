---
title: Imagem
order: 70
translation-of: e0ecfa935d24
---

# Imagem <!-- #picture -->

As cores da cena 3D, como em uma televisão. A interface (menus, painéis, texto) não muda. **Custo:** nenhum, fora o pequeno custo do visual HDR.

![Gráficos > Imagem](shot:options-picture)

## Exposição <!-- #exposure -->

Quanta luz a imagem recebe, como em uma câmera: 0,25 a 4, padrão 1. Valores abaixo de 1 escurecem a cena; acima de 1, clareiam.

## Brilho <!-- #brightness -->

Aumenta ou diminui todas as cores na mesma medida: -0,5 a 0,5, padrão 0.

## Contraste <!-- #contrast -->

Afasta as cores do cinza médio ou as aproxima dele: 0,25 a 2, padrão 1.

## Saturação <!-- #saturation -->

A força das cores: 0 (preto e branco) a 2 (o dobro da força), padrão 1.

## Visual HDR <!-- #hdr-look -->

Ligado (o padrão): de dia, a imagem ganha um pouco mais de contraste (Contraste de cinema) e de cor (Vivacidade), e a claridade acompanha o que você está olhando (Adaptação do olho). À noite, nada muda. Desligado: nenhum dos três, não importa como estejam ajustados. **Custo:** muito pequeno.

Ligado ou desligado, as cores claras continuam coloridas ao se aproximar do branco, em vez de ficar lavadas, e as áreas mais claras passam suavemente ao branco.

## Vivacidade <!-- #vibrance -->

Com o visual HDR ligado: reforça mais as cores fracas que as fortes, 0 a 1, padrão 0,35.

## Contraste de cinema <!-- #filmic-contrast -->

Com o visual HDR ligado: o contraste da imagem em plena luz do dia, 0 (nenhum) a 2, padrão 1. Com nuvens ou chuva ele é menor, e à noite some, para que as cenas escuras não virem um borrão preto; também diminui quando boa parte da vista está quase branca (um céu nublado, o sol).

## Adaptação do olho <!-- #eye-adaptation -->

Com o visual HDR ligado (já vem ligada): como faz o olho, a imagem clareia um pouco quando você olha para algo escuro (uma floresta) e escurece quando olha para algo claro, ao longo de um ou dois segundos, só de dia. Ela se contém quando boa parte da vista está quase branca, para o céu não estourar.

## Temperatura de cor e matiz <!-- #colour-temperature-and-tint -->

O balanço de branco, como em uma câmera, sem mudar a claridade da imagem. **Temperatura de cor (fria – quente):** de -1, mais azulada, a 1, mais quente (mais vermelho e amarelo), padrão 0. **Matiz (verde – magenta):** de -1, mais verde, a 1, mais magenta, padrão 0.

## Sombras, tons médios e realces <!-- #shadows-midtones-and-highlights -->

Cada um vai de -1 a 1, padrão 0. **Sombras:** acima de 0, as partes mais escuras ficam mais claras; abaixo de 0, mais profundas. **Tons médios:** clareia ou escurece o meio da escala, mantendo o preto e o branco. **Realces:** deixa as partes mais claras mais ou menos brilhantes.

## Vinheta <!-- #vignette -->

Escurece os cantos da imagem, como em uma lente antiga: 0 (nenhuma, o padrão) a 1.

## Granulação de filme <!-- #film-grain -->

Um grão fino que se move sobre a imagem, mais visível nos tons médios, como em um filme: 0 (nenhuma, o padrão) a 1.

## Raios de luz <!-- #light-shafts -->

O brilho dos raios de sol entre as sombras das nuvens, com [Nuvens](sky-weather.md#clouds) em Raios de luz ou Volumétricas: 0 (nenhum) a 4, padrão 1.

## Redefinir imagem <!-- #reset-picture -->

Devolve aos valores padrão os ajustes da imagem: Exposição, Brilho, Contraste, Saturação, Vivacidade, Contraste de cinema, Temperatura de cor e Matiz, Sombras, Tons médios e Realces, Vinheta, Granulação de filme e Raios de luz, além do [Limiar e da Intensidade do bloom](effects.md#bloom-threshold). As opções de ligar e desligar (Visual HDR, Adaptação do olho, Saída HDR) ficam como estão; o botão [Padrão](../index.md#default) da página redefine essas também. Cancelar desfaz tudo, como qualquer mudança.

## Saída HDR (HDR10) <!-- #hdr-output-hdr10 -->

Desligado (o padrão). Ligado: a imagem vai para a tela em HDR10, e o sol na água, o fogo e as partes mais claras do céu brilham mais que o branco da interface, até o pico da tela. Exige o [renderizador Direct3D 12](../system.md#renderer) e uma tela que o Windows use em HDR (nas configurações de tela do Windows: **Usar HDR**); caso contrário, continua desligada, e o [registro](../../troubleshooting.md#the-log) diz por quê. Vale depois de reiniciar.

## Branco do papel em HDR e Pico HDR <!-- #hdr-paper-white-and-hdr-peak -->

Com a saída HDR ligada. **Branco do papel em HDR (nits):** o brilho do branco, tanto o da interface quanto o branco comum da cena: 80 a 500, padrão 200. Aumente em um ambiente claro. **Pico HDR (nits, 0: o da tela):** o brilho máximo das partes mais claras, até 4000; 0 (o padrão) usa o pico informado pela tela, ou 1000 se ela não informar nenhum.

> wkbai: o original não tem controles de imagem; estes são próprios do wkbai. Mesmo com o visual HDR desligado, os lugares muito claros ficam mais suaves que no original, que os corta no branco.
