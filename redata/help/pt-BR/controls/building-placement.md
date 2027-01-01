---
title: Posicionar construções
order: 60
translation-of: dbfdfb4d87b3
---

# Posicionar construções <!-- #placing-buildings -->

![Um quartel sendo posicionado: a área verde que ele ocupa e seu anel de alcance](shot:controls-placement-valid)

## Como começar <!-- #starting -->

Selecione um ou mais camponeses (ou outros construtores) e clique em uma construção no [menu de construção](../ui/hud/command-panel.md#build-menu), no canto superior esquerdo.

## A prévia <!-- #the-preview -->

A construção segue o mouse pelo solo, encaixada nos quadrados de 5 m do mapa, e aparece **como ficará depois de pronta**:

- **verde:** pode ficar ali;
- **vermelha:** não pode;
- **quadrados no solo:** um para cada quadrado que ela cobre, verde ou vermelho, para você ver quais estão impedindo;
- **anéis de alcance:** algumas construções mostram até onde vai seu efeito.

## Girar <!-- #turning-it -->

- **[** gira um quarto de volta para um lado; **]**, para o outro.
- São as duas teclas à direita do P, seja o que for que seu teclado tenha ali (Ü e + em um teclado alemão).
- Cada nova escolha começa sem giro. Ações de tecla: [Girar a construção a ser colocada](keys.md#selection-and-orders).

## Colocar <!-- #placing-it -->

- **Botão direito:** o alicerce é colocado, e os construtores selecionados vão construí-lo.
- **Shift + botão direito:** os construtores o põem na fila, e você continua posicionando: clique de novo com o botão direito para colocar mais uma igual.
- **Ctrl + botão direito:** eles o constroem primeiro, e você também continua posicionando.
- **Botão esquerdo:** parar de posicionar sem construir.

## Por que não pode ficar ali <!-- #why-it-cant-go-there -->

![Uma prévia vermelha com o aviso “Não é possível construir aqui”](shot:controls-placement-refused)

Quando o lugar é recusado, uma caixa vermelho-escura sob o cursor diz o motivo, com as palavras do próprio jogo:

- o solo está ocupado (outra construção, uma árvore, uma unidade no caminho);
- o solo é do tipo errado (água, por exemplo) ou íngreme demais;
- ela se sobrepõe a uma construção vizinha;
- ela precisa estar **ligada a uma cidade**: as construções urbanas ficam dentro dos muros de uma cidade em volta do seu solar, torre de menagem, castelo ou palácio, ou encostadas neles;
- ela precisa ficar **longe de todas as cidades** (o centro de uma nova aldeia);
- um novo muro cruzaria um portão, ou uma construção rural acabaria dentro dos muros.

## Fazendas e solo fértil <!-- #farms-and-fertile-soil -->

Enquanto você posiciona uma fazenda, uma dica avalia o solo sob ela: árido, comum ou fértil, com a fertilidade em porcentagem (de 50 a 150%). Veja [Agricultura](help:mechanic/farming).

## Traçar um muro <!-- #laying-a-wall -->

Um muro (paliçada, muro fortificado, muro ameado, muralha) é traçado arrastando o mouse:

- **Segure o botão direito** onde o muro começa, arraste até onde ele deve terminar e solte.
- **Reto:** se você arrastar ao longo de uma linha ou coluna de quadrados, terá um único trecho reto.
- **Com canto:** saia dessa linha ao arrastar e o muro vira uma vez, em ângulo reto. O primeiro trecho segue o lado mais longo do movimento, uma peça de canto fica onde ele vira, e o segundo trecho vai até o quadrado sob o cursor.
- **A prévia** mostra todas as peças, o canto também, cada uma verde ou vermelha. Uma peça vermelha não é colocada; as outras são.
- **Os construtores** fazem as peças em ordem, do início ao fim, passando pelo canto. Shift e Ctrl funcionam como em qualquer construção.

## Muros em volta de uma cidade <!-- #walls-round-a-city -->

Quando uma construção urbana aumenta uma cidade, a prévia mostra, em quadrados verdes, os mastros de bandeira do novo trecho de paliçada em volta dela. Os muros antigos que acabariam dentro da cidade somem da prévia: eles serão derrubados.

## Um portão em um muro <!-- #a-gatehouse-in-a-wall -->

O portão é construído dentro de um muro, como no original:

- **Aponte para o seu muro.** Leve o portão até um trecho reto do seu próprio muro. A prévia salta para a peça de muro sob o cursor, mesmo quando o ponto do solo está um ou dois quadrados atrás dela, e gira o portão para acompanhar o muro.
- **Coloque-o.** As peças de muro sob ele somem da prévia; depois de colocado o portão, elas deixam de existir, e as pontas do muro se encontram com ele.
- **Onde ele não pode ficar:** sobre o canto de um muro, em cima de outro portão, atravessado em uma linha de alicerces de muro ou no muro de outro jogador.

> wkbai: a prévia, os quadrados da área ocupada, a caixa de recusa e os quartos de volta seguem o original. Traçar um muro que vira uma vez em ângulo reto é próprio do wkbai. As regras das cidades são as do original, lidas do código dele.
