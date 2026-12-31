---
title: Reparar
order: 10
translation-of: 32c791aae526
---

# Reparar

<!-- gen:icon -->
![Reparar](game:interface/icons/sic_repair.tga)
<!-- /gen:icon -->

## Função <!-- #role -->

Os camponeses consertam uma construção danificada e pagam o reparo com as suas reservas. Selecione-os e clique com o botão direito em uma construção danificada; aparece o cursor de reparo. O [Rei Artos](../units/hero-technological.md) também pode reparar.

## Como funciona <!-- #how-it-works -->

- **Alvo:** uma construção concluída e danificada, sua ou de um aliado, que não esteja em chamas (também muros e portões). Unidades e alicerces inacabados não podem ser reparados assim.
- **Alcance:** quem repara trabalha a até 6,5 m de distância.
- **Velocidade:** cada trabalhador acrescenta 3 pontos de solidez por segundo. Em solares, torres de menagem, castelos e palácios são 2 por segundo; no [forte](../buildings/fort-wood.md) e na [fortaleza santa](../buildings/fort-stone.md), 1 por segundo. O trabalho de vários se soma.
- **Custo:** um reparo completo, a partir do zero, custa metade do preço de reparo da construção, e cada segundo de trabalho custa a sua parte. O preço de reparo é em madeira (materiais); algumas construções também pedem comida. A parte em ouro de um preço de reparo não é cobrada. Exemplo: uma [aldeia](../buildings/village-wood.md) tem preço de reparo de 300, então consertá-la das ruínas até ficar inteira custa cerca de 150 materiais.
- **Sem recursos:** quem não consegue pagar o próximo passo para e verifica de novo a cada 3 segundos.
- **Fogo:** se a construção está em chamas, o trabalhador interrompe o reparo e vai [apagar o fogo](extinguish.md).
- **Depois:** quando a construção está inteira, ele segue para a construção danificada mais próxima sua a até 50 m que não tenha mais de dois outros a reparando. Quando não resta nenhuma, ele para.
- **Limites:** uma unidade sob o efeito de [Possuir](possess.md) não pode reparar.

## Disponível em <!-- #offered-by -->

<!-- gen:trained -->
- **Disponível em:** [Camponês](../units/peasant.md), [Rei Artos](../units/hero-technological.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada: está disponível sempre que a unidade ou a construção estiver.
<!-- /gen:needs -->

## Dicas <!-- #tips -->

- Três trabalhadores em uma construção a consertam três vezes mais rápido pelo mesmo preço total; por isso, mande vários para uma construção importante sob ataque.
