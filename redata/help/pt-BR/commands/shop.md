---
title: Comerciar na loja
order: 10
translation-of: 2f8531ec2c43
---

# Comerciar na loja

<!-- gen:icon -->
![Comerciar na loja](game:interface/icons/sic_shop.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
<!-- facts:static -->
| | |
|---|---|
| Custo | 2 madeira |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

Põe um [camponês](../units/peasant.md) ou um [mercador](../units/merchant.md) para cuidar de uma [loja](../buildings/shop-stone.md), que transforma os seus materiais em ouro. Clique com o botão direito em uma loja sua sem lojista; aparece o cursor de loja.

## Como funciona <!-- #how-it-works -->

- **Alvo:** uma loja sua sem lojista. Um lojista por loja: se ela já estiver ocupada, ele vai para a sua loja mais próxima que não tenha nenhum e desiste se não houver.
- **Comércio:** a cada 2,75 segundos, o lojista tira 1 unidade de materiais das suas reservas e faz 0,28 de ouro (um mercador, 0,42 de ouro).
- **Carga:** a carga de um camponês se completa com 10 de ouro, cerca de 36 rodadas (100 segundos); um mercador carrega 20. Depois ele leva o ouro à sua sede ou ao seu [armazém](../buildings/warehouse-stone.md) mais próximo, ou a uma [aldeia](../buildings/village-wood.md) sua no caminho, e volta.
- **Banco:** se houver um [banco](../buildings/bank.md) seu ou de um aliado a até 60 m (ou mais perto do que a aldeia mais próxima), ele passa lá primeiro, e o ouro dele vale 1,5 vez.
- **Sem materiais:** quando os seus materiais acabam, o lojista espera na loja e verifica a cada 5 segundos.
- **Suspensa:** enquanto o comércio da loja está [suspenso](pause-shopping.md), o lojista espera e não consome nada.
- **Limites:** uma unidade sob o efeito de [Possuir](possess.md) não pode receber esta ordem.

## Disponível em <!-- #offered-by -->

<!-- gen:trained -->
- **Disponível em:** [Camponês](../units/peasant.md), [Mercador](../units/merchant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada: está disponível sempre que a unidade ou a construção estiver.
<!-- /gen:needs -->

## Dicas <!-- #tips -->

- Quando uma loja fica pronta, um dos camponeses que a construíram se torna o lojista por conta própria.
- Com os mesmos materiais, um mercador ganha uma vez e meia o que ganha um camponês; um banco ao lado da loja multiplica isso mais uma vez.
