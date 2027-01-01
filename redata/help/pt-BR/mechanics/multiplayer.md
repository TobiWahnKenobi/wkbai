---
title: Multijogador
order: 210
translation-of: cc8760a46149
---

# Multijogador <!-- #multiplayer -->

As regras de uma partida multijogador são as mesmas de uma escaramuça. Esta página trata do que muda quando se joga com outras pessoas. Para saber como criar uma partida ou entrar em uma, veja [as telas do multijogador](help:ui/frontend/multiplayer).

## O anfitrião <!-- #the-host -->

- **Cada computador processa o jogo** (lockstep, ligado por padrão: [Criar partidas em lockstep](../options/online.md#host-games-in-lockstep)). As ordens de todos vão para o anfitrião, que as repassa a cada computador em turnos, com uma fração de segundo de antecedência. Assim, todos as executam no mesmo momento e chegam à mesma partida. O tráfego é pequeno: cerca de 1 kB por segundo numa partida de seis com generais da IA.
- **A verificação:** a cada poucos passos, o anfitrião compara a partida dele com a de cada convidado. Se a de um convidado for diferente, ele sai da partida (um general da IA joga no lugar dele) e pode [entrar de novo](#during-the-game) logo em seguida; os outros continuam jogando.
- **Com a opção desligada,** o jogo roda só no computador do anfitrião. Os outros enviam suas ordens para lá e recebem de volta o que acontece (7 a 9 kB por segundo na mesma partida).
- **Quando o anfitrião sai** de uma partida em andamento, ela termina, e cada convidado a salva (`saved\Save_Games\Host left <date time>.sav`). Um deles pode criar uma partida com esse jogo salvo no menu Multijogador, e os outros entram de novo. Quando o anfitrião sai de uma partida que já acabou, ela simplesmente termina.
- **Até 8 jogadores**, somando pessoas e generais da IA.
- **Cada jogador comanda só o próprio lado:** um convidado não pode dar ordens, excluir nem construir com as unidades e construções de outro jogador.
- **Quem salva é o anfitrião** (e os convidados, quando o anfitrião sai). Carregar uma partida multijogador salva abre a sala dela: cada jogador salvo fica com o convidado de mesmo nome ou é distribuído pelo anfitrião; os que ninguém assume são jogados por generais da IA.
- **Os generais da IA do anfitrião:** os generais que o anfitrião criou no [Editor de generais da IA](help:ui/frontend/generaleditor) são enviados a todos os convidados para a partida (os arquivos dos convidados não mudam). O jogo salvo os guarda, por isso uma partida carregada usa os generais com que começou, mesmo num computador que não os tenha. O arquivo de um general com mais de 4 MB (um general editado tem poucos kB) não é enviado; o registro do anfitrião diz qual é, e os convidados usam os seus.
- **O modo de trapaça** nunca está disponível com convidados.

## Antes de começar <!-- #before-the-start -->

- Cada pessoa precisa escolher uma cor só sua e clicar em Pronto.
- As equipes, Permitir diplomacia e Reconhecimento em equipe definem as relações ([diplomacia](diplomacy.md)).
- **Portos** só aparecem quando nenhum general da IA joga ([navios](naval.md)).
- **Senha** e **Trancar servidor** mantêm estranhos do lado de fora: um servidor trancado recusa novos convidados; quem já está dentro fica.

## Durante a partida <!-- #during-the-game -->

- **Bate-papo:** Enter (ou Tab) abre uma linha para todos; Tab dentro da linha muda para só os seus aliados ([Bate-papo](../ui/hud/chat.md#typing-a-message)).
- **Quando um jogador sai:** com *A IA assume o lugar de quem sair* (ligado por padrão), um general da IA aleatório assume a cidade e o exército daquele jogador, e todos são avisados. Sem isso, o lado do jogador fica parado.
- **Entrar numa partida em andamento:** um convidado que se conecta mais tarde pode assumir um jogador controlado por uma IA (ou um cujo dono saiu) ou assistir. Ele recebe a partida como ela está e alcança os outros em poucos segundos.
- **Todos começam juntos:** o relógio fica parado até o anfitrião e todos os convidados que jogam terem carregado o mapa, por isso a partida começa na hora inicial para todos. O anfitrião espera o próprio carregamento o tempo que for preciso e, depois disso, espera um convidado por até 3 minutos.
- **Espera:** quando o computador ou a conexão de um convidado segura a partida por mais de um segundo, todos veem “Aguardando <nome>…” com os segundos. Depois de um minuto, esse convidado sai da partida, como acontece com aquele cuja partida é diferente. Um convidado que não recebe nada do anfitrião vê “Aguardando o anfitrião…”. Se o computador de um convidado não enviar absolutamente nada por 15 segundos durante a partida, o anfitrião o desconecta.
- **Desconectado ou retirado:** um convidado que foi tirado da partida ou perdeu a conexão vê uma janela que explica o motivo, com **Entrar de novo** (na mesma partida) e **Menu principal**. Uma partida interrompida para todos só oferece **Menu principal**.
- **Espectadores** (se o anfitrião permitir, até um número definido) veem o mapa inteiro e as estatísticas de todos os jogadores, mas não podem agir. O anfitrião pode mandá-los para um [servidor de retransmissão](../multiplayer/spectator-relay.md), que mostra a partida com alguns minutos de atraso, para que o que eles veem não ajude nenhum jogador. Eles leem o bate-papo dirigido a todos (não o dos aliados); o que escrevem vai só para os outros espectadores ([Bate-papo dos espectadores](../ui/hud/chat.md#spectators-chat)).
- **O anfitrião confere as ordens dos convidados:** uma ordem para um lugar que não pode existir no mapa (movimento, construção, patrulha, ponto de encontro) é recusada, assim como um ponto de encontro numa unidade ou construção que não existe. Se um convidado envia muito mais mensagens do que um jogador conseguiria, o excesso é descartado; picos curtos, como dar uma ordem a uma seleção grande, não são problema. Um convidado só pode responder às janelas de texto do jogo que foram mostradas a ele e só pode encerrar os percursos de câmera que viu. Em todos os casos, a partida é a mesma em todos os computadores.
- **Valem as opções do anfitrião:** uma opção que muda o funcionamento do jogo, como [Formações mistas melhoradas](../options/controls/mouse.md#improved-mixed-formations), vale para todos os convidados como está no anfitrião. A configuração do convidado não é alterada; ela volta a valer nas partidas dele.
- **Jogadores derrotados** podem ficar e assistir. Eles passam a ver tudo, e o que escrevem no bate-papo só chega a quem também assiste, para que não possam contar aos jogadores o que veem.

## Mods e versões <!-- #mods-and-versions -->

- Todos precisam de um wkbai compatível. O anfitrião escolhe o rigor: a mesma versão de rede, a mesma versão do programa (padrão) ou uma cópia idêntica. A versão de rede precisa ser a mesma em todos os casos e muda quando partidas do wkbai antigo e do novo já não seriam iguais; um convidado com outra versão é recusado e informado das duas versões. Ela mudou desde a 0.9.2, portanto este wkbai não joga online com a 0.9.2 ou anteriores. A regra mais simples: todos instalam a mesma versão.
- **O mapa**: um convidado que não tem o mapa do anfitrião (uma das pastas de mapa do próprio wkbai), ou que tem um diferente com o mesmo nome, baixa a cópia do anfitrião na sala; assim, todos os computadores usam o mesmo mapa. Veja [entrar numa partida](../ui/frontend/multiplayer/guest.md#the-hosts-map). Na primeira vez que um computador carrega uma partida, ele cria as [transições do solo](../ui/editor/map-format.md#generated-transitions), o que pode demorar um pouco; a tela de carregamento mostra uma contagem, e os convidados continuam conectados ao anfitrião enquanto isso.
- **Mods que mudam as regras** (conjunto de regras, mapas, níveis) precisam ser iguais aos do anfitrião, a menos que ele envie os seus aos convidados para a partida. Mods que só mudam a aparência ou os sons são livres. O anfitrião também pode não permitir mods ou permitir só os dele. Veja [mods](mods.md#mods-in-multiplayer). Um arquivo de mod, IA ou mapa enviado que tenha o nome de um dispositivo do Windows (`CON`, `NUL`, `COM1.lua` e semelhantes) é deixado de fora, e os mods de um anfitrião podem ter no máximo 100000 arquivos.

> **wkbai.** O serviço GameSpy do original acabou há muito tempo. O wkbai tem o próprio serviço de busca de partidas e o próprio protocolo de rede, por isso não joga com o jogo original. O lockstep, a entrada em partidas em andamento, os espectadores, a IA que assume jogadores e a verificação de versão são recursos do próprio wkbai.

![Uma sala multijogador com duas pessoas e um general da IA](shot:mech-multiplayer-lobby)
