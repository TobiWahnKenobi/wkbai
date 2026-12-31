---
title: Diplomacia
order: 150
translation-of: 7bd4f3d975d9
---

# Diplomacia <!-- #diplomacy -->

## As três relações <!-- #the-three-relations -->

Entre dois jogadores quaisquer existe uma relação, a mesma nos dois sentidos:

| Relação | O que significa |
|---|---|
| **Aliado** | As unidades de vocês nunca se atacam e podem proteger umas às outras. As unidades dos aliados aparecem para você até na névoa. As igrejas, os moinhos de vento e outras construções dos aliados também servem aos seus camponeses. |
| **Neutro** (em paz) | As unidades se deixam em paz, mas nada é compartilhado. |
| **Inimigo** | As unidades lutam assim que se veem. Todo jogador começa como inimigo de todos, a menos que as equipes determinem outra coisa. |

## Mudar as relações <!-- #changing-relations -->

O que foi escolhido na sala decide se as relações podem mudar durante a partida ([as configurações da sala](../ui/frontend/skirmish/settings.md)):

- **Permitir diplomacia ligado, sem equipes:** cada jogador pode mudar as suas relações.
- **Com equipes escolhidas:** os companheiros de equipe são aliados e todos os outros, inimigos, durante a partida inteira.
- **Nenhum dos dois:** todos são inimigos de todos, durante a partida inteira.

Quando as mudanças são permitidas:

- **Uma relação pior, você define na hora:** declare guerra a um aliado ou a um neutro, ou encerre uma aliança.
- **Uma melhor é uma oferta.** O outro jogador a vê e pode aceitar; ao aceitar, ela passa a valer para os dois. As ofertas não expiram. Uma oferta é retirada quando você a cancela ou define uma relação pior.
- **Não existe rendição**.

## As janelas <!-- #the-windows -->

A barra superior tem três botões ([as janelas da diplomacia](../ui/hud/diplomacy-window.md)):

- **Diplomacia:** a sua relação com cada jogador e as ofertas a fazer, aceitar ou cancelar. Só fica aceso quando as mudanças são permitidas.
- **Diplomacia global:** as relações de todos com todos. Requer uma [taverna](../buildings/tavern-wood.md).
- **Tributos:** dê comida, materiais ou ouro a outro jogador. Requer um [entreposto comercial](../buildings/trading-post.md), além da diplomacia permitida ou de equipes escolhidas.

## Tributos <!-- #tributes -->

- Escolha as quantidades por jogador e por recurso: um clique soma 10; Shift+clique, 50; um clique com o botão direito tira 10. Você não pode dar mais do que tem.
- **Enviar** entrega tudo de uma vez, direto nas reservas do outro jogador. Ele recebe um aviso.
- Os generais da IA podem pedir tributo a você, às vezes com uma ameaça.

## Os generais da IA e a diplomacia <!-- #ai-generals-and-diplomacy -->

- Os generais da IA fazem e respondem ofertas entre si e com você, conforme a personalidade: alguns bajuladores, alguns diretos, alguns arrogantes. As mensagens deles aparecem em uma janela com o retrato.
- As configurações do editor (ganância, traição, orgulho, cordialidade, loquacidade) orientam o comportamento deles ([adversários da IA](ai-opponents.md)).

![A janela Diplomacia com uma aliança oferecida por um general da IA](shot:mech-diplomacy-offer)

> **wkbai.** As três janelas, as ofertas, os tributos e as mensagens da IA funcionam como no original. O wkbai mostra um aviso ao outro lado sempre que um script muda uma relação; o original só atualizava a janela.
