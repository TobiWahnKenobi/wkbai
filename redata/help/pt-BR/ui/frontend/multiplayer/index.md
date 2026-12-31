---
title: Multijogador
order: 55
translation-of: 306fee31b5f6
---

# Multijogador <!-- #multiplayer -->

Jogue com outras pessoas pela rede local ou pela internet. Aqui você cria uma nova partida em um mapa, continua um jogo salvo com outras pessoas, entra em uma partida pelo endereço ou escolhe uma na lista de partidas oferecidas.

![A tela Multijogador, aba Buscar partidas](shot:frontend-multiplayer-games)

## As abas <!-- #the-tabs -->

- **Nova partida:** crie uma nova partida em um mapa.
- **Carregar jogo:** crie uma partida com um jogo salvo, para continuá-lo.
- **Buscar partidas:** as partidas que outros criaram, para você entrar em uma.

## Nova partida <!-- #new-game -->

A lista de mapas, como na [sala de escaramuça](../skirmish/settings.md#the-map-list). Escolha um, digite seu nome e clique em **Criar**.

![A tela Multijogador, aba Nova partida](shot:frontend-multiplayer)

## Carregar jogo <!-- #load-game -->

Os jogos salvos. Escolha um e clique em **Criar**: abre-se a [sala do jogo salvo](mpload.md), onde você decide quem joga com cada um dos jogadores salvos.

## Buscar partidas <!-- #find-games -->

As partidas oferecidas, agrupadas por onde foram encontradas: primeiro a rede local, depois cada serviço online de busca de partidas, com o nome dele. O título de cada grupo avisa quando um serviço está desligado, ainda fazendo login ou falhou, e por quê. A lista se atualiza a cada cinco segundos. Um serviço online precisa de um servidor Nakama: veja [Hospedar um servidor Nakama](../../../multiplayer/nakama-server.md).

Cada partida mostra:

- **Partida:** o nome dela.
- **Mapa:** o mapa em que se joga.
- **Jogadores:** os jogadores que estão nela e os lugares que ela tem; “+n assistindo” quando espectadores podem entrar.
- **Tranca:** “trancada” quando ela exige senha.
- **Mods:** os mods do anfitrião, em verde quando os seus combinam, em vermelho quando não. “outra versão” quando o anfitrião usa outra versão do wkbai.
- **Ping:** quanto tempo uma mensagem leva até o anfitrião e de volta.
- A última coluna: **sala** (ainda não começou) ou **em andamento** (você ainda pode entrar em uma partida em andamento se houver um lugar livre, ou assistir).

Não dá para entrar em uma partida em cinza; quando você a seleciona, o motivo aparece embaixo na tela. Dê um clique duplo em uma partida para entrar nela.

## Ocultar cheias e Ocultar trancadas <!-- #hide-full-and-hide-locked -->

Os dois botões redondos acima da lista deixam de fora as partidas sem lugar livre e as que exigem senha.

## Atualizar <!-- #refresh -->

Busca partidas na hora, sem esperar a próxima atualização de cinco segundos.

## Nome <!-- #name -->

Seu nome para os outros jogadores, com até 24 caracteres. Fica guardado para a próxima vez. É preciso ter um para criar uma partida ou entrar em uma. O anfitrião guarda o nome de cada convidado sem quebras de linha nem outros caracteres de controle e sem espaços no começo ou no fim; um caractere que não é texto válido (de um programa com defeito ou alheio) aparece como “?”, tanto nos nomes quanto no bate-papo.

## Endereço do anfitrião <!-- #host-address -->

O endereço do computador em que você quer entrar: um nome ou endereço IP, com `:port` quando o anfitrião não usa a porta habitual, 1234 (por exemplo, `192.168.1.20` ou `example.org:1240`). Os espaços são ignorados. Fica guardado para a próxima vez; Enter neste campo entra na partida.

## Senha <!-- #password -->

**Ao criar:** a senha que os convidados precisam informar para entrar (vazia: qualquer um pode entrar). **Ao entrar:** a senha do anfitrião. Ela aparece como asteriscos.

## Criar <!-- #create -->

Cria uma partida: na aba Nova partida, abre-se a [sala do anfitrião](host.md) com o mapa escolhido; na aba Carregar jogo, a [sala do jogo salvo](mpload.md). Exige um nome e um mapa ou jogo salvo escolhido. Não aparece na aba Buscar partidas.

## Entrar por endereço IP <!-- #join-ip-address -->

Entra na partida que está no endereço do anfitrião; a [sala do convidado](guest.md) se abre e faz a conexão.

## Entrar na partida <!-- #join-game -->

Na aba Buscar partidas: entra na partida selecionada (com a senha, se houver). Fica cinza quando não dá para entrar na partida.

## Voltar <!-- #back -->

Volta ao [menu principal](../main.md).

## Dicas <!-- #tips -->

- Em uma rede local, as partidas aparecem sozinhas em Buscar partidas; não é preciso digitar um endereço.
- Para criar uma partida pela internet sem um serviço de busca de partidas, a porta 1234 (UDP) precisa chegar ao seu computador; talvez seja preciso redirecioná-la no roteador.
- O serviço online de busca de partidas é configurado na página de [opções Online](../../../options/online.md).

> wkbai: o multijogador do original funcionava pelo GameSpy, que já não existe há muito tempo. O do wkbai tem jogo em rede próprio, uma lista de partidas locais, busca online opcional, senhas, espectadores e a entrada em partidas em andamento.
