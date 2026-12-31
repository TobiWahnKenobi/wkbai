---
title: 架设 Nakama 服务器
order: 61
parent: options
translation-of: f07ced25494c
---

# 架设 Nakama 服务器 <!-- #hosting-a-nakama-server -->

本指南一步步教你为 wkbai 的联机对战架设自己的游戏列表服务器。只有想让局域网之外的玩家在[查找游戏](../ui/frontend/multiplayer/index.md#find-games)里找到彼此的房间时，才需要它。局域网里的游戏不用任何服务器就能找到。

wkbai 没有内置官方服务器。任何人都可以架设一台，供自己、朋友或整个社区使用。每名玩家再到[联机选项](../options/online.md)页面填入它的地址。

## 服务器做什么 <!-- #what-the-server-does -->

wkbai 使用 Heroic Labs 开发的游戏服务器 Nakama。Nakama 是自由软件，采用 Apache-2.0 许可证。wkbai 不附带它，你按本指南操作时会从 Heroic Labs 下载。

服务器有三项工作：

- **登录：** 每个 wkbai 用首次运行时生成的随机 ID 登录（保存在用户文件夹 `%APPDATA%\wkbai` 的 `matchmaking.json` 里）。Nakama 会为它建立一个账号。不用注册，也没有密码。
- **游戏列表：** 创建房间的玩家把房间条目写到服务器上（名称、地图、玩家、是否加锁、模组、版本和网络地址），之后每 20 秒重写一次。超过 60 秒没有更新的条目，说明房主已经不在，“查找游戏”就不再显示。
- **牵线与中继：** 你加入时，两台电脑先通过服务器交换地址，尝试直接连接。如果约 9 秒内连不上，对局的数据就改由服务器转发（中继）。

wkbai 对服务器没有特殊要求：不要服务器模块，不要脚本，不要排行榜，只要 Nakama 本身和几项设置。wkbai 的源代码里有一套现成的配置，就在 `server` 文件夹里，本指南用的就是它。`wkbai.exe` 旁边的 `SOURCE.txt` 写明了从哪里获取 wkbai 的源代码。

## 选择在哪里运行 <!-- #choose-where-it-runs -->

| | 租用的服务器（VPS） | 自己的电脑 |
|---|---|---|
| 适合 | 很多人使用、一直在线的服务器 | 试一试、几个朋友，或通过互联网办局域网聚会 |
| 费用 | 每月少量租金（1 个 CPU、1 到 2 GB 内存就很充裕） | 免费，但电脑必须开着 |
| 地址 | 一个域名，带 HTTPS | 你的公网地址加端口，没有 HTTPS |
| 需要 | 一台 Linux 服务器和一个域名 | Docker Desktop，以及在路由器上开放一个端口 |

如果只是想看看它怎么运作，先从[自己的电脑](#way-b-on-your-own-windows-pc)开始。如果别人要依靠这台服务器，就用[租用的服务器](#way-a-on-a-rented-server)。

## 方法 A：在租用的服务器上 <!-- #way-a-on-a-rented-server -->

这会装好 Nakama、它的数据库（PostgreSQL）、Caddy（一个网页服务器，会从 Let's Encrypt 免费获取 HTTPS 证书），需要的话再加一个 STUN 服务器。它们都在 Docker 里运行。

### 1. 租服务器和域名 <!-- #1-rent-a-server-and-a-name -->

1. 向任意一家主机商租一台小型 Linux 服务器。以下步骤假定系统是 Ubuntu 24.04 LTS（64 位）。记下它的公网 IP 地址。
2. 准备一个域名，或已有域名下的子域名，例如 `games.example.org`。
3. 在域名的 DNS 设置里，为这个名称添加一条指向服务器 IP 地址的 **A 记录**（服务器有 IPv6 地址的话，再加一条 AAAA 记录）。可能要过一阵子，这个名称才会在各地生效。

### 2. 安装 Docker <!-- #2-install-docker -->

用 SSH 登录服务器，按 Docker 文档的写法运行它的安装脚本：

```sh
curl -fsSL https://get.docker.com -o get-docker.sh
sudo sh get-docker.sh
```

检查是否正常：

```sh
sudo docker run hello-world
```

Docker 会输出一段简短的问候。脚本还会装好 Docker Compose（`docker compose`）。在以下步骤里，除非你已把自己的用户加入 `docker` 组，否则都要在 `docker` 前面加上 `sudo`。

### 3. 开放防火墙 <!-- #3-open-the-firewall -->

服务器需要对互联网开放这些端口：

| 端口 | 用途 |
|---|---|
| TCP 22 | SSH，保证你还能登录 |
| TCP 80 | Caddy，用于获取和续期证书 |
| TCP 443 | HTTPS：wkbai 的登录、游戏列表和实时连接 |
| UDP 3478 | STUN 服务器，如果你要运行它（第 6 步） |

使用 Ubuntu 自带的防火墙时：

```sh
sudo ufw allow 22/tcp
sudo ufw allow 80/tcp
sudo ufw allow 443/tcp
sudo ufw allow 3478/udp
sudo ufw enable
```

许多主机商的网页控制面板里还有一道防火墙，在那里也要开放同样的端口。

在这台服务器上绝不要开放 7350、7351 或 5432：Nakama 自己的端口和数据库只在内部使用，只有 Caddy 与互联网通信。见[端口](#the-ports)。

### 4. 获取 server 文件夹 <!-- #4-get-the-server-folder -->

把 wkbai 源代码里的 `server` 文件夹复制到服务器上，例如用 `git`：

```sh
git clone <the address of wkbai's source>
cd wkbai/server
```

也可以用任何文件传输工具（SFTP、`scp`）复制这个文件夹，再用 `cd` 进入。里面有：

- `docker-compose.yml`：四个程序及其启动方式；
- `nakama.yml`：Nakama 供 wkbai 使用的设置；
- `Caddyfile`：为你的域名提供 HTTPS；
- `make_env.py`：写出你的密钥；
- `README.md`：同一套配置的简要说明。

### 5. 生成密钥 <!-- #5-make-your-keys -->

```sh
python3 make_env.py games.example.org
```

换成你自己的域名。它会在旁边写出一个 `.env` 文件，里面有你的域名，并为 Nakama 里每一项带默认值的密钥生成新的随机密钥（见[密钥](#the-keys)）。它还会输出玩家要填写的内容：

```
Players set, on the Options page (Online):
  Nakama server:      https://games.example.org
  Nakama server key:  wkbai-...
```

请妥善保管 `.env`，并在别处留一份副本。如果弄丢了，又生成新的密钥，每名玩家都得重新填写服务器密钥。`make_env.py` 绝不会覆盖已有的 `.env`。

### 6. 启动 <!-- #6-start-it -->

```sh
docker compose up -d
docker compose --profile stun up -d
```

第一行启动 Nakama、PostgreSQL 和 Caddy。第二行再启动 STUN 服务器（coturn，仅用 STUN）。它不是必需的，但建议使用：它把玩家的公网地址告诉他们，家庭网络之间的直接连接大多需要这一步。没有自己的 STUN 服务器时，玩家会使用公共的。

查看 Nakama 的启动过程：

```sh
docker compose logs -f nakama
```

日志里出现 `Startup done` 就表示已就绪。按 Ctrl+C 停止查看，服务器会继续运行。服务器重启后，各个容器会自动重新启动。

### 7. 从外部检查 <!-- #7-check-it-from-outside -->

在任意一台电脑上：

```sh
curl https://games.example.org/healthcheck
```

答复是 `{}`。也可以在浏览器里打开这个地址。如果失败，见[问题排查](#problems)。

### 8. 告诉玩家 <!-- #8-tell-the-players -->

把 `make_env.py` 输出的两行发给玩家；如果启动了 STUN 服务器，再加上它的地址（`games.example.org:3478`）。服务器密钥存在每名玩家的设置里，所以不是秘密，可以和地址一起公开。接下来[设置 wkbai](#set-up-wkbai)。

## 方法 B：在自己的 Windows 电脑上 <!-- #way-b-on-your-own-windows-pc -->

这种方法在你电脑的 Docker Desktop 里运行 Nakama 和数据库。你照常在同一台电脑上玩游戏。

### 1. 安装 Docker Desktop <!-- #1-install-docker-desktop -->

1. 从 docker.com 下载 Windows 版 Docker Desktop 并安装。它需要 WSL 2；安装程序询问时，允许它开启，要求重启时就重启。
2. 启动 Docker Desktop，等到它显示引擎正在运行。
3. 打开 PowerShell 检查：

   ```
   docker run hello-world
   ```

### 2. 建一个文件夹放文件 <!-- #2-make-a-folder-with-the-files -->

1. 把 wkbai 源代码里的 `server` 文件夹复制到自己的文件夹，例如 `C:\nakama`。你需要其中的 `nakama.yml` 和 `make_env.py`。
2. 生成密钥。这里随便用一个带点的名称就行；家用配置用不到它，输出的 `https://` 那一行也可以不管：

   ```
   cd C:\nakama
   python make_env.py home.example
   ```

   这需要 Python（可从 python.org 或 Microsoft Store 获取）。没有 Python 的话，就用记事本自己写 `.env` 文件，名称与[密钥](#the-keys)一节相同，每项填一长串随机字符，只能用字母、数字、`-` 和 `_`：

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

3. 在同一文件夹里新建文件 `docker-compose.home.yml`，内容如下。它就是 `server` 文件夹的配置去掉 Caddy 和 STUN，并在你的电脑上开放 Nakama 的端口：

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

   Heroic Labs 自己的示例文件会把数据库端口和控制台开放给整个局域网，这一份不会。

### 3. 启动 <!-- #3-start-it -->

```
cd C:\nakama
docker compose -f docker-compose.home.yml up -d
docker compose -f docker-compose.home.yml logs -f nakama
```

等到出现 `Startup done`，再按 Ctrl+C。在浏览器里打开 `http://127.0.0.1:7350/healthcheck`，会显示 `{}`。

如果日志说 Nakama 读不到配置文件，就在 `volumes` 那一行写上文件的完整路径，写法参照 Heroic Labs 的 Docker 指南里针对 Windows 的例子，例如 `/c/nakama/nakama.yml:/nakama/data/wkbai.yml:ro`。

### 4. 让朋友连进来 <!-- #4-let-your-friends-in -->

在你自己的电脑上，wkbai 通过 `http://127.0.0.1:7350` 连接服务器。其他地方的玩家需要经过你的路由器进来：

1. 在路由器设置里，把 **TCP 端口 7350** 转发到你电脑的局域网地址（例如 `192.168.1.20`）。可以在路由器手册里查找“端口转发”。
2. Windows Defender 防火墙询问时，允许传入 TCP 7350；没有询问的话，就为它添加一条入站规则。
3. 查出你的公网地址（任何“我的 IP”网站都会显示）。朋友们在 **Nakama 服务器** 里填 `http://<that address>:7350`。
4. 家庭宽带的公网地址大多会不时变化。用一个免费的动态 DNS 名称，就能让同一个名称始终指向它。

只转发 7350。绝不要转发 7351（控制台）。

这种方法没有 HTTPS：登录令牌在互联网上不加密传输。朋友之间没有问题；公开的服务器请用[租用的服务器](#way-a-on-a-rented-server)。

有些网络运营商让许多用户共用一个公网地址（运营商级 NAT）。这时端口转发不起作用：如果路由器显示的自身地址与网站上显示的不同，你就属于这种情况。请改用租用的服务器。

## 设置 wkbai <!-- #set-up-wkbai -->

每名玩家（包括服务器的主人）都要做一次：

1. 打开 **选项**，进入 **联机** 页面。
2. **Nakama 服务器：** 填地址，例如 `https://games.example.org`（租用的服务器）、`http://203.0.113.5:7350`（某人家里的电脑）或 `http://127.0.0.1:7350`（服务器就在这台电脑上）。开头必须有 `https://` 或 `http://`；端口不是常用端口时也要写上。
3. **Nakama 服务器密钥：** 服务器 `.env` 里的 `SERVER_KEY`。
4. **在游戏列表中的名称：** 任意名称，最多 40 个字符，作为“查找游戏”里这台服务器的标题，例如你们社区的名字。留空则为“Nakama”。
5. **通过 Nakama 服务器联机：** 保持 **直接连接失败时**。
6. **STUN 服务器（公网地址）：** 如果服务器运行了 STUN 服务器，填 `games.example.org:3478`；否则留空。
7. 点击 **确定**。wkbai 会立即登录。

[联机](../options/online.md)页面逐项解释了这些设置。它们保存在 `wkconfig.json` 里，内容如下：

```json
"matchmaking": {
  "nakama": { "server": "https://games.example.org", "serverKey": "wkbai-...", "title": "Example League", "relay": "auto" },
  "stun": "games.example.org:3478"
}
```

## 检查是否正常 <!-- #check-that-it-works -->

1. 打开 **多人游戏** 的 **查找游戏** 标签页。局域网游戏下方会有一个写着你的服务器名称的标题。wkbai 正在登录时显示“（正在登录）”；就绪后如果没人创建房间，显示“（没有找到游戏）”。如果显示“（失败：……）”，见[问题排查](#problems)。
2. 创建一个房间：在 **新游戏** 标签页选好地图，点击 **创建**。在房主的大厅里，到[发布到](../ui/frontend/multiplayer/host.md#offer-on)一行勾选你的服务器。未就绪的服务器在那里显示为灰色，并写明状态；把鼠标停在上面可以看到原因。
3. 在另一台电脑上（使用同样的设置），几秒之内，这个房间就会出现在你的服务器标题下。你自己的列表里不会显示自己的房间。
4. 加入它。首先尝试直接连接；如果约 9 秒内连不上，wkbai 会自动改用中继。

wkbai 启动时会登录；在联机页面改动设置并点击“确定”后也会登录。登录失败时（例如服务器还没启动），只要“查找游戏”开着，或你正把房间发布到该服务器，它就约每 15 秒重试一次。连接断开后，无论你在 wkbai 的哪个界面，它都会自动重试，直到服务器有响应。

wkbai 还会把发生的事写到控制台输出里，每行以 `Matchmaking: Nakama` 开头（例如 `signed in at ...` 或 `sign-in failed: ...`）。

## 问题排查 <!-- #problems -->

| “查找游戏”显示 | 含义 | 解决办法 |
|---|---|---|
| （关闭：未设置服务器……） | **Nakama 服务器** 一栏是空的。 | 填入地址并点击“确定”。 |
| （失败：…… 没有响应） | wkbai 完全连不上这个地址。 | 检查地址、`http` 还是 `https`，以及端口。服务器在运行吗（`docker compose ps`）？防火墙、主机商面板或路由器里的端口开放了吗？在浏览器里打开 `/healthcheck` 有答复吗？ |
| （失败：服务器拒绝登录（……）） | 服务器有答复，但不接受密钥。 | 准确填写服务器的 `SERVER_KEY`，不要带空格。留空等于 `defaultkey`，按本指南架设的服务器不接受它。 |
| （失败：无法识别服务器对登录的答复） | 在该地址答复的不是 Nakama，而是别的东西，例如一个网页。 | 检查地址；如果用了自己的反向代理，检查它是否把所有内容都转给 Nakama 的端口 7350。 |
| （失败：实时连接：……） | 登录成功，但实时连接（`/ws` 上的 WebSocket）没有成功。 | 有反向代理或防火墙拦截了 WebSocket。`server` 文件夹里的 Caddy 会放行。 |
| （失败：与服务器的连接已断开） | 服务器停了，或网络中断。 | 等一等：wkbai 每 15 秒尝试一次，自动重新登录，并把你在那里创建的房间重新列出。如果一直这样，就检查服务器。 |
| 游戏出现后又消失 | 房主停止了，或与服务器断开了连接：60 秒没有更新的条目不再显示。这按服务器的时钟计算，所以玩家电脑的时钟不准也没关系。 | 问问房主。如果房主仍在发布房间，等他的 wkbai 重新登录后就会再次出现。 |
| 每次加入都等一会儿就失败 | 无法直接连接，而中继已关闭或没有响应。 | 在加入者的电脑上，把 **通过 Nakama 服务器联机** 设为 **直接连接失败时** 或 **始终**。 |
| 游戏显示为灰色，“版本不同” | 房主运行的 wkbai 版本不同。 | 双方需要使用相同版本。 |

能直接连接时，加入更快，服务器的负担也更小。以下做法有帮助：

- 使用 STUN 服务器（你自己的或默认的公共服务器），让双方都知道自己的公网地址；
- 在房主的路由器上，把游戏自己的 UDP 端口 1234（[hostPort](../options/config-file.md#hostport)）转发到房主的电脑。这不是必需的：在大多数路由器上，wkbai 会自行打通。

## 端口 <!-- #the-ports -->

| 端口 | 程序 | 对互联网开放吗？ |
|---|---|---|
| TCP 7350 | Nakama：登录、游戏列表和实时连接（HTTP 和 WebSocket）。wkbai 只使用 Nakama 的这一个端口。 | 家用电脑：是，要转发它。租用的服务器：否，由 Caddy 转给它。 |
| TCP 443、TCP 80 | Caddy：7350 前面的 HTTPS，以及证书 | 租用的服务器：是 |
| UDP 3478 | STUN 服务器（coturn） | 运行它的话，是 |
| TCP 7351 | Nakama 的控制台 | 绝不 |
| TCP 7349 | Nakama 的 gRPC API（wkbai 不使用） | 否；`server` 文件夹的配置不公开它 |
| TCP 5432 | 数据库 | 绝不 |

## 密钥 <!-- #the-keys -->

新的 Nakama 服务器带有众所周知的默认密钥。Heroic Labs 的配置指南说，正式上线前应当更换。`make_env.py` 会为每一项生成新的随机值写入 `.env`，再由 `docker-compose.yml` 传给 Nakama：

| `.env` 中的名称 | Nakama 的设置 | 默认值 | 说明 |
|---|---|---|---|
| `SERVER_KEY` | `socket.server_key` | `defaultkey` | 每个客户端登录时发送的密钥。玩家把它填在 **Nakama 服务器密钥** 里。不保密。 |
| `SESSION_KEY` | `session.encryption_key` | `defaultencryptionkey` | 为玩家的会话令牌签名。保密。 |
| `REFRESH_KEY` | `session.refresh_encryption_key` | `defaultrefreshencryptionkey` | 为刷新令牌签名。保密。 |
| `CONSOLE_USER`、`CONSOLE_PASSWORD` | `console.username`、`console.password` | `admin`、`password` | 你登录控制台的用户名和密码。保密。 |
| `CONSOLE_SIGNING_KEY` | `console.signing_key` | | 为控制台登录签名。保密。 |
| `HTTP_KEY` | `runtime.http_key` | `defaulthttpkey` | 用于服务器之间的调用；wkbai 不使用它，但绝不能保留默认值。保密。 |
| `POSTGRES_PASSWORD` | 数据库密码 | | 只有 Nakama 使用。保密。 |

以后更换保密的密钥没有害处，玩家只需重新登录。更换 `SERVER_KEY` 则意味着每名玩家都要填写新的密钥。

## nakama.yml 中的设置 <!-- #the-settings-in-nakamayml -->

`server` 文件夹里的 `nakama.yml` 为 wkbai 改动了 Nakama 的几项默认值，请保留：

- **`session.token_expiry_sec: 3600`：** 一次会话持续一小时，wkbai 会在结束前重新登录。
- **`socket.max_message_size_bytes: 8192`：** 经中继的对局会发送约 3.3 KB 的消息，而 Nakama 的默认上限是 4096 字节。
- **`socket.outgoing_queue_size: 256`：** 可以有多少条消息排队等待一名网速慢的玩家，超过后 Nakama 就会断开他。经中继的对局在开始时会发送大量数据。wkbai 自己对每名玩家最多同时发出 32 条对局消息，等它们送达后再继续，所以网速慢的玩家不会掉线，只是加入得慢一些。

## HTTPS <!-- #https -->

wkbai 支持 `https://` 地址。这时实时连接也会自动使用加密的 WebSocket（`wss://`），不用另外设置。它使用 Windows 自带的 HTTPS，所以证书必须受 Windows 信任，例如 Let's Encrypt 的证书。自签名证书会被拒绝。

- `server` 文件夹里的 Caddy 会把这一切办好。
- 使用自己的反向代理（nginx、Apache、Traefik）时，把所有内容转给 Nakama 的端口 7350，包括 `/ws` 上的 WebSocket 升级请求。
- Nakama 也能自己提供 HTTPS（`socket.ssl_certificate` 和 `socket.ssl_private_key`），但 Heroic Labs 的配置指南说，不建议在正式环境中这样做。

## 控制台 <!-- #the-console -->

Nakama 有一个网页控制台，可以查看账号和已保存的条目，还能封禁账号。它只在服务器本机上监听（端口 7351）。

- **在自己的电脑上：** 打开 `http://127.0.0.1:7351`。
- **在租用的服务器上：** 从你的电脑建立一条 SSH 隧道，然后在你的电脑上打开 `http://127.0.0.1:7351`：

  ```sh
  ssh -L 7351:127.0.0.1:7351 you@games.example.org
  ```

用 `.env` 里的 `CONSOLE_USER` 和 `CONSOLE_PASSWORD` 登录。有人创建房间期间，房间条目是集合 `wkbai_games` 里的一个存储对象。

## 更新 <!-- #updating -->

1. 在 Nakama 的 GitHub 页面（github.com/heroiclabs/nakama/releases）阅读新版本的发布说明。
2. 做一次[备份](#backups)。
3. 在 `docker-compose.yml`（或 `docker-compose.home.yml`）里，把 `image: heroiclabs/nakama:3.41.0` 中的版本改成新版本。
4. 用新版本重新启动：

   ```sh
   docker compose pull
   docker compose up -d
   ```

   （在家用电脑上要加 `-f docker-compose.home.yml`。）每次启动时，Nakama 运行之前都会先升级数据库（`nakama migrate up`）。

wkbai 用 Nakama 3.41.0 测试过，也就是 `server` 文件夹里的版本。Heroic Labs 的 Docker 指南写的是 3.37.0，也已有更新的版本（撰写本文时为 3.42.0）。wkbai 只用到 Nakama 的基本功能（设备登录、存储、中继对局），更新的 3.x 版本应该会保留它们，但在更换别人正在使用的服务器之前，请先测试。

其他程序的更新方法相同：`postgres:16-alpine` 和 `caddy:2` 通过 `docker compose pull` 获得修补。数据库里已有数据时，不要更改 PostgreSQL 的主版本（16），除非你自己迁移数据。

## 备份 <!-- #backups -->

一切都在数据库里：账号和当前的房间条目。这些都不要紧，因为玩家重新登录就会得到新账号。真正重要的是 `.env`，请留一份副本。

如果还是想保存数据库：

```sh
docker compose exec postgres pg_dump -U postgres nakama > nakama-backup.sql
```

- `docker compose down` 停止一切并保留数据。
- `docker compose down -v` 还会删除数据库。只有想从头开始时才用它。

## 关于数据库 <!-- #about-the-database -->

Heroic Labs 官方支持的是 CockroachDB，而 Nakama 可以使用任何与 PostgreSQL 兼容的数据库。他们的 Docker 指南使用 PostgreSQL，wkbai 的 `server` 文件夹也一样（PostgreSQL 16）。对游戏列表服务器来说，PostgreSQL 就足够了。

## 须知 <!-- #things-to-know -->

- **开销：** 游戏列表本身非常小：每个房间每 20 秒写入一小条，每名正在看“查找游戏”的玩家每隔几秒请求一次列表。经中继的对局则要承担整场对局的数据，开始时约 120 KB，之后源源不断；所以架设 STUN 服务器，让大多数对局直接连接，最能节省流量。
- **地址是公开的：** 与其他游戏的房间列表一样，条目里包含房主的公网地址和局域网地址，使用该服务器的人都能看到。
- **没有管理机制：** 任何有服务器密钥的人都能登录并发布房间。每个账号只能写自己的条目，但仍可能有人发布垃圾条目。你可以在控制台里封禁账号。
- **一次一台服务器：** wkbai 只显示一台 Nakama 服务器上的游戏。想一起玩的玩家必须使用同一台服务器。

> wkbai：原版游戏的联机对战依靠 GameSpy，它早已不复存在。这种服务器是 wkbai 自己的替代方案。wkbai 与 Heroic Labs 没有任何关联。
