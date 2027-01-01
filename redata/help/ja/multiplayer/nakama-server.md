---
title: Nakamaサーバーを立てる
order: 61
parent: options
translation-of: f07ced25494c
---

# Nakamaサーバーを立てる <!-- #hosting-a-nakama-server -->

このガイドでは、wkbaiのオンラインプレイ用に自分のゲーム一覧サーバーを動かす方法を、順を追って説明します。必要なのは、ローカルネットワークの外にいるプレイヤーどうしが[試合を探す](../ui/frontend/multiplayer/index.md#find-games)で互いの試合を見つけられるようにしたいときだけです。ローカルネットワークの試合は、サーバーがなくても見つかります。

wkbaiには、公式サーバーは組み込まれていません。自分のため、友人のため、コミュニティ全体のために、誰でもサーバーを動かせます。各プレイヤーは、そのアドレスを[オンラインのオプション](../options/online.md)のページに入力します。

## サーバーの役割 <!-- #what-the-server-does -->

wkbaiは、Heroic LabsのゲームサーバーNakamaを使います。NakamaはApache-2.0ライセンスのフリーソフトウェアです。wkbaiには付属していないので、このガイドに従ってHeroic Labsからダウンロードします。

サーバーの仕事は三つです。

- **サインイン：** 各wkbaiは、初回に自分で作った無作為なIDでサインインします（ユーザーフォルダー`%APPDATA%\wkbai`の`matchmaking.json`に保存されます）。Nakamaはそれに対してアカウントを作ります。登録もパスワードもいりません。
- **ゲームの一覧：** 試合をホストするプレイヤーは、試合の情報（名前、マップ、プレイヤー、ロックの有無、MOD、バージョン、ネットワークアドレス）をサーバーに書き込み、20秒ごとに書き直します。60秒間書き直されていない情報は、ホストがいなくなったものとして「試合を探す」に表示されません。
- **引き合わせと中継：** 参加するとき、2台のコンピューターはまずサーバーを通じてアドレスを交換し、直接つなごうとします。約9秒以内につながらなければ、試合の通信はサーバーを通ります（中継）。

wkbaiのために、サーバーに特別なものは必要ありません。サーバーモジュールもスクリプトもランキングもいらず、Nakama本体といくつかの設定だけで動きます。wkbaiのソースには、そのまま使える構成が`server`フォルダーにあります。このガイドではそのフォルダーを使います。wkbaiのソースの入手先は、`wkbai.exe`の横にある`SOURCE.txt`に書いてあります。

## 動かす場所を選ぶ <!-- #choose-where-it-runs -->

| | レンタルサーバー（VPS） | 自分のPC |
|---|---|---|
| 向いている用途 | 大勢が使う、いつも動いているサーバー | お試し、数人の友人、インターネット越しのLANパーティー |
| 費用 | わずかな月額料金（1CPU、メモリ1～2GBで十分） | 無料。ただしPCをつけておく必要あり |
| アドレス | ドメイン名、HTTPSあり | 自分のインターネットアドレスとポート、HTTPSなし |
| 必要なもの | Linuxサーバーとドメイン名 | Docker Desktopと、ルーターで開いたポート |

どんなものか試すだけなら、[自分のPC](#way-b-on-your-own-windows-pc)から始めます。ほかの人が頼りにするサーバーには、[レンタルサーバー](#way-a-on-a-rented-server)を使います。

## 方法A：レンタルサーバーで動かす <!-- #way-a-on-a-rented-server -->

Nakama、そのデータベース（PostgreSQL）、Caddy（Let's Encryptから無料のHTTPS証明書を取得するウェブサーバー）、必要ならSTUNサーバーを用意します。どれもDockerの中で動きます。

### 1. サーバーと名前を用意する <!-- #1-rent-a-server-and-a-name -->

1. ホスティング会社から小さなLinuxサーバーを借ります。ここではUbuntu 24.04 LTS（64ビット）を前提にします。公開IPアドレスを控えておきます。
2. ドメイン名を取得するか、持っているドメインのサブドメインを使います。例：`games.example.org`。
3. ドメインのDNS設定で、その名前に、サーバーのIPアドレスを指す**Aレコード**を追加します（サーバーにIPv6アドレスがあれば、AAAAレコードも）。名前がどこでも通じるようになるまで、しばらくかかることがあります。

### 2. Dockerをインストールする <!-- #2-install-docker -->

SSHでサーバーにログインし、Dockerのドキュメントにあるとおりにインストールスクリプトを実行します。

```sh
curl -fsSL https://get.docker.com -o get-docker.sh
sudo sh get-docker.sh
```

動作を確かめます。

```sh
sudo docker run hello-world
```

Dockerからの短い挨拶が表示されます。スクリプトはDocker Compose（`docker compose`）もインストールします。以下の手順では、自分のユーザーを`docker`グループに加えていなければ、`docker`の前に`sudo`を付けてください。

### 3. ファイアウォールを開く <!-- #3-open-the-firewall -->

サーバーでは、次のポートをインターネットに開く必要があります。

| ポート | 用途 |
|---|---|
| TCP 22 | SSH。引き続きログインするため |
| TCP 80 | Caddy。証明書の取得と更新のため |
| TCP 443 | HTTPS：wkbaiのサインイン、ゲームの一覧、リアルタイム接続 |
| UDP 3478 | STUNサーバー（動かす場合。手順6） |

Ubuntu自身のファイアウォールでは、次のようにします。

```sh
sudo ufw allow 22/tcp
sudo ufw allow 80/tcp
sudo ufw allow 443/tcp
sudo ufw allow 3478/udp
sudo ufw enable
```

多くのホスティング会社では、ウェブの管理画面にもファイアウォールがあります。そこでも同じポートを開きます。

このサーバーでは、7350、7351、5432を決して開かないでください。Nakama自身のポートとデータベースは内部にとどめ、インターネットとやり取りするのはCaddyだけです。[ポート](#the-ports)を参照してください。

### 4. サーバーフォルダーを入手する <!-- #4-get-the-server-folder -->

wkbaiのソースの`server`フォルダーをサーバーにコピーします。たとえば`git`を使います。

```sh
git clone <the address of wkbai's source>
cd wkbai/server
```

ファイル転送ツール（SFTP、`scp`）でフォルダーをコピーし、`cd`で中に入ってもかまいません。中身は次のとおりです。

- `docker-compose.yml`：四つのプログラムと、その起動のしかた
- `nakama.yml`：wkbai用のNakamaの設定
- `Caddyfile`：自分のドメインのHTTPS
- `make_env.py`：キーを書き出すスクリプト
- `README.md`：同じ手順の短い説明

### 5. キーを作る <!-- #5-make-your-keys -->

```sh
python3 make_env.py games.example.org
```

自分のドメイン名を使ってください。同じ場所に`.env`ファイルができ、ドメインと、Nakamaに初期値のあるすべての項目の新しい無作為なキーが書き込まれます（[キー](#the-keys)を参照）。プレイヤーが入力する内容も表示されます。

```
Players set, on the Options page (Online):
  Nakama server:      https://games.example.org
  Nakama server key:  wkbai-...
```

`.env`は安全に保管し、別の場所にもコピーを取っておきます。なくして新しいキーを作ると、すべてのプレイヤーが新しいサーバーのキーを入力し直すことになります。`make_env.py`が既存の`.env`を上書きすることはありません。

### 6. 起動する <!-- #6-start-it -->

```sh
docker compose up -d
docker compose --profile stun up -d
```

1行目でNakama、PostgreSQL、Caddyが起動します。2行目ではSTUNサーバー（coturn、STUNのみ）も起動します。なくてもかまいませんが、おすすめします。プレイヤーに自分の公開アドレスを教えるもので、家庭のネットワークどうしの直接接続の多くに必要です。自分のSTUNサーバーがなければ、プレイヤーは公開のものを使います。

Nakamaの起動を見守ります。

```sh
docker compose logs -f nakama
```

ログに`Startup done`と出れば準備完了です。Ctrl+Cで表示を終えます。サーバーは動き続けます。サーバーが再起動した後も、コンテナーは自動で起動します。

### 7. 外から確かめる <!-- #7-check-it-from-outside -->

どのコンピューターからでもかまいません。

```sh
curl https://games.example.org/healthcheck
```

答えは`{}`です。このアドレスをブラウザーで開いてもかまいません。うまくいかないときは、[困ったとき](#problems)を参照してください。

### 8. プレイヤーに知らせる <!-- #8-tell-the-players -->

`make_env.py`が表示した2行と、STUNサーバーを起動したならそのアドレス（`games.example.org:3478`）をプレイヤーに伝えます。サーバーのキーは全プレイヤーの設定に入るもので、秘密ではありません。アドレスと一緒に公開してもかまいません。続いて[wkbaiを設定します](#set-up-wkbai)。

## 方法B：自分のWindows PCで動かす <!-- #way-b-on-your-own-windows-pc -->

自分のPCのDocker Desktopで、Nakamaとそのデータベースを動かします。同じPCでいつもどおり遊べます。

### 1. Docker Desktopをインストールする <!-- #1-install-docker-desktop -->

1. docker.comからWindows用のDocker Desktopをダウンロードし、インストールします。WSL 2を使うので、求められたらインストーラーに有効化させ、再起動を求められたら再起動します。
2. Docker Desktopを起動し、エンジンが動いていると表示されるまで待ちます。
3. PowerShellを開いて確かめます。

   ```
   docker run hello-world
   ```

### 2. ファイルのフォルダーを作る <!-- #2-make-a-folder-with-the-files -->

1. wkbaiのソースの`server`フォルダーを、`C:\nakama`など自分のフォルダーにコピーします。必要なのは`nakama.yml`と`make_env.py`です。
2. キーを作ります。名前は、点が入っていれば何でもかまいません。自宅用の構成では使わないので、表示される`https://`の行は無視できます。

   ```
   cd C:\nakama
   python make_env.py home.example
   ```

   これにはPython（python.orgかMicrosoft Storeから入手）が必要です。Pythonがなければ、`.env`ファイルをメモ帳で自分で書きます。名前は[キー](#the-keys)にあるものと同じにし、値はそれぞれ長い無作為な文字列にします。使えるのは英字、数字、`-`、`_`だけです。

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

3. 同じフォルダーに、次の内容の`docker-compose.home.yml`ファイルを作ります。`server`フォルダーの構成からCaddyとSTUNを除き、Nakamaのポートを自分のPCで開いたものです。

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

   Heroic Labs自身の例のファイルは、データベースのポートとコンソールをネットワーク全体に開きますが、このファイルは開きません。

### 3. 起動する <!-- #3-start-it -->

```
cd C:\nakama
docker compose -f docker-compose.home.yml up -d
docker compose -f docker-compose.home.yml logs -f nakama
```

`Startup done`と出るまで待ち、Ctrl+Cを押します。ブラウザーで`http://127.0.0.1:7350/healthcheck`を開くと、`{}`と表示されます。

Nakamaが設定ファイルを読めないとログに出るときは、`volumes`の行に、ファイルの完全なパスを、Heroic LabsのDockerガイドにあるWindowsでの書き方で書きます。例：`/c/nakama/nakama.yml:/nakama/data/wkbai.yml:ro`。

### 4. 友人が入れるようにする <!-- #4-let-your-friends-in -->

自分のPCでは、wkbaiは`http://127.0.0.1:7350`でサーバーにつながります。よそにいるプレイヤーには、ルーターを通る道が必要です。

1. ルーターの設定で、**TCPポート7350**を自分のPCのローカルアドレス（例：`192.168.1.20`）に転送します。ルーターの説明書で「ポート転送」（port forwarding）を探してください。
2. Windows Defenderファイアウォールに尋ねられたら、TCP 7350の受信を許可します。尋ねられなければ、受信の規則を追加します。
3. 自分の公開インターネットアドレスを調べます（自分のIPアドレスを表示するウェブサイトならどれでもわかります）。友人は**Nakamaサーバー**に`http://<that address>:7350`と入力します。
4. 家庭の回線では、公開アドレスがときどき変わるのが普通です。無料のダイナミックDNSを使えば、同じ名前がいつもそのアドレスを指すようにできます。

転送するのは7350だけです。7351（コンソール）は決して転送しないでください。

この方法にはHTTPSがありません。サインインのトークンは、暗号化されずにインターネットを通ります。友人どうしなら問題ありませんが、公開サーバーには[レンタルサーバー](#way-a-on-a-rented-server)を使ってください。

インターネット事業者によっては、一つの公開アドレスを多くの契約者で共有しています（キャリアグレードNAT）。その場合、ポート転送は働きません。ルーターに表示される自分のアドレスが、ウェブサイトに表示されるものと違えば、それに当たります。代わりにレンタルサーバーを使ってください。

## wkbaiを設定する <!-- #set-up-wkbai -->

サーバーの持ち主も含め、すべてのプレイヤーが一度だけ行います。

1. **オプション**を開き、**オンライン**のページに進みます。
2. **Nakamaサーバー：** アドレスです。例：`https://games.example.org`（レンタルサーバー）、`http://203.0.113.5:7350`（誰かの自宅のPC）、`http://127.0.0.1:7350`（サーバーがこのPCにある場合）。必ず`https://`か`http://`を付け、標準のものでなければポートも付けます。
3. **Nakamaサーバーのキー：** サーバーの`.env`にある`SERVER_KEY`です。
4. **ゲーム一覧での名前：** 「試合を探す」で、このサーバーの試合の見出しになる名前です。40文字までの好きな名前で、コミュニティの名前などを付けます。空なら「Nakama」になります。
5. **Nakamaサーバー経由のゲーム：** **直接接続に失敗したら**のままにします。
6. **STUNサーバー（公開アドレス）：** サーバーがSTUNサーバーも動かしているなら`games.example.org:3478`、そうでなければ空のままにします。
7. **OK**を押します。wkbaiはすぐにサインインします。

各設定の説明は[オンライン](../options/online.md)にあります。設定は`wkconfig.json`に次のように保存されます。

```json
"matchmaking": {
  "nakama": { "server": "https://games.example.org", "serverKey": "wkbai-...", "title": "Example League", "relay": "auto" },
  "stun": "games.example.org:3478"
}
```

## 動作を確かめる <!-- #check-that-it-works -->

1. **マルチプレイ**を開き、**試合を探す**タブに進みます。ローカルネットワークの試合の下に、サーバーの名前の見出しがあります。wkbaiがサインインしている間は「（サインイン中）」、準備ができて誰もホストしていなければ「（試合が見つかりません）」と出ます。「（失敗：……）」と出たら、[困ったとき](#problems)を参照してください。
2. 試合をホストします。**新しいゲーム**タブでマップを選び、**作成**を押します。ホストのロビーで、[公開先](../ui/frontend/multiplayer/host.md#offer-on)の行にある自分のサーバーにチェックを入れます。準備のできていないサーバーは灰色で、状態が表示されます。マウスを合わせると理由がわかります。
3. 別のコンピューター（同じ設定のもの）では、数秒以内にサーバーの見出しの下に試合が現れます。自分の試合は、自分の一覧には決して表示されません。
4. その試合に参加します。まず直接接続を試し、約9秒以内につながらなければ、wkbaiは自動で中継に切り替えます。

wkbaiは、起動時と、「オンライン」のページの設定を変えて「OK」を押すたびにサインインします。サーバーがまだ動いていなかったなどの理由でサインインに失敗すると、「試合を探す」を開いている間か、そのサーバーで試合を公開している間、約15秒ごとにやり直します。接続が切れたときは、wkbaiのどの画面にいても、サーバーが応答するまで自動でやり直します。

wkbaiは、起きたことをコンソールにも書き出します。`Matchmaking: Nakama`で始まる行です（例：`signed in at ...`、`sign-in failed: ...`）。

## 困ったとき <!-- #problems -->

| 「試合を探す」の表示 | 意味 | 対処 |
|---|---|---|
| （オフ：サーバーが未設定です……） | **Nakamaサーバー**の欄が空。 | アドレスを入力し、「OK」を押す。 |
| （失敗：……から応答がありません） | wkbaiがそのアドレスにまったくつながらない。 | アドレス、`http`か`https`か、ポートを確かめる。サーバーは動いているか（`docker compose ps`）。ファイアウォール、ホスティングの管理画面、ルーターでポートは開いているか。ブラウザーで`/healthcheck`は応答するか。 |
| （失敗：サーバーにサインインを拒否されました（……）） | サーバーは応答したが、キーを受け付けなかった。 | サーバーの`SERVER_KEY`を、空白を入れずに正確に入力する。空欄は`defaultkey`の意味になり、この手順で作ったサーバーは受け付けない。 |
| （失敗：サインインに対するサーバーの応答を解釈できませんでした） | そのアドレスで、ウェブページなど、Nakama以外のものが応答した。 | アドレスを確かめる。独自のリバースプロキシを使っているなら、すべてをNakamaのポート7350に渡しているか確かめる。 |
| （失敗：リアルタイム接続：……） | サインインはできたが、リアルタイム接続（`/ws`のWebSocket）ができなかった。 | リバースプロキシかファイアウォールがWebSocketを遮っている。`server`フォルダーのCaddyは通す。 |
| （失敗：サーバーとの接続が切れました） | サーバーが止まったか、ネットワークが切れた。 | 待つ。wkbaiは15秒ごとに自動でサインインし直し、そこでホストしている試合を再び一覧に載せる。続くようならサーバーを確かめる。 |
| 試合が現れては消える | ホストがやめたか、サーバーとの接続を失った。60秒間書き直されていない情報は表示されない。基準はサーバーの時計なので、プレイヤーのPCの時計がずれていても関係ない。 | ホストに尋ねる。ホストがまだ試合を公開していれば、ホストのwkbaiがサインインし直すと再び現れる。 |
| 参加しても必ずしばらくして終わる | 直接接続ができず、中継もオフか応答がない。 | 参加する側のPCで、**Nakamaサーバー経由のゲーム**を**直接接続に失敗したら**か**常に**にする。 |
| 試合が灰色で「別バージョン」と出る | ホストのwkbaiのバージョンが異なる。 | 両方のプレイヤーが同じバージョンを使う。 |

直接接続ができれば、参加が速くなり、サーバーの負担も減ります。次のものが役立ちます。

- STUNサーバー（自分のもの、または初期設定の公開のもの）。互いに自分の公開アドレスがわかります。
- ホストのルーターで、ゲーム自身のポートであるUDPポート1234（[hostPort](../options/config-file.md#hostport)）をホストのPCに転送すること。必須ではありません。ほとんどのルーターでは、wkbaiが自動で道を開きます。

## ポート <!-- #the-ports -->

| ポート | プログラム | インターネットに開くか |
|---|---|---|
| TCP 7350 | Nakama：サインイン、ゲームの一覧、リアルタイム接続（HTTPとWebSocket）。wkbaiが使うNakamaのポートはこれだけ。 | 自宅のPC：開く（転送する）。レンタルサーバー：開かない。Caddyが転送する。 |
| TCP 443、TCP 80 | Caddy：7350の手前のHTTPSと、証明書 | レンタルサーバー：開く |
| UDP 3478 | STUNサーバー（coturn） | 動かすなら開く |
| TCP 7351 | Nakamaのコンソール | 決して開かない |
| TCP 7349 | NakamaのgRPC API（wkbaiは使わない） | 開かない。`server`フォルダーの構成では公開されない |
| TCP 5432 | データベース | 決して開かない |

## キー <!-- #the-keys -->

新しいNakamaサーバーは、広く知られた初期値のキーで起動します。Heroic Labsの設定ガイドは、公開する前に変えるよう求めています。`make_env.py`は、それぞれの新しい無作為な値を`.env`に書き込み、`docker-compose.yml`がそれをNakamaに渡します。

| `.env`での名前 | Nakamaの設定 | 初期値 | 内容 |
|---|---|---|---|
| `SERVER_KEY` | `socket.server_key` | `defaultkey` | すべてのクライアントがサインインのときに送るキー。プレイヤーは**Nakamaサーバーのキー**に入力する。秘密ではない。 |
| `SESSION_KEY` | `session.encryption_key` | `defaultencryptionkey` | プレイヤーのセッショントークンに署名する。秘密。 |
| `REFRESH_KEY` | `session.refresh_encryption_key` | `defaultrefreshencryptionkey` | 更新用トークンに署名する。秘密。 |
| `CONSOLE_USER`, `CONSOLE_PASSWORD` | `console.username`, `console.password` | `admin`, `password` | コンソールへのログイン。秘密。 |
| `CONSOLE_SIGNING_KEY` | `console.signing_key` | | コンソールのログインに署名する。秘密。 |
| `HTTP_KEY` | `runtime.http_key` | `defaulthttpkey` | サーバー間の呼び出し用。wkbaiは使わないが、初期値のままにしてはならない。秘密。 |
| `POSTGRES_PASSWORD` | データベースのパスワード | | 使うのはNakamaだけ。秘密。 |

秘密のキーは、後から変えても問題ありません。プレイヤーがもう一度サインインするだけです。`SERVER_KEY`を変えると、すべてのプレイヤーが新しいキーを入力する必要があります。

## nakama.ymlの設定 <!-- #the-settings-in-nakamayml -->

`server`フォルダーの`nakama.yml`は、wkbaiのためにNakamaの初期値をいくつか変えています。そのまま使ってください。

- **`session.token_expiry_sec: 3600`：** セッションは1時間続きます。wkbaiは切れる前にサインインし直します。
- **`socket.max_message_size_bytes: 8192`：** 中継される試合は、約3.3KBのメッセージを送ります。Nakamaの初期設定の上限は4096バイトです。
- **`socket.outgoing_queue_size: 256`：** 遅いプレイヤーに宛てたメッセージがいくつたまると、Nakamaがそのプレイヤーを切断するかです。中継される試合は、開始時に大量のデータを送ります。wkbai自身は、1人のプレイヤーに宛てて同時に送るゲームのメッセージを32個までにし、届くまで待ちます。そのため、遅い回線の参加者も切断されず、参加に時間がかかるだけです。

## HTTPS <!-- #https -->

wkbaiは`https://`のアドレスに対応しています。その場合、リアルタイム接続にも暗号化されたWebSocket（`wss://`）を自動で使います。ほかに設定するものはありません。Windows自身のHTTPSを使うので、証明書は、Let's Encryptのもののように、Windowsが信頼するものでなければなりません。自己署名の証明書は拒否されます。

- `server`フォルダーのCaddyは、このすべてを行います。
- 独自のリバースプロキシ（nginx、Apache、Traefik）を使うなら、`/ws`でのWebSocketへの切り替えも含めて、すべてをNakamaのポート7350に転送します。
- Nakama自身もHTTPSを提供できますが（`socket.ssl_certificate`と`socket.ssl_private_key`）、Heroic Labsの設定ガイドは、本番環境では推奨しないとしています。

## コンソール <!-- #the-console -->

Nakamaにはウェブのコンソールがあります。アカウントと保存された試合の情報を見たり、アカウントを禁止したりできます。サーバー自身からしか接続できません（ポート7351）。

- **自分のPCの場合：** `http://127.0.0.1:7351`を開きます。
- **レンタルサーバーの場合：** 自分のPCからSSHトンネルを開き、自分のPCで`http://127.0.0.1:7351`を開きます。

  ```sh
  ssh -L 7351:127.0.0.1:7351 you@games.example.org
  ```

`.env`の`CONSOLE_USER`と`CONSOLE_PASSWORD`でログインします。誰かが試合をホストしている間、その情報はコレクション`wkbai_games`のストレージオブジェクトとして見えます。

## 更新 <!-- #updating -->

1. NakamaのGitHubページ（github.com/heroiclabs/nakama/releases）で、新しいバージョンのリリースノートを読みます。
2. [バックアップ](#backups)を取ります。
3. `docker-compose.yml`（または`docker-compose.home.yml`）で、`image: heroiclabs/nakama:3.41.0`のバージョンを新しいものに変えます。
4. 新しいバージョンで再起動します。

   ```sh
   docker compose pull
   docker compose up -d
   ```

   （自宅のPCでは`-f docker-compose.home.yml`を付けます。）データベースは、起動のたびに、Nakamaが動き始める前に更新されます（`nakama migrate up`）。

wkbaiは、`server`フォルダーにあるバージョン、Nakama 3.41.0でテストしました。Heroic LabsのDockerガイドには3.37.0が載っていて、さらに新しいバージョンも出ています（執筆時点で3.42.0）。wkbaiが使うのはNakamaの基本機能（デバイスでのサインイン、ストレージ、中継される試合）だけなので、新しい3.xのバージョンでも使えるはずですが、ほかの人が使うサーバーを変える前にテストしてください。

ほかのプログラムも同じように更新します。`postgres:16-alpine`と`caddy:2`は、`docker compose pull`で修正を受け取れます。中身の入ったデータベースでは、自分でデータを移さないかぎり、PostgreSQLのメインバージョン（16）を変えないでください。

## バックアップ <!-- #backups -->

すべてはデータベースにあります。アカウントと、現在の試合の情報です。プレイヤーはサインインし直せば新しいアカウントを得られるので、どれも貴重なものではありません。大切なのは`.env`なので、コピーを取っておきます。

それでもデータベースを保存したいときは、次のようにします。

```sh
docker compose exec postgres pg_dump -U postgres nakama > nakama-backup.sql
```

- `docker compose down`は、すべてを止め、データは残します。
- `docker compose down -v`は、データベースも削除します。最初からやり直すときだけ使います。

## データベースについて <!-- #about-the-database -->

Heroic Labsが公式に対応しているのはCockroachDBで、NakamaはPostgreSQL互換のどのデータベースでも動きます。Heroic LabsのDockerガイドはPostgreSQLを使っていて、wkbaiの`server`フォルダーも同じです（PostgreSQL 16）。ゲーム一覧のサーバーなら、PostgreSQLで十分です。

## 知っておきたいこと <!-- #things-to-know -->

- **費用：** ゲームの一覧自体の負担はごくわずかです。ホストされている試合ごとに20秒に1回の小さな書き込みと、「試合を探す」を見ているプレイヤーごとに数秒に1回の一覧の要求だけです。中継される試合では、その通信がすべてサーバーを通ります。開始時に約120KB、その後は絶え間なく続きます。そのため、ほとんどの試合を直接つなげるSTUNサーバーが、最も大きな節約になります。
- **アドレスは見えます：** 試合の情報には、ほかのゲームのサーバー一覧と同じく、ホストの公開アドレスとローカルネットワークのアドレスが含まれます。サーバーを使う全員に見えます。
- **管理者による監視はありません：** サーバーのキーを持つ人は誰でもサインインし、試合を一覧に載せられます。各アカウントが書き込めるのは自分の情報だけですが、迷惑な掲載もありえます。コンソールでアカウントを禁止できます。
- **サーバーは一度に一つ：** wkbaiが表示するのは、一つのNakamaサーバーの試合です。一緒に遊びたいプレイヤーは、同じサーバーを使う必要があります。

> wkbai：オリジナル版のオンラインプレイは、今はもうないGameSpyを使っていました。このサーバーは、wkbai独自の代わりです。wkbaiはHeroic Labsとは提携していません。
