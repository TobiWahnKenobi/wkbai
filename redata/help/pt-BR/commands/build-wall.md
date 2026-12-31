---
title: Construir um muro
order: 10
translation-of: b79ccfaf240a
---

# Construir um muro

<!-- gen:icon -->
![Construir um muro](game:interface/icons/sic_build_civic.tga)
<!-- /gen:icon -->

## Função <!-- #role -->

Põe camponeses ou sapadores para trabalhar nos seus muros inacabados. Com o botão, eles procuram o trecho de muro ou portão em obras mais próximo e seguem de trecho em trecho até não restar nenhum por perto. (O traçado do muro em si é feito com o botão de construção dele, como o da [paliçada](../buildings/stockade.md).)

## Como funciona <!-- #how-it-works -->

- **Alvo:** o trecho de muro, canto ou portão inacabado mais próximo a até 50 m que tenha menos de dois construtores. Eles verificam de novo depois de cada trecho; por isso, podem passar antes a um mais próximo.
- **Velocidade:** cada construtor acrescenta uma parcela fixa por segundo. Um construtor termina um trecho de [paliçada](../buildings/stockade.md) ou de [cerca de estacas](../buildings/palings.md) em 5 s, de [muro fortificado](../buildings/unaligned-wall.md) ou de [muro ameado](../buildings/technological-wall.md) em 10 s, de [muralha](../buildings/celestial-wall.md) em 15 s, e qualquer portão em 20 s. Dois construtores levam a metade do tempo.
- **Limites:** no máximo dois construtores por trecho; os outros escolhem o seguinte.
- **Custo:** mais nada; o muro é pago quando você o posiciona.
- **Fim:** quando não resta nenhum trecho inacabado a até 50 m, a ordem termina e os trabalhadores ficam ociosos.

## Disponível em <!-- #offered-by -->

<!-- gen:trained -->
- **Disponível em:** [Camponês](../units/peasant.md), [Sapador](../units/sapper.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada: está disponível sempre que a unidade ou a construção estiver.
<!-- /gen:needs -->

