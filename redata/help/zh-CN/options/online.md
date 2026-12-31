---
title: 联机
order: 60
translation-of: f817e56c6665
---

# 联机 <!-- #online -->

在线匹配：由一台服务器向所有人列出已创建的房间，这样局域网以外的玩家也能在[多人游戏 > 查找游戏](../ui/frontend/multiplayer/index.md#find-games)中找到并加入。wkbai 使用 Nakama 服务器（Heroic Labs 的自由软件），任何人都可以架设；wkbai 没有内置官方服务器。局域网中的游戏不需要这些就能找到。

想自己架设服务器，请看[架设 Nakama 服务器](../multiplayer/nakama-server.md)。想用别人的服务器，请向其主人索取地址和密钥，填在这里。

按“确定”后更改生效：wkbai 会用新设置重新登录。如果你正通过该服务器创建或加入游戏，则在那局结束后生效。

![联机页](shot:options-online)

## Nakama 服务器 <!-- #nakama-server -->

服务器地址，以 `https://` 或 `http://` 开头；如果不是常用端口，还要加上端口。例如：

- `https://games.example.org`：使用 HTTPS 和常用端口的服务器；
- `http://203.0.113.5:7350`：某人家用电脑上的服务器（7350 是 Nakama 自己的端口）；
- `http://127.0.0.1:7350`：本机上的服务器。

留空（默认）：在线匹配关闭，“查找游戏”中会有说明。没有填写服务器时，**Nakama 服务器密钥**、**在游戏列表中的名称**和**通过 Nakama 服务器联机**都是灰色的。

wkbai 在启动时和你更改这些设置时登录。与服务器的连接中断后，它会自动重新登录（每 15 秒尝试一次），并重新列出你创建的游戏。通过服务器连接的玩家需要重新加入；直接连接的玩家可以继续游戏。如果登录失败，“查找游戏”会在该服务器的标题下显示原因；各种消息的含义见[常见问题](../multiplayer/nakama-server.md#problems)。

## Nakama 服务器密钥 <!-- #nakama-server-key -->

服务器的密钥（Nakama 的 `socket.server_key`），由服务器主人提供。请准确输入。留空：`defaultkey`，即新 Nakama 服务器最初的密钥；按[指南](../multiplayer/nakama-server.md#the-keys)架设的服务器有自己的密钥。密钥只表明这是哪台服务器；它不是密码，该服务器的所有玩家用的都是同一个。

## 在游戏列表中的名称 <!-- #its-name-in-the-game-list -->

该服务器的游戏在“查找游戏”中的标题，也是房主的[发布到](../ui/frontend/multiplayer/host.md#offer-on)一行中显示的服务器名称，最多 40 个字符。只有你自己看得到，所以可以随便取，例如你所在社区的名字。留空：“Nakama”。

## 通过 Nakama 服务器联机 <!-- #games-through-the-nakama-server -->

找到游戏后，它的网络数据怎么走：

- **直接连接失败时**（默认）：两台电脑直接连接；如果约九秒内连不上（有些路由器会阻挡），数据就改走 Nakama 服务器。
- **始终：** 总是经过服务器。速度较慢，但在任何路由器后面都能用。
- **从不：** 只直接连接。连不上就无法加入。

这里与房主的设置无关，由加入的玩家自己的设置决定。经服务器中转的游戏，全部数据都压在服务器上，所以它的主人可能会请你保持**直接连接失败时**。

## STUN 服务器（公网地址） <!-- #stun-server-public-address -->

告诉你的电脑它的公网地址，好让其他玩家直接连接：`host:port`。留空：`stun.l.google.com:19302`。输入 `none` 则不使用。只有通过 Nakama 服务器创建或加入游戏时才会询问它。

按[指南](../multiplayer/nakama-server.md#6-start-it)架设的服务器可以运行自己的 STUN 服务器：这时填它的名称和端口 3478，例如 `games.example.org:3478`。没有公网地址，两个家庭网络之间很少能直接连接，游戏就会走中转。

## 以帧同步方式创建房间 <!-- #host-games-in-lockstep -->

标签为“以帧同步方式创建房间（每台电脑各自运行游戏）”。开（默认）：在你创建的游戏中，每台电脑都根据你转发的命令各自运行游戏，你的电脑则在过程中不断比对各方的游戏状态（[房主](../mechanics/multiplayer.md#the-host)）。数据量约为原来的七分之一。关闭：游戏只在你的电脑上运行，再发送给其他玩家，和 wkbai 早期版本一样。这项设置只对你创建的游戏有效；加入别人的游戏时，由房主的设置决定。

## 录制我加入的多人游戏（帧同步） <!-- #record-the-multiplayer-games-i-join-lockstep -->

开：你加入的每局帧同步游戏都会录制在你的电脑上，存放于 `saved\Recordings`，房主不录制也一样。关闭（默认）：只有房主录制时你才录制（[录像](../mechanics/saves-and-replays.md#recordings)）。中途加入的游戏从你加入时开始录制。

## 观战中继服务器 <!-- #spectator-relay -->

大厅中显示**观战：通过中继服务器**时，你创建的游戏把观战者送往这个[观战中继服务器](../multiplayer/spectator-relay.md)地址：`host` 或 `host:port`（中继服务器自己的端口是 1235）。留空（默认）：无，观战者只能直接加入你的游戏观看。

## 观战中继服务器密钥 <!-- #spectator-relay-key -->

由中继服务器的运营者提供，显示为星号。留空：无，用于接受任何房主的中继服务器。设有密钥的中继服务器会拒绝密钥错误的房主，你的大厅会显示这一情况。

## 提示 <!-- #tips -->

- 这些设置保存在设置文件的 `matchmaking` 下（中继服务器的在 `spectatorRelay` 和 `spectatorRelayKey` 下）。
- 架设自己的 Nakama 服务器：[架设 Nakama 服务器](../multiplayer/nakama-server.md)有分步说明。

> wkbai：原版的联机依靠 GameSpy，它早已不复存在。这里是 wkbai 自己的功能。
