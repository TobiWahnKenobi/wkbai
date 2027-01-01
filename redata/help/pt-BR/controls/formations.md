---
title: Formações
order: 50
translation-of: def62aa13419
---

# Formações <!-- #formations -->

![Doze lanceiros em Linha, girando para a direção em que o mouse foi arrastado](shot:controls-formation-line)

Uma formação é um bloco de soldados que anda e gira como um só. Veja em [Formações](help:mechanic/formations) para que elas servem.

## Criar uma formação <!-- #making-a-formation -->

1. Selecione **8 ou mais** soldados.
2. Clique no botão **Formar** deles.

Eles tomam seus lugares, voltados para onde a maioria estava olhando. Com menos de 8, nada acontece.

## As quatro formas <!-- #the-four-shapes -->

Com uma formação selecionada, os [botões de formação](../ui/hud/command-panel.md#formation-buttons) na janela do painel de seleção mudam a forma dela: Coluna no alto à esquerda, Linha no alto à direita, Cunha embaixo à esquerda, Círculo embaixo à direita.

| Forma | Disposição |
|---|---|
| **Linha** | Larga e rasa: pelo menos duas fileiras, com cerca de uma dúzia lado a lado. |
| **Coluna** | Estreita e profunda, para marchar. |
| **Cunha** | Um na frente, depois dois, três, ...: uma ponta que avança. |
| **Círculo** | Anéis em volta de um centro vazio, todos voltados para fora. |

## Selecionar uma formação <!-- #selecting-a-formation -->

- Apontar para um membro ilumina a formação inteira; clicar seleciona a formação. Um clique em um soldado avulso perto de uma formação seleciona os do mesmo tipo em volta dele, mas nunca os membros de uma formação.
- **Clicar com o botão direito dentro da sua própria formação selecionada** é uma ordem de ir até aquele ponto, não uma ordem sobre o membro. Um inimigo sob o cursor continua sendo atacado.
- Uma caixa sobre os membros seleciona a formação, não cada um deles.
- **Espaço** vai até o centro dela.
- Acima do painel, uma linha mostra os abates e os heróis dela.

## Mover <!-- #moving -->

- **Botão direito** no solo: o meio da fileira da frente para nesse ponto.
- **Arrastar com o botão direito**: ela também termina voltada para onde você arrastou, girando enquanto chega ([Direção ao arrastar com o botão direito](orders.md#facing-with-a-right-drag)).
- Um **Círculo** não pode andar: para marchar, mude antes a forma.
- Uma formação marcha a três quartos do passo do membro mais lento. As fileiras de trás seguem o caminho da frente; assim, ela faz as curvas em bloco.
- Quando parte em uma direção muito diferente, primeiro se forma voltada para lá e só depois marcha.

## Combater <!-- #fighting -->

Um membro que entra em combate deixa seu lugar; os outros fecham o espaço. Uma ordem simples de mover é interrompida quando o combate começa. Quando nenhum membro está mais fora lutando, todos voltam aos seus lugares.

## Desfazer <!-- #breaking-up -->

- **Parar (H)** em uma formação: ela se forma de novo onde está.
- Uma formação que fica com **menos de 8** membros se desfaz.
- O botão **Desfazer formação** a desfaz na hora.
- **Formar** com uma formação e unidades avulsas selecionadas: os membros da formação entram na nova.
- **Treino:** uma formação ou seus membros não podem ser mandados treinar em um [boneco de treino](../buildings/training-dummy.md). Um soldado que está treinando para quando entra em uma formação.

> wkbai: os lugares nas formações são os do original; a marcha por uma trilha comum e o giro são uma cópia fiel, feita pelo wkbai, do comportamento do original.
