---
title: Qualidade
order: 5
translation-of: 0b266d7eb5c8
---

# Qualidade <!-- #quality -->

A primeira página dos gráficos. Uma única escolha define os gráficos como um todo, do visual do jogo original a tudo o que o wkbai consegue desenhar; o teste de desempenho encontra a qualidade mais alta que seu computador roda com fluidez.

![Gráficos > Qualidade](shot:options-preset)

## Qualidade gráfica <!-- #graphics-quality -->

Seis níveis. Cada um ajusta as configurações das outras páginas de gráficos (a distância de visão e a neblina, a água, as nuvens, a luz, as sombras, a grama, o terreno, os efeitos e o antisserrilhado) para que combinem entre si:

| | Original | Baixo | Médio | Alto | Muito alto | Ultra |
|---|---|---|---|---|---|---|
| [Distância de visão](view-fog.md#view-distance) | 350 (a do original) | 500 | 700 | 1000 | 5000 | Mapa inteiro |
| [Neblina](view-fog.md) | A do original | A partir da metade | A partir da metade | A partir de 60% | A partir de 70% | Nenhuma no mapa |
| [Bruma do tempo](shadows-light.md#weather-haze-air-fog) | Desligado | Ligado | Ligado | Ligado | Ligado | Ligado |
| [Bancos de neblina](shadows-light.md#fog-banks-kinds-of-fog) | Desligado | Desligado | Desligado | Ligado | Ligado | Ligado |
| [Água](water.md#water) | Original | Baixo | Médio | Alto | Muito alto | Ultra |
| [Cachoeiras](water.md) | Desligado | Baixo | Médio | Alto | Alto | Ultra |
| [Nuvens](sky-weather.md) | Original | Sombras móveis | Volumétricas | Volumétricas | Volumétricas | Volumétricas |
| Qualidade / detalhe das nuvens | - | - | Baixo / Médio | Médio / Alto | Alto / Muito alto | Ultra / Ultra |
| [Nuvens em duas camadas](sky-weather.md#two-levels-of-cloud) | - | - | Desligado | Desligado | Ligado | Ligado |
| Fogo | Original | Baixo | Baixo | Alto | Alto | Alto |
| Efeitos do tempo e das estações | Baixo | Baixo | Médio | Alto | Alto | Ultra |
| Qualidade da neve / do gelo | Baixo / Baixo | Baixo / Baixo | Médio / Médio | Médio / Médio | Alto / Alto | Ultra / Alto |
| Superfícies molhadas na chuva | Desligado | Desligado | Baixo | Alto | Alto | Alto |
| Iluminação dos modelos | Por vértice (original) | Por pixel, luz do céu | Por pixel, luz do céu | Por pixel, luz do céu | Por pixel, luz do céu | Por pixel, luz do céu |
| Luz do céu / luz indireta | Desligado / Desligado | Desligado / Desligado | Ligado / Desligado | Ligado / Baixo | Ligado / Alto | Ligado / Ultra |
| Reflexos em construções e unidades | Baixo | Baixo | Baixo | Alto | Alto | Ultra (com ray tracing) |
| Sombras e reflexos na água com ray tracing | Desligado | Desligado | Desligado | Desligado | Desligado | Ligado |
| Detalhe das sombras das construções | Original | Original | Original | Alto | Muito alto | Muito alto |
| Sombras dos muros, sombras reais dos personagens | Desligado | Muros | Ambas | Ambas | Ambas | Ambas |
| Sombras de contato | Desligado | Desligado | Desligado | Ligado | Ligado | Ligado |
| Sombras das árvores no solo | Desligado | Ligado | Ligado | Ligado | Ligado | Ligado |
| Grama (densidade, distância) | Desligado | Desligado | 1,5; 60 | 3; 80 | 4; 120 | 6; 200 |
| Árvores ao vento | Desligado | Balanço | Balanço e folhas | Balanço e folhas | Balanço e folhas | Balanço e folhas |
| Tesselação do terreno | Desligado | Desligado | Baixo | Médio | Médio | Alto |
| Paralaxe (terreno / modelos) | Desligado / Desligado | Desligado / Desligado | Desligado / Baixo | Desligado / Alto | Médio / Alto | Alto / Alto |
| [Estender o mapa](terrain-grass.md) | Desligado | Desligado | Desligado | Perto | Longe | Horizonte, detalhe no Ultra |
| Texturas, árvores e sombras das árvores nas terras distantes | - | - | - | - | Ligado | Ligado |
| Oclusão de ambiente, bloom | Desligado | Desligado | Ligado | Ligado | Ligado | Ligado |
| [Antisserrilhado](anti-aliasing.md#anti-aliasing) | Desligado | FXAA | TAA | AMD FSR 3.1 | AMD FSR 3.1 | AMD FSR 3.1 |
| Filtragem anisotrópica | Desligado | 4x | 8x | 16x | 16x | 16x |
| Arco-íris, luz do fogo, luz através das folhas | Desligado | Ligado | Ligado | Ligado | Ligado | Ligado |
| Alcance das luzes noturnas | 240 | 240 | 240 | 240 | 300 | 400 |
| [Visual HDR](picture.md#hdr-look), Fresnel do solo | Desligado | Ligado | Ligado | Ligado | Ligado | Ligado |

A linha Neblina mostra onde começa a neblina ao longe, como fração da distância em que ela termina. Em uma partida com [dia e noite ou estações](../../ui/frontend/skirmish/weather.md) ligados na sala, a bruma do tempo toma o lugar dela, e a neblina ao longe é só uma faixa curta antes do fim da visão.

**Original** é o visual do jogo original: a mesma distância de visão e neblina, a mesma água, o mesmo fogo e as mesmas sombras das nuvens, sem visual HDR, com os modelos iluminados por vértice como no original, sem grama e sem efeitos aplicados depois da imagem.

**Ultra** mostra do que o wkbai é capaz: quase todas as configurações no máximo, o mapa inteiro à vista e terra até o horizonte, sem a neblina ao longe. Só resta a [bruma do tempo](shadows-light.md#weather-haze-air-fog): em um dia limpo você enxerga até o horizonte; chuva, neve e névoa encurtam a visão. (Para enxergar através delas também, ligue [Sem neblina](view-fog.md#fog-off).) Na primeira vez que um mapa é carregado, as terras distantes levam até cerca de 12 segundos a mais para ficar prontas; depois disso, vêm do disco. O Ultra precisa de uma placa de vídeo com [ray tracing](index.md#ray-tracing) para as sombras e os reflexos com ray tracing; sem ela, mantém as sombras e os reflexos do Muito alto e o resto do Ultra.

Se depois você mudar uma dessas configurações em outra página, a qualidade passa a mostrar **Personalizado**: sua própria combinação. Escolher um nível de novo redefine todas elas.

A distância de visão, a neblina, a bruma do tempo, o visual HDR e o Fresnel do solo também são definidos pelo nível, mas você pode mudá-los sem sair dele: a página então avisa, por exemplo, que você joga no Alto **com seus próprios ajustes de distância de visão e neblina**. Os bancos de neblina também podem ser mudados sem sair do nível; isso a página não menciona.

O nível não mexe no que é questão de gosto ou depende da sua tela: os controles deslizantes da [imagem](picture.md), o campo de visão, o upscaling, o desfoque de movimento e o tilt-shift, o V-sync e o modo de exibição.

**Quando a mudança vale:** na hora, exceto o **detalhe das sombras das construções** e a **filtragem anisotrópica**, que mudam a partir do próximo mapa, e **Estender o mapa**, cujas terras são preparadas quando você clica em OK (leva alguns segundos).

**Depois de uma atualização**, um nível pode corresponder a outras configurações. As configurações salvas em um nível são atualizadas quando o wkbai é iniciado e continuam nesse nível; seus próprios ajustes de distância de visão, neblina e visual HDR são mantidos. Sua própria combinação (Personalizado) nunca é alterada. Se uma atualização deixar o Ultra mais pesado, esta página avisa uma vez: se ele ficar lento demais, o Muito alto é a opção mais leve.

## Na primeira vez <!-- #on-the-first-start -->

Na primeira vez que o wkbai é iniciado, com um arquivo de configurações novo, ele escolhe um nível para a sua placa de vídeo e o grava no arquivo de configurações (`graphicsPresetChosen` registra qual foi e por quê). Ele nunca muda configurações que você já fez. As regras:

- **Vídeo integrado** (no processador): Baixo; os potentes (como Radeon 780M e 890M, Radeon 8060S, Arc 140V, Apple M Pro, Max e Ultra): Médio.
- **Uma placa de vídeo**, conforme a memória dela: menos de 3 GB, Baixo; menos de 6 GB, Médio; menos de 10 GB, Alto; mais que isso, Muito alto. Uma placa sem ray tracing (de uma geração anterior) recebe no máximo Alto.
- **Ultra** só para a GeForce RTX 5090 (a placa de desktop; a versão de notebook recebe Muito alto). Todas as outras placas começam no máximo no Muito alto: o Ultra fica à sua escolha.
- Uma placa que o wkbai não reconhece: Médio.

As regras são só um primeiro palpite; o teste de desempenho abaixo mede o seu próprio computador.

## Teste de desempenho <!-- #benchmark -->

Encontra o nível mais alto que seu computador roda com fluidez. Inicie-o pelas Opções do menu principal (durante uma partida, o botão fica cinza): ele sai da tela de Opções, desfaz as mudanças que você não salvou com OK e mostra uma cena curta, o nível original *Quatro Picos* em pausa, com a câmera dando uma volta completa.

Ele testa os níveis um a um, do Baixo para cima, por alguns segundos cada, enquanto uma janela mostra qual é o nível e quanto já foi feito (**Cancelar** interrompe). Antes do Muito alto e do Ultra, a imagem pode ficar parada por vários segundos enquanto as terras distantes são preparadas. O teste para no primeiro nível que não atinge a meta: **60 quadros por segundo em 95% dos quadros**, na resolução da sua janela, com o V-sync desligado durante o teste. Se nem o Baixo conseguir, ele testa o Original. Depois mostra o tempo de quadro de cada nível e sugere o mais alto que atingiu a meta:

- **Aceitar** muda a qualidade gráfica para esse nível e salva a escolha.
- **Cancelar** deixa suas configurações exatamente como estavam. Nada é salvo durante o teste; por isso, elas também não mudam se você fechar o wkbai ou sair da cena.

Em seguida, a tela de Opções abre de novo nesta página.

O detalhe das sombras das construções e a filtragem anisotrópica só mudam no próximo mapa; por isso, o teste os mede do jeito que estão. O upscaling também continua como você deixou: com ele ligado, todos os níveis são medidos assim, e um nível mais alto pode atingir a meta.

É possível definir outra meta no [arquivo de configurações](../config-file.md): `"benchmarkTargetFps": 30` (20 a 360) para 30 quadros por segundo, ou 144 para um monitor rápido.
