---
title: Recursos
order: 10
translation-of: 218611af4635
---

# Recursos <!-- #resources -->

A barra superior mostra três reservas: **comida**, **materiais** e **ouro**. Tudo o que você treina, constrói ou pesquisa é pago com elas. Os camponeses coletam os recursos no terreno e os levam para casa; só conta o que chega a uma construção de armazenamento.

![Como os recursos chegam às suas reservas](../../img/mechanics/resource-flow.svg)

## Os quatro recursos <!-- #the-four-goods -->

| Recurso | De onde vem | Observações |
|---|---|---|
| **Comida** | [Fazendas](../buildings/standard-farm.md), com um lavrador cada | O rendimento de uma fazenda depende do solo em que ela fica (veja abaixo). O conjunto de regras não tem pesca nem caça para as suas reservas. |
| **Materiais** (madeira) | Árvores: 95 a 300 de madeira cada | Um camponês corta 1 de madeira por golpe. Uma árvore derrubada some. |
| **Pedra** | Afloramentos de pedra: 10 a 200 de pedra cada | A pedra não é uma reserva à parte: cada pedra entregue acrescenta **2 materiais**. |
| **Ouro** | Jazidas de ouro (10 a 200 de ouro), [lojas](../buildings/shop-stone.md), [mercadores](../units/merchant.md), tributos | Uma jazida encolhe à medida que é explorada e some quando se esgota. |

**Reservas iniciais.** São definidas na sala: por padrão, 500 de comida, 500 de materiais e 200 de ouro. *Recursos aleatórios* (Desligado, Baixo, Médio, Alto; Médio por padrão) retira no início os afloramentos de pedra e as jazidas de ouro do próprio mapa e espalha outros: alguns perto do solar de cada jogador e mais pelo mapa todo, em número maior quanto mais alta a configuração. Desligado mantém os do próprio mapa. As árvores nunca mudam. (Para colocar afloramentos nos seus mapas: [o modo Objetos do editor de mapas](../ui/editor/objects.md#tips).) Na campanha, você começa com o que o seu perfil traz ([campanha](campaign.md)).

## As fazendas e o solo <!-- #farms-and-the-ground -->

Uma fazenda recebe a fertilidade do solo em que está, uma única vez, quando é posicionada:

| Solo | Fazenda | Comida por golpe de enxada |
|---|---|---|
| fértil | Fazenda fértil | 1,5 |
| comum | Fazenda comum | 1 |
| árido | Fazenda árida | 0,5 |

Só um camponês trabalha numa fazenda por vez. Enquanto trabalha, o lavrador também aumenta o seu **suprimento de comida**, o que importa mais do que a própria comida: veja [comida, população e consumo](population-and-food.md).

## Carregar e entregar <!-- #carrying-and-delivering -->

- **Carga.** Um camponês carrega no máximo **10** de um recurso e então vai até o lugar mais próximo em que possa entregar. Um camponês que rezou numa igreja carrega **12** ou mais, pelo menos até o próximo dia de descanso ([os camponeses e o trabalho](peasants-and-work.md#church-and-maypole)).
- **Onde entregar.**
  - O **solar** (mais tarde torre de menagem, castelo ou palácio) e um **[armazém](../buildings/warehouse-stone.md)** colocam os recursos direto nas suas reservas.
  - Uma **[aldeia](../buildings/village-wood.md)** os guarda no próprio depósito. Depois, uma [carroça](../units/cart.md) (até 500) os leva ao solar. Quando fica pronta, uma aldeia nova pede uma carroça ao solar mais próximo.
- **Moinhos no caminho.** Um lavrador que passa a até 40 m de um [moinho de vento](../buildings/windmill.md) a caminho da entrega dobra a carga; um lenhador faz o mesmo numa [serraria](../buildings/sawmill.md). As pesquisas *Moinho de vento avançado* e *Serraria avançada* aumentam isso para ×2,5.
- **A comida paga o consumo.** Na entrega, a comida é reduzida na proporção que o seu exército come. Veja [a penalidade do consumo](population-and-food.md#the-upkeep-penalty).

## Ouro <!-- #gold -->

- **A mineração** rende 1 de ouro por golpe numa jazida de ouro.
- **Lojas.** Um camponês que cuida de uma loja transforma materiais em ouro: cada ciclo tira 1 unidade de materiais das suas reservas e rende 0,28 de ouro. Com um [banco](../buildings/bank.md) a até 60 m do caminho dele, o ouro vale 1,5 vez o normal. A loja para quando os seus materiais acabam.
- **Comércio.** Os [mercadores](../units/merchant.md) levam mercadorias entre um [entreposto comercial](../buildings/trading-post.md) e a sua cidade. Quanto mais longe o entreposto fica do lugar da entrega, mais ouro rende cada viagem.
- **O tributo** de outro jogador chega na hora ([diplomacia](diplomacy.md#tributes)).

## Sacos e perdas <!-- #sacks-and-losses -->

- **Sacos.** Uma aldeia ou carroça destruída com recursos dentro os deixa no chão em sacos. Qualquer camponês (ou um carroção de suprimentos) pode pegar um saco e entregá-lo, seja seu ou do inimigo.
- **Sede destruída.** Suas reservas são divididas entre as suas sedes. Quando um inimigo destrói uma delas, você perde suas reservas divididas por (número dessas construções + 1), e o inimigo fica com essa parte.

## Onde acompanhar <!-- #where-to-see-it -->

A barra superior mostra as três reservas e a barra de comida; o painel de atividades dos camponeses, acima do minimapa, mostra quantos deles fazem cada trabalho. Veja [a barra superior](../ui/hud/top-bar.md) e [atividades dos camponeses](../ui/hud/peasant-activity.md).

![A barra superior com comida, materiais e ouro, e um camponês carregando madeira](shot:mech-resources-topbar)

> **wkbai.** Com as estações do wkbai ligadas, os campos não rendem nada no inverno, e os lavradores que passam o inverno abrigados acrescentam um pequeno bônus à madeira e ao ouro ([estações e tempo](seasons-weather.md), [camponeses à noite e no inverno](peasant-lodging.md)).
