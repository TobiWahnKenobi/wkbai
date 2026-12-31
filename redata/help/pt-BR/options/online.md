---
title: Online
order: 60
translation-of: f817e56c6665
---

# Online <!-- #online -->

Busca de partidas online: um servidor em que as partidas criadas aparecem para todos, para que jogadores fora da sua rede local possam encontrá-las e entrar nelas em [Multijogador > Buscar partidas](../ui/frontend/multiplayer/index.md#find-games). O wkbai usa um servidor Nakama (software livre da Heroic Labs), que qualquer pessoa pode hospedar; nenhum servidor oficial vem configurado. As partidas da sua rede local são encontradas sem nada disso.

Para hospedar seu próprio servidor, siga [Hospedar um servidor Nakama](../multiplayer/nakama-server.md). Para usar o de outra pessoa, peça ao dono o endereço e a chave e digite-os aqui.

As mudanças valem quando você clica em OK: o wkbai entra de novo no servidor com as novas configurações. Enquanto você é o anfitrião ou participa de uma partida pelo servidor, elas só valem depois que essa partida termina.

![A página Online](shot:options-online)

## Servidor Nakama <!-- #nakama-server -->

O endereço do servidor, com `https://` ou `http://` e a porta, se não for a usual. Por exemplo:

- `https://games.example.org`: um servidor com HTTPS na porta usual;
- `http://203.0.113.5:7350`: um servidor no PC de alguém, em casa (7350 é a porta própria do Nakama);
- `http://127.0.0.1:7350`: um servidor neste PC.

Vazio (o padrão): a busca de partidas online fica desligada, e Buscar partidas avisa disso. **Chave do servidor Nakama**, **Nome dele na lista de partidas** e **Partidas pelo servidor Nakama** ficam acinzentadas até haver um servidor.

O wkbai entra no servidor quando inicia e quando você altera estas configurações. Se a conexão com o servidor cair, ele entra de novo sozinho (tenta a cada 15 segundos) e volta a listar ali a partida que você criou. Os jogadores que estavam conectados pelo servidor precisam entrar de novo; os que estavam conectados diretamente continuam jogando. Se a entrada no servidor falhar, Buscar partidas mostra o motivo sob o título do servidor; [Problemas](../multiplayer/nakama-server.md#problems) explica as mensagens.

## Chave do servidor Nakama <!-- #nakama-server-key -->

A chave do servidor (a `socket.server_key` do Nakama), que o dono dele lhe dá. Digite-a exatamente. Vazio: `defaultkey`, a chave com que um servidor Nakama novo começa; um servidor configurado como mostra o [guia](../multiplayer/nakama-server.md#the-keys) tem a sua própria. A chave só diz qual é o servidor; não é uma senha, e todos os jogadores daquele servidor têm a mesma.

## Nome dele na lista de partidas <!-- #its-name-in-the-game-list -->

O título que as partidas do servidor recebem em Buscar partidas e o nome do servidor na linha [Oferecer em](../ui/frontend/multiplayer/host.md#offer-on) do anfitrião, com até 40 caracteres. Só você o vê; portanto, escolha o nome que quiser, por exemplo o da sua comunidade. Vazio: “Nakama”.

## Partidas pelo servidor Nakama <!-- #games-through-the-nakama-server -->

Por onde passa o tráfego de rede de uma partida depois que você a encontra:

- **Se a direta falhar** (o padrão): os computadores se conectam diretamente; se isso não funcionar em cerca de nove segundos (alguns roteadores bloqueiam), o tráfego da partida passa pelo servidor Nakama.
- **Sempre:** sempre pelo servidor. Mais lento, mas funciona atrás de qualquer roteador.
- **Nunca:** só diretamente. Quando não há conexão direta, não é possível entrar.

A configuração do anfitrião não importa aqui: quem decide é a do jogador que entra. As partidas retransmitidas põem todo o tráfego no servidor; por isso, o dono pode pedir que você mantenha **Se a direta falhar**.

## Servidor STUN (endereço público) <!-- #stun-server-public-address -->

Um servidor que informa ao seu computador o endereço público dele na internet, para que o outro jogador possa alcançá-lo diretamente: `host:port`. Vazio: `stun.l.google.com:19302`. Digite `none` para não usar nenhum. Ele só é consultado quando você cria uma partida ou entra numa pelo servidor Nakama.

Um servidor configurado com o [guia](../multiplayer/nakama-server.md#6-start-it) pode ter seu próprio servidor STUN: nesse caso, digite o nome dele com a porta 3478, por exemplo `games.example.org:3478`. Sem um endereço público, conexões diretas entre duas redes domésticas raramente funcionam, e a partida passa pela retransmissão.

## Criar partidas em lockstep <!-- #host-games-in-lockstep -->

O texto da opção é “Criar partidas em lockstep (cada computador processa o jogo)”. Ligado (o padrão): nas partidas que você cria, cada computador processa o jogo a partir das ordens que você repassa, e você compara os jogos enquanto eles correm ([o anfitrião](../mechanics/multiplayer.md#the-host)). Usa cerca de um sétimo do tráfego. Desligado: o jogo roda só no seu computador e é enviado aos convidados, como faziam as versões anteriores do wkbai. Vale para as partidas que você cria; quando você entra numa, decide a configuração do anfitrião.

## Gravar as partidas multijogador em que eu entrar (lockstep) <!-- #record-the-multiplayer-games-i-join-lockstep -->

Ligado: toda partida em lockstep em que você entra é gravada no seu computador, em `saved\Recordings`, mesmo quando o anfitrião não grava. Desligado (o padrão): você só grava quando o anfitrião grava ([gravações](../mechanics/saves-and-replays.md#recordings)). Uma partida em que você entra mais tarde é gravada a partir do momento em que você entrou.

## Servidor de retransmissão <!-- #spectator-relay -->

O endereço do [servidor de retransmissão](../multiplayer/spectator-relay.md) ao qual as partidas que você cria mandam os espectadores, quando a sala diz **Espectadores: pela retransmissão**: `host` ou `host:port` (a porta própria dele é 1235). Vazio (o padrão): nenhum, e os espectadores só podem assistir como convidados seus.

## Chave do servidor de retransmissão <!-- #spectator-relay-key -->

A chave que o operador do servidor de retransmissão lhe dá, exibida como asteriscos. Vazio: nenhuma, para um servidor que aceita qualquer anfitrião. Um servidor que tem chave recusa anfitriões com uma chave errada; nesse caso, a sua sala avisa.

## Dicas <!-- #tips -->

- As configurações ficam no arquivo de configurações, em `matchmaking` (as do servidor de retransmissão, em `spectatorRelay` e `spectatorRelayKey`).
- Para ter seu próprio servidor Nakama: [Hospedar um servidor Nakama](../multiplayer/nakama-server.md), passo a passo.

> wkbai: o jogo online do original passava pelo GameSpy, que não existe mais. Este é próprio do wkbai.
