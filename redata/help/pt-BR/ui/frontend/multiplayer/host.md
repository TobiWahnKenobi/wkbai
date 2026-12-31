---
title: Criar uma partida
order: 10
translation-of: 20be6c3ceda5
---

# Criar uma partida <!-- #hosting-a-game -->

A sala do anfitrião é a [sala de escaramuça](../skirmish/index.md) com os convidados que entraram, um bate-papo e mais algumas configurações. A partida roda no computador do anfitrião; os computadores dos convidados a exibem e enviam as ordens deles.

![A sala do anfitrião com dois convidados](shot:frontend-mphost)

## Os convidados <!-- #the-guests -->

A lista ao lado da história do general, abaixo de “Jogador (seu nome, anfitrião)”: todos os convidados que entraram. Um convidado em uma posição aparece com o número dela e com **pronto** ou **não pronto**; um convidado sem posição aparece só com o nome. “Aguardando jogadores…” quer dizer que ninguém chegou ainda.

- **Dar uma posição a um convidado:** selecione uma posição na lista de posições iniciais e depois clique no convidado. Um convidado também pode ocupar uma posição livre (de um general da IA ou vazia) na própria tela.
- **Remover:** aparece no fim da linha sob o mouse; um clique desconecta esse convidado.

## Bate-papo <!-- #chat -->

Abaixo dos convidados: as mensagens da sala. Digite na linha de baixo e pressione Enter para enviar.

## Oferecer em <!-- #offer-on -->

A linha embaixo, à esquerda: onde a partida é oferecida. A rede local está sempre marcada. Você pode marcar também cada serviço online de busca de partidas que tiver configurado, para que a partida apareça nele; um serviço que não está pronto mostra a situação dele, e o mouse sobre ele mostra mais detalhes. Se um serviço perder a conexão, o wkbai faz login e oferece a partida de novo sozinho. Para configurar um serviço: as opções [Online](../../../options/online.md) e [Hospedar um servidor Nakama](../../../multiplayer/nakama-server.md).

## Jogadores agentes na partida <!-- #agent-players-in-the-game -->

Quando um convidado (ou você) deixa um programa jogar pelo controle por agente, uma linha amarela embaixo mostra os nomes, em todas as abas. Todos na sala a veem.

## As configurações do anfitrião <!-- #the-hosts-settings -->

Na [aba Configurações](../skirmish/settings.md), o anfitrião tem também estas:

## Trancar servidor <!-- #lock-server -->

Ligado: nenhum outro convidado pode entrar. Quem já está na sala fica. Criar uma nova partida destranca.

## A IA assume o lugar de quem sair <!-- #ai-takes-over-players-who-leave -->

Ligado de início: quando um convidado sai de uma partida em andamento, um general da IA assume o lado dele, com “ (IA)” depois do nome. Outro convidado pode ocupar esse lugar mais tarde. Desligado: ninguém mais joga com esse lado.

## Permitir espectadores <!-- #allow-spectators -->

Desligado de início. Ligado: convidados sem posição podem assistir à partida, e convidados podem entrar em uma partida em andamento para assistir. **no máximo** define quantos: de 1 a 12, de início 4 (até 200 pela retransmissão). Os espectadores veem o mapa inteiro e leem as mensagens dirigidas a todos os jogadores; o que eles escrevem vai só para os outros espectadores.

**Espectadores: como convidados** ou **pela retransmissão** escolhe onde eles assistem: como seus convidados, ao vivo, ou em um [servidor de retransmissão](../../../multiplayer/spectator-relay.md), que lhes mostra a partida com atraso (**Atraso**) e os atende no lugar do seu computador. Com a senha **Espectadores**, na tela Multijogador, as pessoas podem assistir sem poder jogar ([senhas](../../../multiplayer/spectator-relay.md#passwords)).

## Tempo de pausa <!-- #pause-time -->

**Pausa: 5 min para cada um** e **a cada 30 min** (de início): cada jogador, inclusive o anfitrião, pode pausar a partida por esse número de minutos a cada tantos minutos de tempo de jogo. Clique em qualquer um dos botões para percorrer as opções; com **Pausa: desligada**, ninguém pode pausar.

- O tempo conta para quem pausou. Qualquer um pode pressionar P para continuar, e isso não custa nada.
- Quando o tempo de pausa de um jogador acaba, a partida continua sozinha, e esse jogador só pode pausar de novo quando começar o próximo período. O tempo de jogo não corre durante a pausa; por isso, uma pausa longa nunca faz um período passar mais depressa.
- Se um jogador sai enquanto a partida está pausada por ele, ninguém fica esperando: a partida continua na hora.
- Quando a partida continua sozinha, o bate-papo de todos os jogadores diz por quê (“Anna já usou todo o seu tempo de pausa (5 min a cada 30): a partida continua” ou que Anna saiu durante a pausa).
- Durante a pausa, a linha abaixo do painel superior diz quem pausou e quanto lhe resta do tempo de pausa.
- A velocidade do jogo não pode ser mudada em uma partida multijogador: ela fica no normal, e as teclas + e − do teclado numérico não fazem nada.

## Mods <!-- #mods -->

Como devem ser os mods dos convidados (um clique passa para a próxima opção):

- **Mods: mesma lógica de jogo do anfitrião** (de início): os mods que mudam as regras precisam ser iguais aos seus; os que só mudam o visual ou os sons são livres.
- **Mods: o anfitrião envia os seus:** um convidado que não tem os seus mods de regras recebe de você os arquivos para esta partida e, depois, volta aos próprios mods.
- **Mods: nenhum permitido:** os convidados não podem ter nenhum mod.
- **Mods: só os do anfitrião:** os convidados só podem ter mods que você tenha ligados (ou os citados na configuração [`modAllowList`](../../../options/config-file.md#modallowlist)).

Um convidado que não atende à regra é recusado, com o motivo.

## Versões <!-- #builds -->

Qual wkbai os convidados precisam usar (um clique passa para a próxima opção):

- **Versões: todas com esta versão de rede:** qualquer wkbai que use a mesma versão de rede. É o mínimo necessário: um convidado com outra versão de rede é sempre recusado, com o motivo.
- **Versões: a mesma do anfitrião** (de início): a mesma versão que a sua, sem alterações.
- **Versões: só cópias idênticas à do anfitrião:** um programa idêntico ao seu, conferido por um desafio quando o convidado se conecta.

## Jogadores agentes <!-- #agent-players -->

**Jogadores agentes: permitidos** (de início) ou **proibidos**: se podem entrar convidados cuja partida é jogada por um programa, pelo [controle por agente](../../../options/agent-control.md).

## Iniciar <!-- #start -->

Inicia a partida quando todos os convidados têm uma posição (ou podem assistir) e estão prontos; veja [por que Iniciar está cinza](../skirmish/index.md#why-start-is-grey).

## Voltar <!-- #back -->

Fecha a sala e encerra a partida oferecida: todos os convidados são desconectados. Esc faz o mesmo.

## Dicas <!-- #tips -->

- O modo de trapaça nunca está disponível no multijogador.
- Para continuar uma partida multijogador salva, use a aba Carregar jogo da tela Multijogador; veja [a sala do jogo salvo](mpload.md).

> wkbai: Trancar servidor é do original. Os espectadores, a IA que assume o lugar de quem sai, a entrada em partidas em andamento e as verificações de mods e versões são do próprio wkbai.
