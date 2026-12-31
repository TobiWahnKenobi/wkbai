---
title: Botões de comando
order: 40
translation-of: 1412ea89ce81
---

# Botões de comando <!-- #command-buttons -->

O que você pode mandar a seleção fazer aparece em botões quadrados. O lugar deles depende do que está selecionado:

| Selecionado | Botões |
|---|---|
| Unidades ou uma formação | As ordens delas ao redor da [borda do painel de seleção](#knuckle-buttons). |
| Uma unidade que sabe construir (um camponês) | Também o [menu de construção](#build-menu), no alto à esquerda. |
| Uma construção | As [colunas de treinamento e pesquisa](#train-and-research), no alto à esquerda, e as outras ordens ao redor da borda. |
| Uma formação | Também o [seletor de formação](#formation-buttons), redondo, na janela do painel. |

Os botões são sempre os do **primeiro** objeto selecionado. Com várias unidades selecionadas, a ordem de um botão vai para todas as que têm essa ordem.

Em uma gravação não há botões de comando: ela não aceita ordens.

## O aspecto de um botão <!-- #how-a-button-looks -->

- **Normal:** a ordem pode ser dada.
- **Aceso:** o mouse está sobre ele; **afundado** enquanto você segura o botão do mouse.
- **Cinza:** a ordem não pode ser dada agora (falta ouro, a hora não é certa, falta uma construção). A dica diz por quê.
- **Em espera:** a ordem é possível, mas ainda não (um feitiço que está recarregando, por exemplo); aparece a imagem de espera do próprio botão.

A dica é o texto do conjunto de regras para a ordem: o primeiro motivo pelo qual ela não pode ser dada; se não houver, um alerta; se também não houver, o que ela faz.

## Clicar em um botão <!-- #clicking-a-button -->

| Clique | Ordens comuns | Treinar (em uma construção) | Pesquisar |
|---|---|---|---|
| **Esquerdo** | Dar a ordem já; as unidades largam o que faziam | Treinar mais uma | Começar (ou pôr na fila) |
| **Shift + esquerdo** | Acrescentar depois das ordens atuais | Treinar mais **dez** | – |
| **Ctrl + esquerdo** | Cumprir primeiro e depois voltar às ordens atuais | – | – |
| **Direito** | Retirar: cancelar essa ordem | Tirar uma da fila | Cancelar |
| **Shift + direito** | – | Tirar **dez** | – |

Alguns botões não dão uma ordem de imediato:

- **Os botões de construção** começam a [posicionar a construção](../../controls/building-placement.md).
- **Formar** reúne os soldados selecionados em uma nova [formação](../../controls/formations.md). São necessários pelo menos 8.

Os feitiços e os atos de Deus só são dados pelos botões: o clique direito nunca os escolhe; assim, o clique direito de um sacerdote em um inimigo não desperdiça um feitiço.

## Botões da borda <!-- #knuckle-buttons -->

As ordens da seleção ficam nos seis “nós” ao redor da borda do painel de baixo, à esquerda: a primeira à esquerda, as seguintes por cima e descendo pelo lado direito. A sétima e as demais continuam em uma fileira à direita da sexta.

![Botões de comando ao redor do painel de seleção, com um lanceiro selecionado](shot:hud-knuckle-buttons)

## Menu de construção <!-- #build-menu -->

![O menu de construção, aba Construções econômicas](shot:hud-build-menu)

Uma unidade que sabe construir recebe um menu com moldura no alto à esquerda, abaixo da barra superior, com três abas em cima:

- **Construções militares:** quartéis, estábulos, torres e semelhantes;
- **Construções de alinhamento:** as construções da sua fé (construções cívicas);
- **Construções econômicas:** casas, fazendas, armazenamento e comércio (a aba aberta de início).

As construções da aba aberta ficam em duas colunas. Clique em uma para começar a [posicioná-la](../../controls/building-placement.md). A aba fica como você a deixou para o próximo construtor.

## Treinamento e pesquisa <!-- #train-and-research -->

![Um quartel treinando lanceiros, com a fila e a barra de progresso](shot:hud-train-queue)

Uma construção selecionada mostra duas colunas no alto à esquerda:

- **à esquerda: as unidades que ela treina** (as ordens “Criar”);
- **à direita: o que ela pesquisa.**

Em um botão com algo na fila:

- **o número** embaixo, à esquerda, é quantas estão esperando, incluindo a que está sendo feita;
- **uma barra vermelha** no alto mostra o andamento da que está sendo feita.

O treinamento sempre entra no fim da fila. Veja os custos e os tempos em [Treinamento e pesquisa](help:mechanic/training).

### A ordem das novas unidades <!-- #new-units-order -->

Quando uma construção tem uma ordem para as unidades que produz (um ponto de encontro ou “vá cortar lenha ali”), a imagem da ordem aparece no canto inferior esquerdo da tela. Para dar essa ordem, clique com o botão direito no chão ou em um alvo com a construção selecionada: veja [Ordens](../../controls/orders.md#a-buildings-new-units).

## Botões de formação <!-- #formation-buttons -->

![O seletor de formação no painel de seleção, com Linha selecionada](shot:hud-formation-buttons)

Com uma formação selecionada, a janela do [painel de seleção](selection-panel.md) mostra o seletor de formação, como no jogo original: um disco dividido em quatro partes, cada uma com a sua forma desenhada em pontos.

| Parte | Forma |
|---|---|
| Em cima, à esquerda | **Coluna**: pontos em uma linha vertical |
| Em cima, à direita | **Linha**: pontos em uma fileira horizontal |
| Embaixo, à esquerda | **Cunha**: um triângulo de pontos |
| Embaixo, à direita | **Círculo**: um losango de pontos |

- A parte da forma em uso fica afundada (mais clara).
- O mouse sobre uma parte a acende e mostra o nome da forma.
- Uma parte cuja forma não pode ser adotada agora fica cinza; o mouse sobre ela mostra por quê (um exército fantasma não pode mudar de forma).
- Clique em uma parte para mudar a forma da formação; veja [Formações](../../controls/formations.md#the-four-shapes).

As ordens da formação (Desfazer formação, Carga e as outras) continuam nos [botões](#knuckle-buttons) ao redor da borda.
