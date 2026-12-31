---
title: Aba Jogadores
order: 10
translation-of: 9d20ad93f9a0
---

# Aba Jogadores <!-- #players-tab -->

Quem joga em cada posição inicial do mapa: você, um general da IA ou ninguém. Cada posição tem também uma cor e uma equipe.

![A aba Jogadores com três generais da IA](shot:frontend-skirmish-players)

## Posições iniciais <!-- #start-positions -->

A lista no alto à esquerda tem uma linha por posição inicial, com os mesmos números do mapa:

- **A sua posição** mostra seu nome (ou “Jogador humano”) em laranja.
- **A posição de um general da IA** mostra o nome dele ou “General da IA aleatório” quando o jogo sorteia um no início. Uma [IA em Lua ou os ministérios](#ai), se escolhidos, vêm em seguida entre colchetes.
- **Uma posição vazia** mostra “&lt;Vaga de general da IA&gt;” em cinza: ninguém joga ali, e as construções e unidades desse ponto de partida são removidas quando a partida começa.
- **No modo Valhalla,** a linha de cada humano mostra também os pontos do exército que ele alistou.

Clique em uma linha para selecionar a posição; os botões abaixo e a lista de generais agem sobre ela. Um mapa novo coloca você na primeira posição e General da IA aleatório em todas as outras.

## Cor <!-- #colour -->

O quadrado colorido de cada linha é a cor do jogador. Um clique nele passa para a próxima das oito cores. Cada jogador precisa de uma cor só sua; do contrário, Iniciar fica cinza.

## Equipe <!-- #team -->

O número de cada linha é a equipe do jogador: um clique percorre 1, 2, 3, 4 e “-” (sem equipe). Os jogadores de uma equipe são aliados entre si e inimigos de todos os demais. Se ninguém escolher equipe, valem as alianças do próprio mapa. Um jogador sem equipe luta sozinho.

## Jogador humano <!-- #human-player -->

Torna sua a posição selecionada. Você só pode ter uma posição: a que tinha antes fica vazia.

## Expulsar general da IA <!-- #kick-ai-general -->

Esvazia a posição do general da IA selecionado.

## Adicionar general da IA <!-- #add-ai-general -->

Coloca um General da IA aleatório na posição selecionada, se ela estiver vazia ou for a sua.

## Níveis <!-- #tiers -->

As três barras acima da lista de generais escolhem qual nível de general da IA ela mostra: **Recruta** (o mais fácil), **Veterano** ou **Elite** (o mais difícil).

## Generais da IA <!-- #ai-generals -->

Os generais do nível escolhido, por nome, com **General da IA aleatório** em primeiro lugar. Um clique coloca o general na posição selecionada (que passa a ser da IA, se não era). A linha do general já escolhido para ela fica destacada. Os generais que você criou no [Editor de generais da IA](../general-editor.md) também aparecem, cada um no seu nível.

## IA <!-- #ai -->

Quando uma posição da IA está selecionada, o botão **IA** abaixo da lista de generais mostra qual IA joga ali. Um clique passa para a próxima:

- **Fazedor de reis (padrão):** o general joga só com os scripts de IA do próprio jogo.
- **Ministérios:** a [IA ministerial](../../../mechanics/ai-opponents.md#the-ministry-ai): o general funciona como um governo com ministérios, acima dos scripts.
- **Lua *nome*** (o wkbai vem com **Advanced**; os mods podem acrescentar outras): os scripts Fazedor de reis continuam cuidando da economia e decidindo quais soldados treinar, mas é o script em Lua que decide onde e quando o exército ataca, defende e recua.
- **Lua *nome* + ministérios:** a IA em Lua com os ministérios abaixo dela, que ela consulta e dirige.

Cada posição da IA tem a sua própria escolha; assim, um general pode jogar com os ministérios e outro sem eles. A lista de jogadores mostra a escolha depois do nome: “[Ministérios]”, “[Advanced]” ou “[Advanced+Min]”. Uma IA em Lua precisa de [IA agressiva](settings.md#aggressive-ai) ligada.

## Retrato e história <!-- #portrait-and-story -->

O painel grande mostra o retrato, o nome e a história do general sob o mouse na lista ou do general da posição selecionada. Com a sua própria posição selecionada, mostra o seu retrato (veja Escolher retrato).

## O mapa <!-- #the-map -->

O mapa escolhido, embaixo à direita no painel, com uma bandeira em cada posição inicial, na cor do jogador e com o número dela em cima. As posições vazias têm uma bandeira esmaecida.

## Renomear <!-- #rename -->

Dá à posição selecionada (a sua ou a de um general da IA) um nome para esta partida. Abre-se uma caixa: digite o nome e depois **OK** ou Enter; **Cancelar** ou Esc mantém o antigo. Um nome vazio traz de volta o nome próprio da posição.

## Escolher retrato <!-- #select-portrait -->

Com a sua própria posição selecionada: percorre os retratos para você. O retrato só aparece nesta sala, não durante o jogo.

> wkbai: a sala do original tem as mesmas posições, cores, equipes e níveis, e também Renomear e Escolher retrato. O mapa com as bandeiras de partida e a IA em Lua são do próprio wkbai.
