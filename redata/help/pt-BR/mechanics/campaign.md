---
title: A campanha Fazedor de reis
order: 200
translation-of: fc7443968517
---

# A campanha Fazedor de reis <!-- #the-kingmaker-campaign -->

A campanha é a conquista das terras de Orbis, província por província. Cada província é uma batalha em um mapa próprio, contra um ou mais generais da IA. O que você ganha em uma província leva para a seguinte. As telas estão descritas em [as telas da campanha](help:ui/frontend/campaign).

## Começar uma campanha <!-- #starting-a-campaign -->

- **Nova campanha:** dê um nome a ela. Você pode definir o começo: comida, materiais e ouro iniciais e até 3 **avanços** de cada tipo, pagãos, imperiais e renascentistas. Uma campanha nova começa com a história e com a Anglândia escolhida.
- **Carregar campanha:** continue uma campanha salva. Cada campanha guarda as províncias conquistadas, o que leva adiante e a sua própria semente aleatória.

## O mapa <!-- #the-map -->

- **Onde você pode atacar:** no começo, só a província inicial; depois, qualquer província vizinha de uma sua. Essas trazem o marcador de alvo.
- **As províncias conquistadas** aparecem nas cores da sua região. Você pode jogar uma delas de novo, mas na segunda vez ela não dá bônus.
- **O painel** mostra a província sob o mouse (ou a escolhida): os generais da IA e seus níveis, o que você ganha ao conquistá-la e a história dela.
- **Os generais** que você encontra são distribuídos pela semente da campanha: os da história nas suas províncias, os outros por nível (Recruta, Veterano, Elite; [adversários da IA](ai-opponents.md)).

## Jogar uma província <!-- #playing-a-province -->

- Você começa na posição 1 com o que a sua campanha traz: **comida, materiais e ouro**, **limite de população** e **avanços**.
- **A Anglândia**, a primeira província, define o próprio começo na primeira vez que você a joga: 600 de comida, 600 de materiais, 300 de ouro e um limite de população de 100. Seus avanços são mantidos.
- **Os avanços** decidem o que você pode construir: uma construção exige avanços suficientes do seu tipo ([alinhamento](alignment.md#in-the-campaign)).
- **Cada província tem objetivos próprios** e cenas da história. As instruções aparecem em uma janela no começo; os objetivos da missão (O, ou o botão da barra superior) listam o que fazer, e um anel dourado no minimapa pode mostrar onde.
- A névoa de guerra está sempre ligada. O dia e a noite, as estações e o tempo do wkbai ficam desligados.
- **Se você perde**, volta ao menu principal; a província continua por conquistar, e você pode tentar de novo.

## Espólios de guerra <!-- #spoils-of-war -->

Vencer em uma província a conquista e dá o bônus dela. Em geral, os bônus são:

- um **limite de população** maior (+20 ou +40 na maioria das províncias);
- um **avanço** (pagão, imperial ou renascentista);
- **comida** ou **materiais** a mais (+50 ou +100) nas províncias seguintes.

As reservas que você tem no fim de uma província não são mantidas; o que passa adiante é o registro da própria campanha, que cresce com cada bônus.

![O mapa da campanha com as províncias conquistadas e os próximos alvos](shot:mech-campaign-map)

## Outras campanhas <!-- #other-campaigns -->

A Fazedor de reis é lida do arquivo de campanha do original no carregamento e se joga como sempre. Um mod pode trazer outras campanhas, ou mudar a Fazedor de reis, na forma de arquivos `campaign.json`: um mapa de conquista como o dela, capítulos em sequência ou uma campanha ramificada, em que a próxima missão depende de como você venceu a anterior. Veja como são feitas em [criar campanhas e missões](campaigns-and-missions.md).

> **wkbai.** As campanhas são guardadas em arquivos próprios do wkbai; os perfis `.usr` do original não podem ser carregados. O mapa de cada província também está na lista da escaramuça desde o começo.
