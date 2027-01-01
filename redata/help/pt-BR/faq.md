---
title: Perguntas e respostas
order: 920
translation-of: aec137de788a
---

# Perguntas e respostas <!-- #questions-and-answers -->

Respostas curtas para perguntas comuns, cada uma com um link para a explicação completa.

## Primeiros passos <!-- #getting-started -->

**Preciso do jogo original?**
Sim. O wkbai não contém nenhuma parte de *Warrior Kings: Battles*; ele lê os arquivos da sua cópia ([instalar o wkbai](install.md)).

**O wkbai altera a pasta do meu jogo?**
Não. Ele só lê a pasta. Jogos salvos, configurações e todo o resto vão para a pasta do wkbai e para a sua pasta pessoal ([arquivos e pastas](files.md)).

**Ele roda no Linux ou no Mac?**
Ainda não: por enquanto, o wkbai só roda no Windows de 64 bits.

**Por que a primeira inicialização é tão lenta?**
O wkbai prepara os shaders uma vez para a sua placa de vídeo e os guarda. Nas próximas vezes, ele abre muito mais rápido ([solução de problemas](troubleshooting.md#the-game-runs-slowly)).

**Como volto às configurações padrão?**
Feche o wkbai e exclua `wkconfig.json` da pasta dele. Você também perde as suas teclas, e o wkbai procura o jogo de novo ([solução de problemas](troubleshooting.md#wkbai-doesnt-start)).

## Jogo <!-- #playing -->

**Por onde começo?**
Pela [sua primeira escaramuça](getting-started.md) ou pelos [tutoriais](ui/frontend/tutorial.md).

**Como consigo ajuda sobre um botão ou uma unidade?**
Aponte para ele e pressione F1, ou clique com o botão direito e escolha Ajuda ([usar a ajuda](using-help.md)).

**Posso mudar as teclas?**
Sim, todas, com duas teclas por ação ([Teclado](options/controls/keyboard.md)).

**Posso carregar meus jogos salvos do jogo original?**
Sim. O wkbai lê e grava jogos salvos no formato do original ([jogos salvos e gravações](mechanics/saves-and-replays.md)).

**Posso continuar uma campanha que comecei no jogo original?**
Não. O wkbai guarda as campanhas em arquivos próprios e não lê os perfis do original ([Campanha](ui/frontend/campaign.md)).

**Por que é noite? Por que meus campos estão vazios?**
Você ligou o dia e a noite ou as estações na aba [Estações e tempo](ui/frontend/skirmish/weather.md) da sala. No início, eles estão desligados. Veja [dia e noite](mechanics/day-night.md) e [estações e tempo](mechanics/seasons-weather.md).

**Por que meus camponeses param de trabalhar ao anoitecer?**
Com dia e noite ligados, eles podem dormir em casa à noite, e os lavradores podem passar o inverno abrigados ([camponeses à noite e no inverno](mechanics/peasant-lodging.md)).

**Existem trapaças?**
Não os códigos do original no bate-papo. Numa escaramuça, você pode ligar o [Modo de trapaça](ui/frontend/skirmish/weather.md#cheat-mode), que abre as [ferramentas de desenvolvedor e de trapaça](controls/developer-tools.md). Ele nunca está disponível no multijogador.

**Posso acelerar ou desacelerar o jogo?**
Sim, com + e − no teclado numérico: cada toque dobra a velocidade ou a reduz à metade ([barra superior](ui/hud/top-bar.md)).

**Posso assistir a uma partida de novo?**
Ligue Gravar partida nas configurações da sala antes de começar e, depois, abra Carregar jogo > Gravações ([jogos salvos e gravações](mechanics/saves-and-replays.md#recordings)).

## Adversários e multijogador <!-- #opponents-and-multiplayer -->

**Os generais da IA são passivos demais ou difíceis demais. O que posso mudar?**
Na sala, o nível deles, IA agressiva, a IA ministerial ou uma IA em Lua ([adversários da IA](mechanics/ai-opponents.md)).

**Posso jogar contra pessoas que têm o jogo original?**
Não. O wkbai tem o próprio jogo em rede; o serviço online do original, o GameSpy, não existe mais ([Multijogador](mechanics/multiplayer.md)).

**Como jogo pela internet?**
Crie uma partida e passe o seu endereço aos amigos, ou use um servidor de busca de partidas ([Multijogador](ui/frontend/multiplayer/index.md), [opções Online](options/online.md), [hospedar um servidor Nakama](multiplayer/nakama-server.md)).

## Mods e aparência <!-- #mods-and-the-look -->

**Posso usar mods como o WKB Plus?**
Sim. O wkbai os carrega como o original, e a tela Mods permite ligá-los, desligá-los e definir a ordem deles ([Mods](ui/frontend/mods.md)).

**Ele pode ter a aparência do original?**
Sim. Defina `enhancedGraphics` como `false` em `wkconfig.json` ([configurações sem menu](options/config-file.md#enhancedgraphics)) ou ponha as opções gráficas no nível Original ([gráficos](options/graphics/index.md)).

**Meu computador é lento. O que devo reduzir?**
[Num computador mais lento](options/graphics/index.md#on-a-slower-computer) lista as configurações, começando pelas que mais ajudam.

## Problemas <!-- #problems -->

**O wkbai travou e fechou. E agora?**
Ele salvou um relatório da falha e disse onde. Veja [quando o wkbai trava](troubleshooting.md#when-wkbai-crashes).

**O wkbai é feito pelos criadores do jogo?**
Não. É um projeto independente de fãs, sem afiliação com a Black Cactus Games nem com os detentores dos direitos de *Warrior Kings* ([sobre o wkbai](about.md)).
