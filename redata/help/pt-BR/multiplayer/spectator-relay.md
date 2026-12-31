---
title: O servidor de retransmissão
order: 62
parent: options
translation-of: 19e05ce0d9c1
---

# O servidor de retransmissão <!-- #the-spectator-relay -->

Um servidor de retransmissão é um pequeno programa, `wkbai-relay`, que repassa uma partida aos espectadores. O anfitrião envia a partida uma vez ao servidor de retransmissão, e este a envia a cada espectador, até 200. A conexão e o computador do anfitrião não têm mais trabalho com 200 espectadores do que com um.

O servidor de retransmissão mostra a partida **com atraso**: de início, de dois minutos. Assim, um jogador não pode abrir uma segunda cópia do wkbai como espectador, nem perguntar a um amigo que assiste, para ver onde o inimigo está agora.

## Assistir por um servidor de retransmissão <!-- #watching-through-a-relay -->

Na sala do anfitrião, com **Permitir espectadores** ligado, o botão ao lado de **no máximo** escolhe onde os espectadores assistem:

- **Espectadores: como convidados** (de início): eles entram na partida do anfitrião como os convidados, até 12. Veem a partida ao vivo.
- **Espectadores: pela retransmissão**: eles assistem no servidor de retransmissão definido em [Opções > Online](../options/online.md#spectator-relay) do anfitrião, até 200, e com **o atraso**. Os convidados do anfitrião não podem então assistir; a tela de lugares do anfitrião os manda para o servidor de retransmissão.

Quando a partida começa, o computador do anfitrião se conecta ao servidor de retransmissão e põe a partida nele. Se não consegue alcançá-lo, a partida segue sem ele, e o anfitrião tenta de novo a cada 10 segundos. Se ele está lotado, o anfitrião tenta de novo um minuto depois; se o ID de partida pedido ainda está em uso ali (uma revanche com o mesmo ID enquanto a última partida ainda cumpre o atraso), o anfitrião tenta de novo quando essa partida acabar; se ele recusa a partida de vez (uma chave de retransmissão errada), o bate-papo do anfitrião diz por quê, e a partida segue sem espectadores. Um servidor de retransmissão que não responde ou recusa é mencionado uma vez no bate-papo do anfitrião, e não a cada tentativa (o registro traz todas elas). A partida dos jogadores nunca espera pelo servidor de retransmissão: nem para encontrá-lo, nem para se despedir; no fim da partida, o anfitrião espera no máximo 4 segundos por um que não responde.

## O atraso <!-- #the-delay -->

**Atraso: 120 s** (de início): quanto os espectadores ficam atrás dos jogadores. Clique para passar por 0, 30, 60, 120, 180, 300 e 600 segundos. Com 0, um espectador vê a partida ao vivo, e a sala avisa disso.

O computador do anfitrião retém a partida por esse tempo antes de enviar qualquer coisa ao servidor de retransmissão. Assim, nem quem mantém esse servidor vê a partida ao vivo. Quando a partida acaba, ou o anfitrião sai dela para o menu, ele envia os últimos minutos de uma vez, e o servidor de retransmissão os segura pelo resto do atraso: os espectadores também veem o final.

## Assistir <!-- #watching -->

Um espectador pode assistir a uma partida em um servidor de retransmissão de três maneiras:

- Em **Multijogador > Buscar partidas**, selecione uma partida em andamento que diga “(retransmissão)” na coluna dos jogadores e clique em **Assistir à partida**.
- Entre na partida do anfitrião: a tela de lugares mostra **Assistir pela retransmissão** em vez de **Assistir à partida**.
- Digite `relay address/game id/host key` (o endereço do servidor de retransmissão, o ID da partida e a chave do anfitrião) em **Endereço do anfitrião** (por exemplo `relay.example.org/k7mq2xpa/3f9c0a5e71b2d4c86e10`) e clique em **Assistir (retransmissão)** ou pressione Enter. O bate-papo do anfitrião mostra a linha inteira quando a partida está no servidor de retransmissão (“para assistir, use …”): passe-a adiante como está.

Se a partida tem uma senha para espectadores, digite-a antes em **Senha**. Se o anfitrião envia os seus mods aos convidados (**Mods: o anfitrião envia os seus**), o servidor de retransmissão também os envia aos espectadores, só para aquela partida, como o anfitrião faz com um convidado. Fica de fora um arquivo cujo nome o Windows reserva a um dispositivo (`CON`, `NUL`, `COM1.lua` e semelhantes) ou que o Windows não consegue criar, e não se aceitam mais de 100000 arquivos de uma partida. O seu computador carrega a partida como estava alguns minutos atrás e recupera o tempo perdido. Depois, segue no ritmo da partida, sempre com o atraso. Os espectadores veem o mapa inteiro e as estatísticas de todos os jogadores, como quaisquer outros espectadores. O que escrevem chega apenas aos outros espectadores do servidor de retransmissão. Eles não podem dar ordens: o servidor de retransmissão não repassa nada de um espectador ao anfitrião.

Se o servidor de retransmissão recusa um espectador, o computador deste sempre diz por quê antes de parar: uma senha errada, uma partida que não existe no servidor (talvez ainda não tenha começado), o anfitrião ausente por um momento, outra versão do jogo, nenhum lugar de espectador livre, tentativas ou conexões demais a partir de um mesmo endereço, ou um mapa próprio do anfitrião maior do que o servidor aceita (instale o mapa e tente assistir de novo).

Durante a partida, a cópia do espectador é comparada com a do anfitrião. Se alguma vez for diferente (“fora de sincronia com o anfitrião”), clique em **Entrar de novo**.

Se a conexão do anfitrião com o servidor de retransmissão cai, este guarda a partida por um minuto, e o jogo do anfitrião a põe de volta sozinho. Os espectadores são então avisados para entrar de novo (“o servidor de retransmissão perdeu o anfitrião por um momento”): assista outra vez da mesma forma.

Um espectador cuja conexão é lenta demais para acompanhar a partida é desconectado e avisado disso (“sua conexão com o servidor de retransmissão foi lenta demais para esta partida”).

O que um servidor de retransmissão envia tem limites, para que um com defeito ou mal-intencionado não possa inundar um anfitrião ou um espectador: a mensagem de boas-vindas, o nome, o anfitrião e o mapa da partida e os nomes dos jogadores são cortados em 100 caracteres (o nome de um mod, em 200), não se aceitam mais de 1000 mods, e as linhas dele aparecem 300 de uma vez e depois no máximo 100 por segundo. Um mapa oferecido com um caminho absurdamente longo é deixado de fora.

## A chave do anfitrião <!-- #the-hosts-key -->

O computador do anfitrião cria uma chave própria para cada partida e assina com ela as suas verificações da partida. Só o anfitrião tem essa chave; por isso, um servidor de retransmissão não pode mostrar aos espectadores outra partida, nem alterar esta, sem que os computadores deles percebam. O servidor de retransmissão nunca decide qual é a chave do anfitrião: o computador de um espectador fica sabendo dela por fora, por Buscar partidas, pela tela de lugares do anfitrião ou pela última parte do endereço digitado (`/host key`).

Se o computador de um espectador descobre que a partida não é a do anfitrião, para de assistir e avisa (“não é a partida do anfitrião”). Se o servidor de retransmissão deixa de repassar as verificações assinadas pelo anfitrião, ele também para, depois de cerca de 20 segundos. Digitado sem a parte `/host key`, o endereço ainda funciona, mas a partida é então só tão confiável quanto o servidor de retransmissão: o bate-papo avisa disso.

## Senhas <!-- #passwords -->

O anfitrião tem duas senhas na tela Multijogador:

- **Senha**: a que os jogadores precisam dar. Vazia: qualquer um pode jogar.
- **Espectadores**: a que os espectadores precisam dar (vazia: a mesma de Senha). Um convidado que dá esta, e não a dos jogadores, só pode assistir: não recebe posição na sala nem lugar em uma partida em andamento. Isso vale nos dois modos.

O servidor de retransmissão nunca recebe a senha, só um valor de verificação calculado a partir dela, e o computador de um espectador prova que conhece a senha sem enviá-la.

## As configurações do anfitrião <!-- #the-hosts-settings -->

Em [Opções > Online](../options/online.md#spectator-relay):

- **Servidor de retransmissão**: o endereço dele, com `:port` se a porta não for 1235. Os espectadores o recebem como você o escreve: com `localhost` ou um endereço da sua própria rede (como `192.168.1.5`), só os computadores dali podem assistir, e o seu bate-papo avisa.
- **Chave do servidor de retransmissão**: a chave que o operador dele lhe dá. Um servidor sem chave aceita qualquer anfitrião.

## Hospedar um servidor de retransmissão <!-- #running-a-relay -->

O `wkbai-relay` funciona no Windows, no Linux e no macOS e não precisa de nenhum arquivo do jogo. No Windows, ele vem com o wkbai; para Windows (x64, ARM), Linux (x86_64, arm64; Ubuntu 22.04, Debian 12 ou mais novo) e macOS (um só programa para Apple silicon e Intel, macOS 11 ou posterior), o GitHub do wkbai o compila à parte, como um download que não exige instalar mais nada (um .zip para o Windows, um .tar.gz para o Linux e o macOS, cada um com o programa e as suas licenças). Inicie-o com:

```
wkbai-relay --port 1235 --key <a long random text>
```

ou ponha as configurações em `relay.json`, na pasta em que você o inicia ou ao lado do próprio programa (assim ele as encontra também como serviço):

```
{ "port": 1235, "key": "<a long random text>", "maxGames": 50,
  "maxSpectators": 1000, "maxSpectatorsPerGame": 200, "connectionsPerAddress": 4,
  "maxMapMB": 256, "maxModMB": 256, "maxGameMB": 256, "maxTotalMB": 4096,
  "snapshotAgeSeconds": 300, "hostReturnSeconds": 60, "logLinesPerMinute": 30 }
```

`maxMapMB`: o maior mapa próprio do anfitrião que o servidor de retransmissão guarda para os espectadores que não o têm; quem não tem um maior do que isso é avisado para instalá-lo. `maxModMB`: o mesmo para os mods do anfitrião. `maxGameMB`: o máximo que o servidor guarda do andamento de uma partida (uma partida real precisa de poucos MB por hora); uma que envia mais termina no servidor, e os espectadores dela ficam sabendo por quê. `maxTotalMB`: o máximo que ele guarda de todas as suas partidas juntas, para que caibam na memória do computador: com 7/8 disso em uso, novas partidas são recusadas (“Retransmissão lotada”) até que algumas terminem; acima do limite, um novo mapa ou novos mods não são guardados (os espectadores são avisados para instalá-los), e a partida que mais ocupa com o seu andamento termina.

`snapshotAgeSeconds` (`--snapshot-age`): quando chega um espectador e a cópia da partida guardada no servidor é mais velha do que isso, ele pede uma nova ao anfitrião, para que o espectador alcance a partida mais cedo. `hostReturnSeconds` (`--host-return`): por quanto tempo o servidor guarda uma partida cuja conexão com o anfitrião caiu, à espera de que ele volte; depois, a partida termina.

`wkbai-relay --help` lista as opções e todas as configurações do `relay.json`, com o intervalo e o valor padrão; o programa recusa uma opção que não conhece, uma configuração do tipo errado ou fora do intervalo (os limites, no máximo 4095; os segundos, no máximo 86400) e um arquivo de `--config`, ou um `relay.json` ao lado dele, que não consegue ler, e diz por quê. As primeiras linhas mostram qual versão é (o commit a partir do qual foi compilado) e todas as configurações em uso, de modo que você vê que o `relay.json` foi lido; `wkbai-relay --version` mostra só a primeira. Um nome no `relay.json` que ele não conhece é informado e ignorado. No macOS, um programa baixado com um navegador pode ser barrado como de um desenvolvedor não identificado: `xattr -d com.apple.quarantine wkbai-relay` permite que ele seja executado.

Ele precisa da porta UDP 1235 (ou da sua) aberta. Dê a chave só aos anfitriões que podem usar o seu servidor de retransmissão; sem chave, qualquer pessoa pode pôr partidas nele. Ele escreve no console o que acontece: partidas registradas e terminadas, espectadores que chegam e saem, recusas, espectadores com conexão lenta demais para a partida (eles são avisados) e, uma vez por minuto, cada partida com a memória que ocupa no servidor (ao lado de `maxGameMB`). O que as conexões de um mesmo endereço IP fazem (recusadas, assistindo, saindo) é escrito em no máximo `logLinesPerMinute` linhas por minuto, e o que fazem as partidas hospedadas a partir desse endereço, em outras tantas, para que ninguém possa encher o seu disco conectando-se sem parar; o resto é contado em uma linha por minuto. Ctrl+C ou Ctrl+Break o encerra, e no Windows também fechar a janela dele: antes, ele avisa aos espectadores que o servidor de retransmissão está sendo desligado.

`wkbai-relay --new-key` mostra uma boa chave (32 letras e algarismos aleatórios) para copiar no `relay.json`; uma chave com menos de 16 caracteres funciona, mas o programa avisa que ela pode ser adivinhada. Ponha a chave no `relay.json`, e não na linha de comando: outros usuários da máquina conseguem ver a linha de comando de um programa, mas não um arquivo que só você pode ler.

### Como serviço no Linux <!-- #as-a-service-on-linux -->

Para que ele inicie com o servidor e volte se parar, dê a ele um usuário próprio e uma unidade do systemd, `/etc/systemd/system/wkbai-relay.service` (aqui, o programa e o seu `relay.json` estão em `/opt/wkbai-relay`):

```
[Unit]
Description=wkbai spectator relay
After=network-online.target
Wants=network-online.target

[Service]
ExecStart=/opt/wkbai-relay/wkbai-relay
User=wkbai-relay
Restart=on-failure

[Install]
WantedBy=multi-user.target
```

```
sudo useradd --system --no-create-home wkbai-relay
sudo chown wkbai-relay /opt/wkbai-relay/relay.json
sudo chmod 600 /opt/wkbai-relay/relay.json
sudo systemctl enable --now wkbai-relay
journalctl -u wkbai-relay -f
```

Ele encontra o `relay.json` ao seu lado. `systemctl stop` avisa aos espectadores que o servidor de retransmissão está sendo desligado e o encerra em poucos segundos; `journalctl -u wkbai-relay -f` acompanha o que ele escreve. Com usuário próprio, ele não pode abrir uma porta abaixo de 1024; para usar uma, acrescente `AmbientCapabilities=CAP_NET_BIND_SERVICE` em `[Service]`.

O programa pede buffers de rede de 4 MB, para que rajadas a muitos espectadores não se percam; o Linux dá no máximo `net.core.rmem_max` e `net.core.wmem_max` (muitas vezes 208 kB), e o programa avisa disso ao iniciar. Para permitir isso, ponha `net.core.rmem_max = 4194304` e `net.core.wmem_max = 4194304` em `/etc/sysctl.d/90-wkbai-relay.conf` e execute `sudo sysctl --system`.

> wkbai: o servidor de retransmissão é do próprio wkbai.
