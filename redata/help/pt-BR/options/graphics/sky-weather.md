---
title: Céu e tempo
order: 20
translation-of: 033994b517e1
---

# Céu e tempo <!-- #sky-and-weather -->

O céu e suas nuvens, e quanto do tempo é desenhado. Que tempo faz em uma partida, e se as nuvens são de tempo bom ou de tempestade, você escolhe na sala, na [aba Estações e tempo](../../ui/frontend/skirmish/weather.md); esta página só decide a aparência.

![Gráficos > Céu e tempo](shot:options-sky)

## Céu <!-- #sky -->

Ligado (o padrão): o céu é desenhado. Desligado: nenhum céu é desenhado atrás da paisagem, e o Modelo de céu fica cinza.

## Modelo de céu <!-- #sky-model -->

Como é desenhado o céu atrás das nuvens volumétricas:

- **Normal:** o céu pintado do original.
- **Físico** (o padrão): um céu calculado a partir da posição do sol: o azul no alto (azul-claro ao meio-dia), a bruma no horizonte com as cores do próprio céu, mais quente perto de um sol baixo, e a sombra da Terra subindo depois do pôr do sol. Ao amanhecer e ao anoitecer, o céu vai do amarelo do sol ao azul, passando pelo turquesa, e do lado oposto ao sol sobe a faixa escura da sombra da Terra, com uma faixa rosada acima. Perto do horizonte, o sol e a lua parecem ter até uma vez e meia a largura normal.

Precisa do Céu ligado e das Nuvens em Volumétricas. **Custo:** praticamente nenhum.

## Sombras das nuvens <!-- #cloud-shadows -->

Ligado (o padrão): as sombras das nuvens passam sobre a terra. Desligado: não há sombras de nuvens, e as configurações de Nuvens abaixo ficam cinza.

## Nuvens <!-- #clouds -->

Como as nuvens são feitas. Precisa das Sombras das nuvens.

- **Original:** as sombras de nuvens do original, um padrão que desliza sobre o solo.
- **Sombras móveis:** um campo de nuvens levado pelo vento; as sombras caem onde o sol as projeta.
- **Raios de luz:** o mesmo, com raios de sol atravessando o ar entre as sombras.
- **Volumétricas** (o padrão): também nuvens de verdade no céu, iluminadas em toda a sua espessura, com bordas claras do lado do sol. As bordas parecem macias de perto e mais firmes de longe. O céu tem vários tipos de nuvem conforme a região: longas fileiras alinhadas com o vento (como ele soprava no início da partida), bandos de pequenos flocos, cúmulos arredondados e enormes montes com mais de um quilômetro de largura. Elas se formam, são levadas pelo vento e mudam conforme o tempo que faz. A base é cinza conforme a quantidade de nuvem acima dela: uma camada fina é branca até embaixo, um monte alto fica cinza na base, e uma nuvem de chuva espessa, escura. No ar úmido as nuvens crescem mais; no ar seco, ficam mais achatadas.

**Bancos e aberturas:** os três últimos tipos não espalham as nuvens por igual até o horizonte. Bancos mais cheios e aberturas maiores, com alguns quilômetros de largura, são levados com as nuvens, e as sombras na terra os acompanham. A força desse efeito varia de um período de tempo para outro: um dia nublado é quase uniforme, o seguinte se parte em bancos. Pancadas de chuva e vendavais são sempre irregulares. Chuva, neve e chuva com neve mantêm o céu fechado, no máximo com leves aberturas quando a nuvem está mais fina; a neblina mantém seu manto uniforme, e a trovoada, suas próprias torres. Isto é só aparência: não muda nada no tempo em si.

**Conforme o tempo, a hora e o vento:** com as estações e o tempo da partida ligados, os montes de nuvens ficam baixos em uma manhã úmida e sobem à medida que o dia esquenta. São mais achatados antes do amanhecer e mais altos no meio da tarde, sobretudo no verão. As camadas fechadas de chuva e neve quase não seguem esse ritmo, e a nuvem da trovoada não o segue de modo algum. As pancadas de chuva trazem montes altos de base escura com céu azul entre eles; a chuva com neve, uma camada baixa e úmida, mais escura que a da neve; e o vendaval, nuvens baixas e rasgadas sob riscos altos. As nuvens baixas se inclinam com o vento, mais quanto mais forte ele sopra; os fiapos altos correm mais rápido e um pouco à direita do vento de baixo. Isto também é só aparência.

**Antes e depois da chuva:** em uma partida com [clima](../../mechanics/climate.md), o céu mostra o que vem por aí. Nos últimos dois minutos e meio antes de chuva, neve ou neve com chuva, fiapos altos se adensam no céu; depois, um lençol cinzento se fecha abaixo deles e desce cada vez mais, e o sol vira só um disco pálido por trás dele. Antes de uma ventania ou trovoada, vêm só os fiapos. Não há esse sinal quando já chove, neva, troveja, venta forte ou há neblina, nem com o tempo clássico. Por cerca de três minutos depois que a chuva, a neve ou a trovoada dá lugar a um tempo mais seco, os montes de nuvens ficam mais altos. Isto também é só aparência.

**Pôr do sol e amanhecer:** com o [modelo de céu Físico](#sky-model), enquanto o sol está poucos graus acima do horizonte ou logo abaixo dele, as cristas das nuvens e os lados voltados para o sol ardem em dourado, laranja e depois vermelho à medida que ele desce, contra corpos cinza-violeta; as nuvens do lado oposto ao sol ganham um tom rosado, os fiapos altos são os últimos a brilhar, e o céu baixo fica alaranjado em toda a volta. Com tempestade, chuva, neve ou céu todo fechado, há pouco ou nada disso: o anoitecer continua cinza-azulado como ardósia.

**Custo:** os três primeiros não custam quase nada (cerca de 0,1 ms). O custo das Volumétricas depende da [Qualidade das nuvens](#cloud-quality).

## Qualidade das nuvens <!-- #cloud-quality -->

Com nuvens Volumétricas: a precisão com que as nuvens são calculadas.

- **Baixo:** a um quarto do tamanho da tela, com o menor número de passos.
- **Médio** (o padrão): à metade do tamanho.
- **Alto:** em tamanho total, com mais passos.
- **Ultra:** em tamanho total, com o maior número de passos e luz mais fina.

O Baixo e o Médio são ampliados até o tamanho da tela com suavidade, sem bordas quadriculadas.

No Alto e no Ultra, a sombra de uma nuvem na terra tem a forma da própria nuvem. No Baixo e no Médio, ela só segue a quantidade de nuvens no alto.

Com o [Desenho mais rápido das nuvens](#faster-cloud-drawing) ligado, o Alto e o Ultra recalculam a cada quadro um quarto dos pixels das nuvens e aproveitam os outros dos quadros anteriores, deslocados com a câmera e o vento. Isso leva cerca de um terço do tempo de calcular todos. Em um giro muito rápido, as bordas macias das nuvens pequenas podem mostrar por um momento um leve padrão.

**Custo:** uma das configurações gráficas mais pesadas. Com muitas nuvens à vista, o céu e as nuvens levam cerca de 1 ms por quadro no Baixo, 3 ms no Alto e 4 ms no Ultra (até 6,5 ms quando o céu enche a vista), medidos em 1280 x 720 com uma Radeon RX 6900 XT; o Médio fica entre o Baixo e o Alto. Uma imagem maior custa mais. O céu escondido atrás da terra ou abaixo do horizonte não gasta tempo algum.

## Detalhe das nuvens <!-- #cloud-detail -->

Com nuvens Volumétricas: o nível de detalhe das formas das nuvens.

Todos os níveis têm volutas que fazem a superfície das nuvens ondular para dentro e para fora, com dobras mais escuras entre elas.

- **Baixo:** uma densidade uniforme em toda a camada de nuvens.
- **Médio** (o padrão): nuvens espessas e finas; uma camada com partes mais densas e mais ralas.
- **Alto:** também nuvens de tempestade em forma de torre, sob bigornas largas.
- **Muito alto:** também volutas que fazem sombra umas nas outras, mais passos através da nuvem e a luz refletida para cima pelo solo.
- **Ultra:** também a luz espalhada muitas vezes dentro da nuvem, conforme a densidade em cada ponto: o miolo espesso das nuvens fica um pouco mais claro e mais suave.

**Custo:** os níveis mais altos acrescentam leituras de textura para cada pixel de céu, e o Muito alto e o Ultra dão um quarto a mais de passos através das nuvens. O Ultra praticamente não custa mais que o Muito alto.

Do Alto para cima, uma nuvem de trovoada tem um centro alto que desce para ombros mais baixos, com cúpulas e saliências nas laterais e uma bigorna de fibras penteadas pelo vento, com bolsas penduradas embaixo. Suas torres têm vida própria: quando a tempestade chega, um monte baixo dispara para cima em cerca de 12 segundos, a cabeça incha até ficar mais larga que o tronco, e uma bigorna se abre no topo. Quando ela passa, as torres se desfazem em cerca de 15 segundos: a bigorna rareia, a torre afunda e se espalha, abrem-se buracos e as bordas se desfiam em fiapos. As sombras no solo acompanham tudo. Isso segue o tempo da partida e, por isso, fica parado enquanto o jogo está em pausa.

> wkbai: antes desta versão, o Ultra era o que hoje é o Muito alto.

## Nuvens em duas camadas <!-- #two-levels-of-cloud -->

Para as nuvens volumétricas. Ligado: bandos de nuvenzinhas flutuam acima da base plana dos grandes montes, de modo que as nuvens baixas ficam em duas alturas. Um céu todo encoberto e uma trovoada continuam inteiros. Desligado: todas as nuvens baixas têm a base na mesma altura. Os [níveis de qualidade](quality.md) ligam a opção a partir de Muito alto; você pode mudá-la sem perder o seu nível. **Custo:** cerca de 0,1 a 0,3 ms.

## Desenho mais rápido das nuvens <!-- #faster-cloud-drawing -->

Para as nuvens volumétricas com a [qualidade das nuvens](#cloud-quality) em Alto ou Ultra e as [Sombras das nuvens](#cloud-shadows) ligadas; caso contrário, a opção fica cinza. Ligado (o padrão): cada quadro redesenha um quarto dos pixels das nuvens e aproveita os outros dos quadros anteriores. Desligado: cada quadro redesenha todos. Desligue se as nuvens borrarem ou piscarem, por exemplo em giros muito rápidos. Nenhum nível de qualidade muda a opção, e você pode mudá-la sem perder o seu nível. **Custo:** com muitas nuvens à vista, o céu e as nuvens levam cerca de 3 ms por quadro no Alto e 4 ms no Ultra com a opção ligada, e cerca de 7,6 e 11,2 ms com ela desligada (1280 x 720, Radeon RX 6900 XT).

## Nuvens vistas de cima <!-- #clouds-from-above -->

Para as nuvens volumétricas; desligado por padrão, e nenhum nível de qualidade muda isso. Desligado: as nuvens somem aos poucos quando a câmera sobe através delas, e o terreno abaixo continua visível para jogar. Ligado: com a câmera acima das nuvens, você as vê de cima, estendidas sobre a terra, com as colinas à frente delas. Serve para capturas de tela e vídeos, já que as nuvens escondem o terreno e tudo o que está nele. **Custo:** cerca de 5 a 8,5 ms por quadro enquanto a câmera está acima das nuvens, nada enquanto está abaixo delas.

## Efeitos do tempo e das estações <!-- #weather-and-season-effects -->

Quanto do tempo é desenhado, quando a partida tem [estações e tempo](../../ui/frontend/skirmish/weather.md#seasons-and-weather):

- **Baixo:** um terço da chuva e da neve.
- **Médio:** dois terços; neve em telhados e modelos, modelos mais escuros quando molhados.
- **Alto** (o padrão): tudo; pegadas na neve e na lama.
- **Ultra:** chuva e neve aumentadas pela metade, e mais pegadas, que duram mais.

As enchentes, a neve e o gelo no solo e a luz do dia e da noite são desenhados em todos os níveis: fazem parte do jogo, não são enfeite. **Custo:** sobretudo no processador, com chuva ou neve forte.

## Qualidade da neve <!-- #snow-quality -->

A aparência da neve acumulada:

- **Baixo:** manchas brancas simples.
- **Médio** (o padrão): manchas mais suaves, que continuam cobrindo o solo até bem longe, mais azuladas onde a neve é fina.
- **Alto:** também o sol cintilando na neve.
- **Ultra:** também em construções, árvores e unidades a neve se deposita conforme o relevo da superfície: no topo dos tijolos e das pedras, nas saliências da casca e nas folhas viradas para cima; ao ficar mais funda, ela enche as cavidades do que está voltado para cima.

**Custo:** muito pequeno até o Alto; o Ultra custa um pouco mais nos modelos com neve (algumas leituras de textura a mais por pixel).

## Qualidade do gelo <!-- #ice-quality -->

A aparência da água congelada:

- **Baixo:** um cinza-azulado simples.
- **Médio** (o padrão): iluminada, espelhando o céu, com rachaduras.
- **Alto:** também um brilho lustroso, geada cintilante e bolhas presas no gelo.

No Médio e no Alto, o gelo é de um branco-acinzentado pálido, iluminado como a terra aberta em volta. Quando há neve no chão, uma camada fina com acúmulos mais largos cobre o gelo, e o gelo raso junto às margens fica sob a neve.

Os buracos que a artilharia abre no gelo ([quebrar o gelo](../../mechanics/seasons-weather.md#breaking-the-ice)) aparecem como placas quebradas e blocos flutuantes em todos os níveis, com iluminação simples no Baixo.

**Custo:** muito pequeno.

## Superfícies molhadas na chuva <!-- #wet-surfaces-in-rain -->

Como a terra e tudo o que está nela parecem molhados, na chuva e até secar:

- **Desligado:** o solo e os modelos molhados só ficam mais escuros.
- **Baixo:** também brilham: o solo, as construções, as unidades e as folhas de grama espelham o céu e o sol.
- **Alto** (o padrão): também poças no solo mais plano, com os círculos das gotas de chuva.

## Arco-íris <!-- #rainbows -->

Ligado (o padrão): um arco-íris pode aparecer do lado oposto ao sol quando ele está baixo e brilha durante a chuva ou logo depois dela.

## Ar tremulante na onda de calor <!-- #heat-shimmer-in-a-heatwave -->

Ligado (o padrão): em uma onda de calor, o ar ao longe tremula muito de leve durante o dia.

> wkbai: o original tem um céu pintado e uma sombra de nuvens que desliza, mantidos na opção Original. Todo o resto desta página é próprio do wkbai.
