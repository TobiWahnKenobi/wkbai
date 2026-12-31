---
title: Entrar em uma partida
order: 20
translation-of: ef531a1ae859
---

# Entrar em uma partida <!-- #joining-a-game -->

A sala do convidado: o que o anfitrião preparou, o bate-papo e o seu lugar na partida. O anfitrião define o mapa e as regras; você escolhe uma posição, sua cor e sua equipe e avisa quando está pronto.

![A sala do convidado](shot:frontend-mpguest)

## Conexão <!-- #connection -->

A linha no alto: “Conectando a …” enquanto conecta, “Você entrou como” e o seu nome quando você já entrou ou, em vermelho, que não há conexão ou que o anfitrião recusou sua entrada e por quê (senha errada, nenhum lugar livre, mods ou versão que não combinam, partida trancada).

## A sala do anfitrião <!-- #the-hosts-lobby -->

O nome do mapa e, depois, uma linha por posição inicial: o número, o jogador, a cor, a equipe e “pronto” para cada convidado que já estiver. A sua linha aparece em laranja; o anfitrião e os outros convidados, em verde; os generais da IA, em amarelo; as posições vazias, em cinza.

Um clique em uma posição livre (de um general da IA ou vazia) a pede ao anfitrião. Se você trocar de posição, deixa de estar pronto.

Abaixo da lista: quanto tempo cada jogador pode pausar na partida do anfitrião (“Cada jogador pode pausar por 5 min a cada 30 min de jogo” ou “Não é possível pausar nesta partida”). A velocidade de uma partida multijogador é fixa. Veja [Tempo de pausa](host.md#pause-time).

## O mapa do anfitrião <!-- #the-hosts-map -->

Quando o anfitrião joga em um mapa que você não tem, ou em um mapa de mesmo nome mas diferente do seu, aparece uma pergunta: “Para jogar com este anfitrião, você precisa baixar o mapa …”, com o tamanho dele. **Baixar** busca a cópia do anfitrião; a linha no alto à direita mostra o andamento. **Cancelar** sai da sala.

A cópia baixada fica separada dos seus mapas (na pasta `netmaps` da sua pasta de usuário) e só é usada em partidas no mapa desse anfitrião: o seu mapa de mesmo nome continua como está. Ela é guardada para outras partidas e para as gravações delas (os últimos 16 mapas). A lista desses mapas é gravada por inteiro; assim, se o jogo travar ou faltar luz durante a gravação, ela fica como estava. Enquanto não tiver o mapa do anfitrião, você não pode avisar que está pronto nem ocupar um lugar em uma partida em andamento, e o anfitrião não pode iniciar. Quando você entra em uma partida já em andamento, primeiro vem o mapa e só depois a partida no estado em que está.

Se o mapa do anfitrião estiver danificado quando a partida carregar, seu computador o recusa com uma mensagem “Erro:” e o wkbai se fecha; ele nunca joga em um mapa com defeito.

## Sua cor e sua equipe <!-- #your-colour-and-team -->

Na sua linha, um clique na cor passa para a próxima cor, e um clique na equipe, para a próxima equipe (de 1 a 4, ou nenhuma). São pedidos: a sala do anfitrião os aplica, e você os vê um instante depois.

## Entrar em uma partida em andamento <!-- #joining-a-running-game -->

Quando a partida já começou, a lista mostra os lugares que você pode ocupar: os lados que um general da IA joga e aqueles cujo jogador saiu. Clique em um para jogar com ele. **Assistir à partida** (quando o anfitrião permite espectadores) faz você entrar como espectador; ao lado aparece o número de lugares de espectador livres. Quando os espectadores do anfitrião assistem por um [servidor de retransmissão](../../../multiplayer/spectator-relay.md), **Assistir pela retransmissão** leva você até lá: a partida é exibida com alguns minutos de atraso. Se você informou a senha dos espectadores, e não a dos jogadores, só pode assistir. “Não há lugar livre.” quer dizer que você só pode assistir ou que não pode entrar de jeito nenhum. Seu computador recebe a partida no estado em que está e a alcança em poucos segundos.

## Bate-papo <!-- #chat -->

A metade direita da tela: as mensagens da sala. Digite na linha de baixo e pressione Enter para enviar.

## Alistamento <!-- #army-enlistment -->

Em uma partida Valhalla: abre o seu painel [Alistamento](../skirmish/army.md) no lugar do bate-papo; clique de novo para voltar ao bate-papo. Seu exército é enviado ao anfitrião conforme você o muda.

## Pronto <!-- #ready -->

Avisa ao anfitrião que você está pronto; o botão passa então a dizer **Não pronto**, para você voltar atrás. O anfitrião só pode iniciar quando todos os convidados estiverem prontos.

## Voltar <!-- #back -->

Sai da sala da partida. Esc faz o mesmo.

> wkbai: a sala do convidado é do próprio wkbai; a do original funcionava pelo GameSpy.
