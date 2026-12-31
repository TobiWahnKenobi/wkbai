---
title: Ordens
order: 40
translation-of: d125d23f6566
---

# Ordens <!-- #orders -->

## O botão direito <!-- #the-right-click -->

Com unidades selecionadas, **clique com o botão direito** no lugar onde você quer que elas ajam. O [cursor](../ui/hud/cursors.md) mostra antes qual ordem você vai dar: mover em terreno aberto, atacar sobre um inimigo, cortar lenha sobre uma árvore, entregar sobre um depósito seu e assim por diante. Cada unidade selecionada que pode cumprir a ordem a recebe; as outras continuam como estão.

Quando várias ordens são possíveis, **E** escolhe a próxima antes de você clicar ([Mais de uma ordem](../ui/hud/cursors.md#more-than-one-order)).

As ordens que não precisam de alvo vêm dos [botões de comando](../ui/hud/command-panel.md).

## Agora, depois ou primeiro <!-- #now-after-or-first -->

| Segure | A ordem |
|---|---|
| Nada | Substitui tudo o que as unidades estavam fazendo |
| **Shift** | Vai para o fim da fila delas: um trajeto com vários movimentos, ou “construa isto, depois aquilo” |
| **Ctrl** | É cumprida primeiro; depois elas voltam ao que estavam fazendo |

As mesmas teclas funcionam com os botões de comando e ao posicionar construções.

## Um grupo enviado a um só lugar <!-- #a-group-sent-to-one-place -->

Várias unidades enviadas a um ponto não ficam todas em cima dele: espalham-se em volta, em anéis a 3 m uns dos outros. As formações, em vez disso, mantêm a forma (veja [Formações](formations.md)).

## Direção ao arrastar com o botão direito <!-- #facing-with-a-right-drag -->

![Arrastando com o botão direito: a bandeira no destino e a linha branca que mostra a direção](shot:controls-right-drag)

Pressione o botão direito no solo, segure e arraste para o lado em que as unidades devem ficar voltadas:

- a bandeira da ordem fica no ponto desde o momento em que você pressiona;
- depois de arrastar 2,5 m, uma linha branca curta que sai da bandeira mostra a direção;
- solte: as unidades vão até lá e se voltam para esse lado. Uma formação gira até essa direção enquanto chega.

Se você não arrastar, elas ficam voltadas para onde andavam.

## Bandeiras <!-- #flags -->

Uma ordem de mover até o solo finca uma bandeira no destino das unidades (na água, uma boia). Ela fica ali até elas chegarem ou pararem. Com Shift, cada ponto do trajeto ganha sua bandeira; uma unidade que parte com uma nova ordem simples esquece as bandeiras antigas.

## As novas unidades de uma construção <!-- #a-buildings-new-units -->

Selecione uma construção que treina unidades e clique com o botão direito:

- **no solo:** as novas unidades dela andam até lá. A bandeira do ponto de encontro mostra o lugar enquanto a construção está selecionada;
- **em um alvo** (uma árvore, uma mina, um inimigo): as novas unidades dela vão e cumprem essa tarefa.

A imagem da ordem aparece no canto inferior esquerdo da tela enquanto a construção está selecionada.

## Patrulha <!-- #patrol -->

Segure **R** e clique com o botão direito: as unidades selecionadas andam de um lado para o outro, entre o lugar onde cada uma está e esse ponto, até receberem outra ordem. **Shift + R** + botão direito acrescenta mais um ponto à patrulha. O cursor mostra um sinal de patrulha (ou de ponto do trajeto) enquanto R está pressionado.

As patrulhas são para unidades e formações, não para construções. Um jogo salvo esquece os pontos da patrulha: depois de carregado, as unidades só terminam o trecho atual.

## Seguir e proteger <!-- #follow-and-guard -->

- **Segure F** e clique com o botão direito em uma unidade: a seleção a segue.
- **Segure G** e clique com o botão direito em uma unidade ou construção: a seleção a protege.

São as ordens Seguir e Proteger do conjunto de regras, dadas onde o alvo as permite.

## Parar <!-- #halt -->

**H** para a seleção na hora. Uma formação que recebe essa ordem se forma de novo onde está.

## Destruir o que é seu <!-- #destroying-your-own -->

**Delete** destrói tudo o que está selecionado, na hora, sem perguntar. Use para tirar um alicerce mal colocado, ou então com cuidado.

> wkbai: cada unidade dá sua própria resposta a uma ordem de ataque ou a qualquer outra; por isso, um grupo grande pode soar como um coro.
