---
title: Os camponeses e o trabalho
order: 20
translation-of: c2d60bfb41f4
---

# Os camponeses e o trabalho <!-- #peasants-and-their-work -->

Os [camponeses](../units/peasant.md) fazem todo o trabalho da sua cidade. Um camponês custa 50 de comida e não come nada, por isso o único limite para o número deles é o seu limite de população.

## Distribuir o trabalho <!-- #giving-work -->

Selecione camponeses e clique com o botão direito naquilo em que eles devem trabalhar. O cursor mostra a tarefa:

| Botão direito em | Tarefa | O que eles fazem |
|---|---|---|
| uma fazenda | [Trabalhar na fazenda](../commands/farm.md) | cultivam o campo e levam a comida para casa |
| uma árvore | [Coletar materiais](../commands/chop-tree.md) | cortam lenha e passam à próxima árvore por perto |
| um afloramento de pedra | [Extrair pedra](../commands/mine.md) | extraem pedra (cada pedra = 2 materiais) |
| uma jazida de ouro | [Extrair ouro](../commands/mine-gold.md) | extraem ouro |
| uma loja | [Comerciar na loja](../commands/shop.md) | transformam materiais em ouro ([recursos](resources.md#gold)) |
| um alicerce | [Construir](../commands/build.md) | erguem a construção |
| uma construção danificada | [Reparar](../commands/repair.md) | reparam a construção, com um custo |
| uma construção em chamas | [Apagar fogo](../commands/extinguish.md) | apagam o incêndio |
| um saco | [Pegar saco de recursos](../commands/peasant-pick-up-sack.md) | levam os recursos dele para casa |

- **Um lavrador por fazenda.** Um segundo camponês mandado para uma fazenda ocupada procura uma livre.
- **Depois de construir,** o construtor passa ao próximo alicerce inacabado num raio de 50 m; um camponês que construiu uma serraria vai cortar a árvore mais próxima.
- **Novos camponeses** vão para o ponto de encontro da construção. Se você colocar o ponto de encontro numa árvore, fazenda ou mina, eles começam a trabalhar ali na mesma hora.
- **Camponeses ociosos** ficam parados, cochilando. O número deles e um botão que os seleciona estão no painel de atividades dos camponeses, acima do minimapa ([atividades dos camponeses](../ui/hud/peasant-activity.md)).

## A rapidez do trabalho <!-- #how-fast-they-work -->

- Cada golpe do machado, da picareta ou da enxada acrescenta 1 à carga (para um lavrador, 0,5 a 1,5, conforme o solo da fazenda; veja [as fazendas e o solo](resources.md#farms-and-the-ground)).
- A carga está completa com **10**. O camponês então vai entregá-la e volta. Um caminho curto até em casa é o maior ganho: construa uma [aldeia](../buildings/village-wood.md) ou um [armazém](../buildings/warehouse-stone.md) perto do trabalho.
- Um [moinho de vento](../buildings/windmill.md) ou uma [serraria](../buildings/sawmill.md) a até 40 m do caminho para casa dobra a carga de um lavrador ou lenhador (×2,5 depois da pesquisa avançada).

## Igreja e mastro de maio <!-- #church-and-maypole -->

A cada sete entregas há um dia de descanso. Na volta da entrega, o camponês visita um local de culto seu ou de um aliado num raio de 50 m, se houver um:

- **[Igreja](../buildings/church-stone.md):** ele reza e depois carrega **12** em vez de 10. Quanto mais se reza numa igreja ([Rezar](../commands/pray-at-church.md)), maior é a devoção dela, que rende até 3 a mais.
- **[Mastro de maio](../buildings/maypole.md):** ele dança e depois cultiva a **1,5 vez** o ritmo normal, mas carrega os 10 de sempre.

O bônus dura até o próximo dia de descanso, quando outra visita o renova; um camponês que não encontra nenhum local de culto volta então aos valores normais. Vale a última visita: quem reza depois de dançar perde o bônus da dança, e vice-versa.

## Perigo <!-- #danger -->

- **Pânico.** Um camponês atingido quando não está lutando corre uns 15 m para longe do atacante e volta ao trabalho depois de cerca de 5 segundos.
- **Reação.** Camponeses podem atacar, mas são fracos (5 de dano por golpe, 80 pontos de vida).
- **Milícia.** [Convocar camponeses para a milícia](../commands/convert-to-militia.md) transforma camponeses em [milicianos](../units/militia.md) para uma luta e, depois, de volta em camponeses. Uma sede pode convocar todos os seus camponeses de uma vez ([Convocar todos os camponeses para a milícia](../commands/conscript-all-peasants.md)).
- **Abrigo.** Os camponeses podem [guarnecer](../commands/garrison.md) o seu solar, torre de menagem, castelo ou palácio (50 lugares).

![Camponeses cultivando, cortando lenha e carregando, com o painel de atividades dos camponeses aberto](shot:mech-peasants-at-work)

> **wkbai.** Com o dia e a noite ou as estações do wkbai ligados, os camponeses podem dormir em casa à noite, e os lavradores passam o inverno abrigados: veja [camponeses à noite e no inverno](peasant-lodging.md).
