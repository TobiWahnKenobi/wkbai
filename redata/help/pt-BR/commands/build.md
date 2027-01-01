---
title: Construir
order: 10
translation-of: de00c4b31f3e
---

# Construir

<!-- gen:icon -->
![Construir](game:interface/icons/sic_build_civic.tga)
<!-- /gen:icon -->

## Função <!-- #role -->

Construir é o trabalho de erguer uma construção a partir do alicerce. No wkbai, você não clica em um botão chamado Construir: o menu de construção do construtor mostra um botão para cada construção que ele pode erguer. Escolha uma, posicione-a ([posicionar construções](../controls/building-placement.md)), e os construtores selecionados vão até lá e começam a trabalhar.

## Como funciona <!-- #how-it-works -->

- **Quem constrói o quê:** os [camponeses](../units/peasant.md) erguem as construções da sua cidade. Só o [sapador](../units/sapper.md) pode trabalhar nas obras de máquinas de cerco e nas [minas explosivas](../buildings/explosive-mine.md); só a [suma sacerdotisa](../units/high-priestess.md) pode erguer o [círculo de pedras](../buildings/henge.md).
- **Alcance:** o construtor trabalha a até 6,5 m da obra.
- **Andamento:** cada golpe da animação de trabalho do construtor acrescenta a mesma parcela da solidez da construção. A parcela depende do tempo de construção; por isso, as construções grandes exigem muito mais golpes do que as pequenas (uma [catedral](../buildings/cathedral-stone.md) dá dez vezes o trabalho de um [porto](../buildings/dock-wood.md)).
- **Vários construtores:** os golpes simplesmente se somam. Dois construtores terminam duas vezes mais rápido; três, três vezes; não há limite.
- **Custo:** o preço é pago quando você posiciona o alicerce. Erguer a construção não custa mais nada.
- **Danos durante a obra:** se a obra foi atingida enquanto subia, ainda lhe falta solidez quando o trabalho termina. Ela passa então a contar como construção danificada, e os construtores mudam para [Reparar](repair.md), que gasta recursos.
- **Quando fica pronta:** a estrutura se transforma na construção acabada e todos os construtores param. Cada um segue então para o alicerce inacabado mais próximo a até 50 m; os que trabalham em muros seguem para o próximo trecho ([Construir um muro](build-wall.md)).
- **Limites:** uma unidade sob o efeito de [Possuir](possess.md) não pode construir.

> **wkbai.** O conjunto de regras também tem um simples botão “Construir”; o painel de comandos do wkbai o deixa de fora e mostra só os botões de cada construção.

## Disponível em <!-- #offered-by -->

<!-- gen:trained -->
- **Disponível em:** [Camponês](../units/peasant.md), [Observatório](../buildings/observatory.md), [Sapador](../units/sapper.md), [Suma sacerdotisa](../units/high-priestess.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada: está disponível sempre que a unidade ou a construção estiver.
<!-- /gen:needs -->

