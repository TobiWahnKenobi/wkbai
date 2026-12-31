---
title: Apagar fogo
order: 10
translation-of: 18debb2faf1c
---

# Apagar fogo

<!-- gen:icon -->
![Apagar fogo](game:interface/icons/sic_Extinguish.tga)
<!-- /gen:icon -->

## Função <!-- #role -->

Manda [camponeses](../units/peasant.md) apagar o fogo de uma construção. Clique com o botão direito em uma construção em chamas; o cursor mostra o sinal de apagar fogo.

## Como funciona <!-- #how-it-works -->

- **Alvo:** uma construção em chamas, sua ou de um aliado.
- **O fogo:** começa pequeno e consome 3 pontos de solidez a cada 3 segundos, aproximadamente. A cada vez, pode crescer 1,5, até 27; quanto melhor a proteção da construção contra o fogo, menos ele cresce ([fogo](../mechanics/buildings-and-construction.md#fire)).
- **Efeito:** cada balde de água de um camponês tira 1 da força do fogo. Quando ela chega a zero, o fogo está apagado.
- **Vários camponeses:** os baldes se somam, então um fogo grande exige muitos deles.
- **Depois:** cada camponês que combateu esse fogo segue para a construção em chamas mais próxima, sua ou de um aliado, a até 70 m, que tenha menos de dois camponeses trabalhando nela. Quando não há mais fogo, eles começam a [reparar](repair.md) a sua construção danificada mais próxima a até 50 m.
- **Limites:** uma unidade sob o efeito de [Possuir](possess.md) não pode receber a ordem.

## Disponível em <!-- #offered-by -->

<!-- gen:trained -->
- **Disponível em:** [Camponês](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada: está disponível sempre que a unidade ou a construção estiver.
<!-- /gen:needs -->

## Dicas <!-- #tips -->

- Aja cedo: um fogo recente exige só alguns baldes; um no máximo, 27.
