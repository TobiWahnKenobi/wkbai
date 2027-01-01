---
title: Coletar materiais
order: 10
translation-of: 1f10e4cf3e27
---

# Coletar materiais

<!-- gen:icon -->
![Coletar materiais](game:interface/icons/SIC_Chop_Wood.tga)
<!-- /gen:icon -->

## Função <!-- #role -->

Manda [camponeses](../units/peasant.md) cortar madeira, que se transforma nos seus materiais. Clique com o botão direito em uma árvore; o cursor mostra o sinal de corte de lenha.

## Como funciona <!-- #how-it-works -->

- **Alvo:** uma árvore que ainda tenha madeira e menos de cinco lenhadores.
- **Velocidade:** 1 de madeira por golpe, um golpe a cada 2 segundos. Um camponês completa a carga de 10 em cerca de 20 segundos.
- **As árvores acabam:** uma árvore sem madeira some. O lenhador passa então para a árvore mais próxima que tenha lugar para ele, a até 25 m de onde estava cortando.
- **De volta para casa:** com a carga completa, ele vai até o [solar](../buildings/manor.md) (ou torre de menagem, castelo, palácio), [armazém](../buildings/warehouse-stone.md) ou [aldeia](../buildings/village-wood.md) seu mais próximo e volta para buscar mais ([Entregar recursos](deliver-resources-to-deliverable-building.md)).
- **Serraria:** se houver uma [serraria](../buildings/sawmill.md) sua ou de um aliado a até 40 m no caminho, ele para ali por 6 segundos e a carga vale o dobro (×2,5 depois da [serraria avançada](../upgrades/advanced-sawmill.md)).
- **Dia de descanso:** a cada sete viagens, ele visita uma igreja ou um mastro de maio das redondezas, se houver ([igreja e mastro de maio](../mechanics/peasants-and-work.md#church-and-maypole)).
- **Limites:** no máximo cinco lenhadores por árvore. Uma unidade sob o efeito de [Possuir](possess.md) não pode receber a ordem.

## Disponível em <!-- #offered-by -->

<!-- gen:trained -->
- **Disponível em:** [Camponês](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada: está disponível sempre que a unidade ou a construção estiver.
<!-- /gen:needs -->

## Dicas <!-- #tips -->

- Bosques perto de uma aldeia ou do solar poupam caminhada; uma serraria à beira do bosque dobra cada carga.
- Com o ponto de encontro de uma construção em uma árvore, os novos camponeses vão direto trabalhar nela.
