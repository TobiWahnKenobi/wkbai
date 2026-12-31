---
title: Hospedar um servidor Nakama
order: 61
parent: options
translation-of: f07ced25494c
---

# Hospedar um servidor Nakama <!-- #hosting-a-nakama-server -->

Este guia mostra passo a passo como manter o seu próprio servidor de lista de partidas para o jogo online do wkbai. Você só precisa dele se quiser que jogadores de fora da sua rede local encontrem as partidas uns dos outros em [Buscar partidas](../ui/frontend/multiplayer/index.md#find-games). As partidas da rede local são encontradas sem servidor nenhum.

O wkbai não vem com um servidor oficial. Qualquer pessoa pode manter um, para si, para os amigos ou para uma comunidade inteira. Depois, cada jogador informa o endereço dele na página de opções [Online](../options/online.md).

## O que o servidor faz <!-- #what-the-server-does -->

O wkbai usa o Nakama, um servidor de jogos da Heroic Labs. O Nakama é software livre sob a licença Apache-2.0. O wkbai não o inclui: você o baixa da Heroic Labs ao seguir este guia.

O servidor tem três tarefas:

- **Login:** cada wkbai faz login com um ID aleatório que cria na primeira vez (guardado em `matchmaking.json` na sua pasta de usuário, `%APPDATA%\wkbai`). O Nakama cria uma conta para ele. Não há cadastro nem senha.
- **A lista de partidas:** quem hospeda uma partida grava no servidor o anúncio dela (nome, mapa, jogadores, cadeado, mods, versão e endereços de rede) e o grava de novo a cada 20 segundos. Buscar partidas omite um anúncio que não é gravado há 60 segundos, porque o anfitrião já se foi.
- **Encontro e retransmissão:** quando você entra em uma partida, os dois computadores primeiro trocam seus endereços pelo servidor e tentam se conectar diretamente. Se isso não funciona em cerca de 9 segundos, os dados da partida passam pelo servidor (a retransmissão).

O wkbai não precisa de nada especial no servidor: nem módulo, nem scripts, nem placares; só o próprio Nakama com algumas configurações. O código-fonte do wkbai traz uma instalação pronta para isso, a pasta `server`. É essa pasta que este guia usa. O arquivo `SOURCE.txt`, ao lado do `wkbai.exe`, diz onde obter o código-fonte do wkbai.

## Escolha onde ele vai funcionar <!-- #choose-where-it-runs -->

| | Um servidor alugado (VPS) | O seu próprio PC |
|---|---|---|
| Bom para | um servidor usado por muita gente, sempre no ar | experimentar, alguns amigos, uma LAN party pela internet |
| Custo | uma pequena mensalidade (1 CPU e de 1 a 2 GB de memória bastam) | nada, mas o PC precisa ficar ligado |
| Endereço | um nome de domínio, com HTTPS | o seu endereço de internet e uma porta, sem HTTPS |
| Requer | um servidor Linux e um nome de domínio | o Docker Desktop e uma porta aberta no roteador |

Se você só quer ver como funciona, comece pelo [seu próprio PC](#way-b-on-your-own-windows-pc). Para um servidor de que outras pessoas dependam, use [um servidor alugado](#way-a-on-a-rented-server).

## Opção A: em um servidor alugado <!-- #way-a-on-a-rented-server -->

Aqui você instala o Nakama, o banco de dados dele (PostgreSQL), o Caddy (um servidor web que obtém um certificado HTTPS gratuito da Let's Encrypt) e, se quiser, um servidor STUN. Todos funcionam no Docker.

### 1. Alugue um servidor e um nome <!-- #1-rent-a-server-and-a-name -->

1. Alugue um pequeno servidor Linux em qualquer empresa de hospedagem. Estes passos supõem o Ubuntu 24.04 LTS (64 bits). Anote o endereço IP público dele.
2. Consiga um nome de domínio, ou um subdomínio de um que você já tenha, por exemplo `games.example.org`.
3. Nas configurações de DNS do domínio, acrescente para esse nome um **registro A** que aponte para o endereço IP do servidor (e um registro AAAA, se o servidor tiver um endereço IPv6). Pode demorar um pouco até o nome funcionar em todo lugar.

### 2. Instale o Docker <!-- #2-install-docker -->

Entre no servidor por SSH e execute o script de instalação do Docker, como a documentação dele mostra:

```sh
curl -fsSL https://get.docker.com -o get-docker.sh
sudo sh get-docker.sh
```

Verifique se funciona:

```sh
sudo docker run hello-world
```

Ele mostra uma breve saudação do Docker. O script também instala o Docker Compose (`docker compose`). Nos passos abaixo, ponha `sudo` antes de `docker`, a menos que tenha acrescentado o seu usuário ao grupo `docker`.

### 3. Abra o firewall <!-- #3-open-the-firewall -->

O servidor precisa destas portas abertas para a internet:

| Porta | Para quê |
|---|---|
| TCP 22 | SSH, para que você ainda possa entrar |
| TCP 80 | Caddy, para obter e renovar o certificado |
| TCP 443 | HTTPS: o login do wkbai, a lista de partidas e a conexão em tempo real |
| UDP 3478 | o servidor STUN, se você o usar (passo 6) |

Com o firewall do próprio Ubuntu:

```sh
sudo ufw allow 22/tcp
sudo ufw allow 80/tcp
sudo ufw allow 443/tcp
sudo ufw allow 3478/udp
sudo ufw enable
```

Muitas empresas de hospedagem também têm um firewall no painel de controle web. Abra ali as mesmas portas.

Nunca abra 7350, 7351 ou 5432 neste servidor: as portas do próprio Nakama e o banco de dados ficam do lado de dentro, e só o Caddy fala com a internet. Veja [As portas](#the-ports).

### 4. Obtenha a pasta server <!-- #4-get-the-server-folder -->

Copie a pasta `server` do código-fonte do wkbai para o servidor, por exemplo com o `git`:

```sh
git clone <the address of wkbai's source>
cd wkbai/server
```

Ou copie a pasta com qualquer ferramenta de transferência de arquivos (SFTP, `scp`) e entre nela com `cd`. Ela contém:

- `docker-compose.yml`: os quatro programas e como eles iniciam;
- `nakama.yml`: as configurações do Nakama para o wkbai;
- `Caddyfile`: o HTTPS para o seu domínio;
- `make_env.py`: grava as suas chaves;
- `README.md`: a mesma instalação, em resumo.

### 5. Crie as suas chaves <!-- #5-make-your-keys -->

```sh
python3 make_env.py games.example.org
```

Use o nome do seu próprio domínio. Isso grava ali ao lado um arquivo `.env` com o domínio e novas chaves aleatórias para tudo o que tem um valor padrão no Nakama (veja [As chaves](#the-keys)). Ele mostra o que os jogadores devem informar:

```
Players set, on the Options page (Online):
  Nakama server:      https://games.example.org
  Nakama server key:  wkbai-...
```

Guarde bem o `.env` e faça uma cópia dele em outro lugar. Se você o perder e criar chaves novas, todos os jogadores terão de informar a nova chave do servidor. O `make_env.py` nunca sobrescreve um `.env` existente.

### 6. Inicie <!-- #6-start-it -->

```sh
docker compose up -d
docker compose --profile stun up -d
```

A primeira linha inicia o Nakama, o PostgreSQL e o Caddy. A segunda inicia também o servidor STUN (coturn, só STUN). Ele é opcional, mas recomendado: informa aos jogadores o endereço público deles, de que a maioria das conexões diretas entre redes domésticas precisa. Sem um servidor seu, os jogadores usam um público.

Acompanhe o início do Nakama:

```sh
docker compose logs -f nakama
```

Ele está pronto quando o registro diz `Startup done`. Pressione Ctrl+C para parar de acompanhar; o servidor continua funcionando. Os contêineres iniciam sozinhos de novo depois que o servidor é reiniciado.

### 7. Verifique de fora <!-- #7-check-it-from-outside -->

Em qualquer computador:

```sh
curl https://games.example.org/healthcheck
```

A resposta é `{}`. Você também pode abrir esse endereço em um navegador. Se falhar, veja [Problemas](#problems).

### 8. Avise os jogadores <!-- #8-tell-the-players -->

Dê aos jogadores as duas linhas que o `make_env.py` mostrou e, se você iniciou o servidor STUN, o endereço dele (`games.example.org:3478`). A chave do servidor está nas configurações de todos os jogadores, portanto não é segredo: você pode publicá-la junto com o endereço. Depois, [configure o wkbai](#set-up-wkbai).

## Opção B: no seu próprio PC com Windows <!-- #way-b-on-your-own-windows-pc -->

Aqui o Nakama e o banco de dados dele funcionam no Docker Desktop, no seu PC. Você joga no mesmo PC, como sempre.

### 1. Instale o Docker Desktop <!-- #1-install-docker-desktop -->

1. Baixe o Docker Desktop para Windows em docker.com e instale-o. Ele usa o WSL 2; deixe o instalador ativá-lo, se ele perguntar, e reinicie quando ele pedir.
2. Inicie o Docker Desktop e espere até ele dizer que o mecanismo está em execução.
3. Abra o PowerShell e verifique:

   ```
   docker run hello-world
   ```

### 2. Crie uma pasta com os arquivos <!-- #2-make-a-folder-with-the-files -->

1. Copie a pasta `server` do código-fonte do wkbai para uma pasta sua, por exemplo `C:\nakama`. Dela você precisa de `nakama.yml` e `make_env.py`.
2. Crie as chaves. Aqui serve qualquer nome com um ponto; a instalação doméstica não o usa, e você pode ignorar a linha com `https://` que ele mostra:

   ```
   cd C:\nakama
   python make_env.py home.example
   ```

   Isso requer o Python (de python.org ou da Microsoft Store). Sem o Python, escreva você mesmo o arquivo `.env` no Bloco de Notas, com os mesmos nomes de [As chaves](#the-keys) e um valor longo e aleatório para cada um, feito só de letras, algarismos, `-` e `_`:

   ```
   POSTGRES_PASSWORD=...
   SERVER_KEY=...
   SESSION_KEY=...
   REFRESH_KEY=...
   CONSOLE_USER=admin
   CONSOLE_PASSWORD=...
   CONSOLE_SIGNING_KEY=...
   HTTP_KEY=...
   ```

3. Na mesma pasta, crie um arquivo `docker-compose.home.yml` com este texto. É a instalação da pasta `server` sem o Caddy e o STUN, com a porta do Nakama aberta no seu PC:

   ```yaml
   # Nakama for wkbai on a home PC (no HTTPS): docker compose -f docker-compose.home.yml up -d
   services:
     postgres:
       image: postgres:16-alpine
       restart: unless-stopped
       environment:
         POSTGRES_DB: nakama
         POSTGRES_PASSWORD: ${POSTGRES_PASSWORD:?run make_env.py first}
       volumes:
         - postgres:/var/lib/postgresql/data
       healthcheck:
         test: ["CMD", "pg_isready", "-U", "postgres", "-d", "nakama"]
         interval: 5s
         timeout: 5s
         retries: 10

     nakama:
       image: heroiclabs/nakama:3.41.0
       restart: unless-stopped
       depends_on:
         postgres:
           condition: service_healthy
       entrypoint:
         - /bin/sh
         - -ec
         - >
           /nakama/nakama migrate up --database.address "postgres:${POSTGRES_PASSWORD}@postgres:5432/nakama" &&
           exec /nakama/nakama --config /nakama/data/wkbai.yml
           --database.address "postgres:${POSTGRES_PASSWORD}@postgres:5432/nakama"
           --socket.server_key "${SERVER_KEY:?}"
           --session.encryption_key "${SESSION_KEY:?}"
           --session.refresh_encryption_key "${REFRESH_KEY:?}"
           --console.username "${CONSOLE_USER:?}"
           --console.password "${CONSOLE_PASSWORD:?}"
           --console.signing_key "${CONSOLE_SIGNING_KEY:?}"
           --runtime.http_key "${HTTP_KEY:?}"
       volumes:
         - ./nakama.yml:/nakama/data/wkbai.yml:ro
       ports:
         - "7350:7350"            # wkbai's port
         - "127.0.0.1:7351:7351"  # the console, this PC only
       healthcheck:
         test: ["CMD", "/nakama/nakama", "healthcheck"]
         interval: 10s
         timeout: 5s
         retries: 5

   volumes:
     postgres:
   ```

   O arquivo de exemplo da própria Heroic Labs abre a porta do banco de dados e o console para toda a sua rede; este não.

### 3. Inicie <!-- #3-start-it -->

```
cd C:\nakama
docker compose -f docker-compose.home.yml up -d
docker compose -f docker-compose.home.yml logs -f nakama
```

Espere por `Startup done` e pressione Ctrl+C. Abra `http://127.0.0.1:7350/healthcheck` no navegador: ele mostra `{}`.

Se o registro disser que o Nakama não consegue ler o arquivo de configuração, escreva o caminho completo do arquivo na linha `volumes`, como o guia de Docker da Heroic Labs mostra para o Windows, por exemplo `/c/nakama/nakama.yml:/nakama/data/wkbai.yml:ro`.

### 4. Deixe seus amigos entrar <!-- #4-let-your-friends-in -->

No seu próprio PC, o wkbai acessa o servidor em `http://127.0.0.1:7350`. Os jogadores de fora precisam de uma passagem pelo seu roteador:

1. Nas configurações do roteador, encaminhe a **porta TCP 7350** para o endereço local do seu PC (por exemplo `192.168.1.20`). Procure “encaminhamento de portas” (“port forwarding”) no manual do roteador.
2. Permita a entrada na porta TCP 7350 no Firewall do Windows Defender, se ele perguntar, ou crie uma regra de entrada para ela.
3. Descubra o seu endereço público na internet (qualquer site do tipo “qual é o meu IP” o mostra). Seus amigos informam `http://<that address>:7350`, com esse endereço, como **Servidor Nakama**.
4. A maioria das conexões domésticas recebe de tempos em tempos um novo endereço público. Um nome de DNS dinâmico gratuito continua sempre apontando para ele.

Encaminhe só a 7350. Nunca encaminhe a 7351 (o console).

Esta opção não tem HTTPS: o token de login passa pela internet sem criptografia. Entre amigos, tudo bem; para um servidor público, use [um servidor alugado](#way-a-on-a-rented-server).

Alguns provedores de internet dividem um mesmo endereço público entre muitos clientes (CGNAT). Nesse caso, o encaminhamento de portas não tem como funcionar: se o endereço que o roteador mostra como seu é diferente do que os sites mostram, você está atrás de um desses. Use então um servidor alugado.

## Configurar o wkbai <!-- #set-up-wkbai -->

Todo jogador, inclusive o dono do servidor, faz isto uma vez:

1. Abra **Opções** e vá à página **Online**.
2. **Servidor Nakama:** o endereço, por exemplo `https://games.example.org` (servidor alugado), `http://203.0.113.5:7350` (o PC doméstico de alguém) ou `http://127.0.0.1:7350` (o servidor está neste PC). Sempre com `https://` ou `http://`; com a porta, quando não for a habitual.
3. **Chave do servidor Nakama:** a `SERVER_KEY` do `.env` do servidor.
4. **Nome dele na lista de partidas:** qualquer nome, de até 40 caracteres, para o título das partidas deste servidor em Buscar partidas, por exemplo o nome da sua comunidade. Vazio: “Nakama”.
5. **Partidas pelo servidor Nakama:** deixe em **Se a direta falhar**.
6. **Servidor STUN (endereço público):** `games.example.org:3478`, se o servidor tiver o servidor STUN; senão, deixe vazio.
7. Clique em **OK**. O wkbai faz login na hora.

A página [Online](../options/online.md) explica cada uma dessas configurações. Elas são guardadas no `wkconfig.json`, onde ficam assim:

```json
"matchmaking": {
  "nakama": { "server": "https://games.example.org", "serverKey": "wkbai-...", "title": "Example League", "relay": "auto" },
  "stun": "games.example.org:3478"
}
```

## Verificar se funciona <!-- #check-that-it-works -->

1. Abra **Multijogador** e a aba **Buscar partidas**. Abaixo das partidas da rede local há um título com o nome do seu servidor. Enquanto o wkbai faz login, ele diz “(fazendo login)”. Quando está pronto e ninguém hospeda, diz “(nenhuma partida encontrada)”. Se disser “(falhou: …)”, veja [Problemas](#problems).
2. Crie uma partida: escolha um mapa na aba **Nova partida** e clique em **Criar**. Na sala do anfitrião, marque o seu servidor na linha [Oferecer em:](../ui/frontend/multiplayer/host.md#offer-on). Um servidor que não está pronto aparece ali em cinza, com o estado dele; pare o mouse sobre ele para ler o motivo.
3. Em outro computador (com as mesmas configurações), a partida aparece sob o título do seu servidor em poucos segundos. A sua própria partida nunca aparece na sua lista.
4. Entre nela. A primeira tentativa é uma conexão direta; se ela não se estabelece em cerca de 9 segundos, o wkbai passa sozinho para a retransmissão.

O wkbai faz login ao iniciar e sempre que você muda uma configuração na página Online e clica em OK. Depois de um login que falhou, por exemplo porque o servidor ainda não estava funcionando, ele tenta de novo mais ou menos a cada 15 segundos, enquanto Buscar partidas estiver aberta ou enquanto você oferecer uma partida nesse servidor. Depois de uma conexão perdida, ele tenta de novo sozinho, esteja você onde estiver no wkbai, até o servidor responder.

O wkbai também escreve o que acontece na saída do console, em linhas que começam com `Matchmaking: Nakama` (por exemplo `signed in at ...` ou `sign-in failed: ...`).

## Problemas <!-- #problems -->

| O que Buscar partidas mostra | O que significa | O que fazer |
|---|---|---|
| (desligado: nenhum servidor definido …) | O campo **Servidor Nakama** está vazio. | Informe o endereço e clique em OK. |
| (falhou: sem resposta de …) | O wkbai não consegue chegar ao endereço. | Confira o endereço, `http` ou `https`, e a porta. O servidor está funcionando (`docker compose ps`)? A porta está aberta no firewall, no painel da hospedagem ou no roteador? O `/healthcheck` responde em um navegador? |
| (falhou: o servidor recusou o login (…)) | O servidor respondeu, mas não aceitou a chave. | Informe a `SERVER_KEY` do servidor exatamente como é, sem espaços. Um campo vazio significa `defaultkey`, que um servidor configurado assim não aceita. |
| (falhou: não foi possível entender a resposta do servidor ao login) | Quem respondeu nesse endereço não foi o Nakama, mas outra coisa, como uma página web. | Confira o endereço; com um proxy reverso próprio, verifique se ele repassa tudo à porta 7350 do Nakama. |
| (falhou: conexão em tempo real: …) | O login funcionou, mas a conexão em tempo real (um WebSocket em `/ws`), não. | Um proxy reverso ou firewall que bloqueia WebSockets. O Caddy da pasta `server` os deixa passar. |
| (falhou: a conexão com o servidor foi perdida) | O servidor parou ou a rede caiu. | Espere: o wkbai faz login de novo sozinho, tentando a cada 15 segundos, e volta a anunciar ali uma partida que você hospeda. Se continuar, verifique o servidor. |
| Partidas aparecem e depois somem | O anfitrião parou ou perdeu a conexão com o servidor: anúncios que não são gravados há 60 segundos são omitidos. Vale o relógio do servidor; portanto, um relógio errado no PC de um jogador não importa. | Pergunte ao anfitrião. Se ele ainda oferece a partida, ela volta assim que o wkbai dele fizer login de novo. |
| Entrar sempre falha depois de um tempo | Não há conexão direta, e a retransmissão está desligada ou não responde. | Ajuste **Partidas pelo servidor Nakama** para **Se a direta falhar** ou **Sempre** no PC de quem entra. |
| Uma partida está em cinza, “outra versão” | O anfitrião usa outra versão do wkbai. | Os dois jogadores precisam da mesma versão. |

Quando a conexão direta funciona, entrar é mais rápido e o servidor transporta menos dados. Isto ajuda:

- um servidor STUN (o seu ou o público padrão), para que cada lado descubra o seu endereço público;
- no roteador do anfitrião, encaminhar para o PC dele a porta UDP 1234, a do próprio jogo ([hostPort](../options/config-file.md#hostport)). Não é obrigatório: na maioria dos roteadores, o próprio wkbai abre a passagem.

## As portas <!-- #the-ports -->

| Porta | Programa | Aberta para a internet? |
|---|---|---|
| TCP 7350 | Nakama: login, lista de partidas e conexão em tempo real (HTTP e WebSocket). A única porta do Nakama que o wkbai usa. | PC doméstico: sim, encaminhe-a. Servidor alugado: não, o Caddy repassa para ela. |
| TCP 443, TCP 80 | Caddy: HTTPS na frente da 7350, e o certificado | Servidor alugado: sim |
| UDP 3478 | o servidor STUN (coturn) | sim, se você o usar |
| TCP 7351 | o console do Nakama | nunca |
| TCP 7349 | a API gRPC do Nakama (o wkbai não a usa) | não; a pasta `server` não a publica |
| TCP 5432 | o banco de dados | nunca |

## As chaves <!-- #the-keys -->

Um servidor Nakama novo começa com chaves padrão que todo mundo conhece. O guia de configuração da Heroic Labs manda trocá-las antes de pôr o servidor no ar. O `make_env.py` grava no `.env` um novo valor aleatório para cada uma, e o `docker-compose.yml` os passa ao Nakama:

| No `.env` | Configuração do Nakama | Padrão | O que é |
|---|---|---|---|
| `SERVER_KEY` | `socket.server_key` | `defaultkey` | A chave que todo cliente envia ao fazer login. Os jogadores a informam em **Chave do servidor Nakama**. Não é secreta. |
| `SESSION_KEY` | `session.encryption_key` | `defaultencryptionkey` | Assina os tokens de sessão dos jogadores. Secreta. |
| `REFRESH_KEY` | `session.refresh_encryption_key` | `defaultrefreshencryptionkey` | Assina os tokens de renovação. Secreta. |
| `CONSOLE_USER`, `CONSOLE_PASSWORD` | `console.username`, `console.password` | `admin`, `password` | O seu login no console. Secreto. |
| `CONSOLE_SIGNING_KEY` | `console.signing_key` | | Assina os logins do console. Secreta. |
| `HTTP_KEY` | `runtime.http_key` | `defaulthttpkey` | Para chamadas de servidor a servidor; o wkbai não a usa, mas ela não pode ficar no valor padrão. Secreta. |
| `POSTGRES_PASSWORD` | a senha do banco de dados | | Só o Nakama a usa. Secreta. |

Trocar uma chave secreta mais tarde não causa problemas: os jogadores apenas fazem login de novo. Trocar a `SERVER_KEY` obriga todos os jogadores a informar a nova.

## As configurações no nakama.yml <!-- #the-settings-in-nakamayml -->

O `nakama.yml` da pasta `server` muda alguns valores padrão do Nakama para o wkbai. Mantenha-os:

- **`session.token_expiry_sec: 3600`:** uma sessão dura uma hora; o wkbai faz login de novo antes que ela acabe.
- **`socket.max_message_size_bytes: 8192`:** uma partida retransmitida envia mensagens de cerca de 3,3 KB. O limite padrão do Nakama é de 4096 bytes.
- **`socket.outgoing_queue_size: 256`:** quantas mensagens podem esperar por um jogador lento antes que o Nakama o desconecte. Uma partida retransmitida envia muita coisa ao começar. O próprio wkbai mantém no máximo 32 das suas mensagens de jogo a caminho de um jogador por vez e espera até elas chegarem; assim, um convidado com conexão lenta não é desconectado, só demora mais para entrar.

## HTTPS <!-- #https -->

O wkbai aceita endereços `https://`. Nesse caso, usa também, sozinho, um WebSocket criptografado (`wss://`) para a conexão em tempo real; não há mais nada a configurar. Ele usa o HTTPS do próprio Windows; por isso, o certificado precisa ser um em que o Windows confia, como os da Let's Encrypt. Um certificado autoassinado é recusado.

- O Caddy da pasta `server` cuida de tudo isso.
- Com um proxy reverso próprio (nginx, Apache, Traefik), repasse tudo à porta 7350 do Nakama, inclusive os upgrades para WebSocket em `/ws`.
- O próprio Nakama também pode oferecer HTTPS (`socket.ssl_certificate` e `socket.ssl_private_key`), mas o guia de configuração da Heroic Labs diz que isso não é recomendado em produção.

## O console <!-- #the-console -->

O Nakama tem um console web, em que você vê as contas e os anúncios gravados e pode banir uma conta. Ele só atende no próprio servidor (porta 7351).

- **No seu próprio PC:** abra `http://127.0.0.1:7351`.
- **Em um servidor alugado:** abra um túnel SSH a partir do seu PC e depois abra `http://127.0.0.1:7351` nele:

  ```sh
  ssh -L 7351:127.0.0.1:7351 you@games.example.org
  ```

Entre com `CONSOLE_USER` e `CONSOLE_PASSWORD` do `.env`. Enquanto alguém hospeda uma partida, o anúncio dela é um objeto de armazenamento na coleção `wkbai_games`.

## Atualizar <!-- #updating -->

1. Leia as notas da nova versão na página do Nakama no GitHub (github.com/heroiclabs/nakama/releases).
2. Faça um [backup](#backups).
3. No `docker-compose.yml` (ou `docker-compose.home.yml`), troque a versão em `image: heroiclabs/nakama:3.41.0` pela nova.
4. Reinicie com a nova versão:

   ```sh
   docker compose pull
   docker compose up -d
   ```

   (com `-f docker-compose.home.yml` em um PC doméstico.) O banco de dados é atualizado a cada início (`nakama migrate up`), antes de o Nakama começar.

O wkbai foi testado com o Nakama 3.41.0, a versão da pasta `server`. O guia de Docker da Heroic Labs mostra a 3.37.0, e já há versões mais novas (3.42.0 no momento em que isto foi escrito). O wkbai usa apenas funções básicas do Nakama (login por dispositivo, armazenamento, partidas retransmitidas), que uma versão 3.x mais nova deve manter; mesmo assim, teste antes de trocar um servidor que outros usam.

Os outros programas são atualizados da mesma forma: `postgres:16-alpine` e `caddy:2` recebem correções com `docker compose pull`. Não troque a versão principal do PostgreSQL (16) com um banco de dados já preenchido sem transferir você mesmo os dados.

## Backups <!-- #backups -->

Tudo está no banco de dados: as contas e os anúncios atuais. Nada disso é valioso, porque os jogadores ganham uma conta nova ao fazer login de novo. O que importa é o `.env`; por isso, guarde uma cópia dele.

Para salvar o banco de dados mesmo assim:

```sh
docker compose exec postgres pg_dump -U postgres nakama > nakama-backup.sql
```

- `docker compose down` para tudo e mantém os dados.
- `docker compose down -v` exclui também o banco de dados. Use-o só para recomeçar do zero.

## Sobre o banco de dados <!-- #about-the-database -->

Oficialmente, a Heroic Labs dá suporte ao CockroachDB, e o Nakama funciona com qualquer banco de dados compatível com o PostgreSQL. O guia de Docker deles usa o PostgreSQL, assim como a pasta `server` do wkbai (PostgreSQL 16). Para um servidor de lista de partidas, o PostgreSQL é tudo de que você precisa.

## Bom saber <!-- #things-to-know -->

- **Custos:** a lista de partidas em si é minúscula: uma pequena gravação por partida hospedada a cada 20 segundos e uma consulta à lista a cada poucos segundos por jogador que olha Buscar partidas. Uma partida retransmitida transporta todos os dados dessa partida, cerca de 120 KB no começo e depois um fluxo constante; por isso, o que mais economiza é um servidor STUN, que permite à maioria das partidas se conectar diretamente.
- **Os endereços ficam visíveis:** um anúncio contém o endereço público do anfitrião e os endereços da rede local dele, como em qualquer lista de partidas. Todos os que usam o servidor os veem.
- **Sem moderação:** qualquer pessoa com a chave do servidor pode fazer login e anunciar partidas. Cada conta só pode gravar o próprio anúncio, mas anúncios de spam são possíveis. Você pode banir uma conta no console.
- **Um servidor de cada vez:** o wkbai mostra as partidas de um único servidor Nakama. Jogadores que querem se encontrar precisam usar o mesmo servidor.

> wkbai: o jogo online do original passava pelo GameSpy, que não existe mais. Este servidor é o substituto do próprio wkbai. O wkbai não é afiliado à Heroic Labs.
