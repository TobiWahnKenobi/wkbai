---
title: Criar campanhas e missões
order: 235
translation-of: 2483cbc6a02a
---

# Criar campanhas e missões <!-- #making-campaigns-and-missions -->

No wkbai, uma campanha é um arquivo, `campaign.json`, e os objetivos, gatilhos, janelas de texto e percursos de câmera de uma missão também podem ser um arquivo, `mission.json`. Os dois são texto puro; por isso, dá para fazer uma campanha sem as ferramentas do original e distribuí-la em um [mod](mods.md). A tela da campanha lista todas as campanhas que encontra, com a Fazedor de reis em primeiro lugar ([a tela da campanha](help:ui/frontend/campaign)).

## campaign.json <!-- #campaignjson -->

Uma campanha é o arquivo `Campaigns\<id>\campaign.json`, em que `<id>` é o nome da campanha. Ele é lido de um mod (formato 3, [mods](mods.md#mod-format-3)), de `saved\Campaigns\<id>\` na sua [pasta de usuário](../files.md#your-own-folder) ou dos dados do jogo.

- **A Fazedor de reis** é convertida do arquivo `Campaigns\Kingmaker.cam` do original no carregamento, de modo que nada do jogo é copiado, e se joga exatamente como antes: as mesmas províncias, vizinhas, generais e distribuição. Um `Kingmaker\campaign.json` em um mod ou em `saved` substitui a conversão; assim, um mod pode mudar a Fazedor de reis.
- **O tipo:** `conquest` (um mapa de vizinhas, como na Fazedor de reis), `chapters` (os nós em sequência) ou `branching` (a maneira de vencer um nó decide o que vem depois; veja abaixo).
- **A campanha:** o nome, a imagem do mapa da campanha (sem ela, o mapa é um painel simples com os marcadores e nomes dos nós), a história mostrada no começo, as opções iniciais (os recursos e avanços iniciais da Fazedor de reis ou um começo fixo), o primeiro nó, se os nós vencidos podem ser jogados de novo e o que passa de um nó para o seguinte (os itens levados adiante: todos, nenhum ou uma lista).
- **Um calendário:** um ano e uma estação iniciais, que avançam uma estação, um ano ou algumas estações a cada nó vencido. A data fica guardada na campanha, e a estação dela é a estação inicial do nó.
- **O ambiente:** dia e noite, estações, tempo, latitude e clima, na mesma forma do `environment` de uma [pasta de mapa](../ui/editor/map-format.md), para a campanha inteira e para cada nó. Uma campanha sem eles se joga como a Fazedor de reis, com tudo isso desligado.
- **Um nó** é uma batalha: o nível, o nome, o bônus e o texto da história, a região no mapa e o marcador, os vizinhos, os nós que precisam ser vencidos antes (`requires`), os nós que ele abre (`unlocks`) e o nível de cada general da IA (Recruta, Veterano, Elite; [adversários da IA](ai-opponents.md)). Os generais da história podem ser postos em nós escolhidos; os demais são distribuídos por nível, a partir da semente da campanha.
- **O texto** é escrito no próprio arquivo ou indicado pela chave de uma linha dos textos do jogo (`Languages\Language.txt` ou os acréscimos de um mod).
- Um nó está vencido quando o script dele chama `CONQUER_LEVEL`. A campanha então guarda o nó, os itens levados adiante e a nova data. Um nó jogado de novo não muda nada.

## Campanhas ramificadas <!-- #branching-campaigns -->

Em uma campanha ramificada (`campaign.json` versão 2), a maneira de vencer um nó decide o próximo.

- **Desfechos:** uma missão é vencida com um desfecho que tem nome, por exemplo `spared` ou `razed`. Cada desfecho de um nó indica os nós que vêm depois, os sinalizadores que ele define e um encerramento próprio; `*` vale para qualquer outro desfecho. O próximo nó também pode depender de sinalizadores.
- **O fim:** quando o desfecho com que um nó foi vencido não leva a lugar nenhum, aquele ramo acabou, e o mapa da campanha avisa que a campanha chegou ao fim.
- **Introdução e encerramento:** uma campanha, e cada nó, pode ter etapas mostradas antes (introdução) ou depois da primeira vitória (encerramento). Uma etapa é um texto em uma caixa com OK, um vídeo (exibido como o vídeo de abertura) ou um **nível cinematográfico**: um nível jogado com uma missão própria que não dá vitória nenhuma; quando ele acaba, o mapa da campanha segue adiante, e sair dele pelo menu o pula.

## Desfechos e sinalizadores <!-- #outcomes-and-flags -->

Os sinalizadores são números com nome levados de missão em missão, por exemplo se você teve misericórdia. A partida de um nó começa com os sinalizadores da campanha; o script dela os lê e os define. Quando o nó é vencido, os sinalizadores da partida e os do desfecho ficam guardados na campanha, junto com o próprio desfecho. Um sinalizador que nunca foi definido vale 0. Como no caso dos itens, um nó jogado de novo não muda nada.

## mission.json <!-- #missionjson -->

Um nó pode indicar um `mission.json` (só o nome significa que ele está na pasta da campanha). Ele contém:

- **Objetivos**, cada um com seu texto e um marcador no minimapa, visíveis, esmaecidos ou ocultos, e marcados quando cumpridos.
- **Gatilhos**, verificados a cada segundo do tempo de jogo: no começo, depois de alguns segundos, por um sinalizador, por um item de um jogador, pelas unidades de um jogador perto de um lugar, quando os objetos de um alias deixam de existir, quando um objetivo ou outro gatilho se cumpre, e qualquer combinação disso (todos, qualquer um, não). Um gatilho dispara uma vez, ou a cada segundo em que a condição vale, e pode começar desligado.
- **Ações:** objetivos e marcadores, janelas de texto de uma ou mais páginas (com até 4 botões, cada um com ações próprias, para uma escolha), sinalizadores e itens definidos ou somados, percursos de câmera, cenas, gatilhos ligados e desligados, ações alguns segundos depois, vitória com um desfecho, derrota, bloqueio do tempo e da interface.
- **Percursos de câmera** feitos de posições-chave, cada uma com o lugar da câmera, o ponto para onde ela olha e os segundos até lá.
- **Cenas** (a introdução, o encerramento ou qualquer ação): a interface some e o tempo para enquanto um percurso de câmera é exibido e uma janela de texto aparece; elas terminam com OK, com um botão ou com o tempo do percurso.
- **Configurações:** um bloco de ambiente, aplicado depois do da campanha e do do nó.

O wkbai transforma uma missão em script comum do conjunto de regras quando o nó começa; por isso, ela funciona como as missões do original: a [janela de objetivos](help:ui/hud/objectives), as janelas de texto, os percursos de câmera e o bloqueio do tempo. Um jogo salvo durante uma missão guarda a missão, que assim continua depois de carregada; o mesmo vale para as gravações.

## Novas palavras de script <!-- #new-script-words -->

Os scripts do conjunto de regras, inclusive os de uma missão, têm quatro palavras novas:

| Palavra | Tipo | O que faz |
|---|---|---|
| `CONQUER_LEVEL "<outcome>"` | ação | vence o nível, como o `CONQUER_LEVEL` do original, com um desfecho para uma campanha ramificada (sem ele, como antes) |
| `SET_CAMPAIGN_FLAG "<name>" <value>` | ação | define um sinalizador da campanha |
| `CAMPAIGN_FLAG "<name>"` | valor | um sinalizador da campanha, 0 se nunca foi definido |
| `UNITS_NEAR_POSITION <players> <position> <radius>` | valor | quantos personagens dos jogadores estão a até essa distância do lugar, em metros |

## Verificar e converter <!-- #checking-and-converting -->

Em um prompt de comando, na pasta do wkbai:

- `wkbai --campaign check <id>` carrega uma campanha e diz o que está errado nela; `wkbai --campaign list` lista as campanhas encontradas e de onde vem cada uma.
- `wkbai --campaign convert` grava a conversão da Fazedor de reis em `exported\Campaigns\Kingmaker\campaign.json`, na sua pasta de usuário, como ponto de partida para a sua.
- `wkbai --mission check <mission.json>` verifica uma missão; `wkbai --mission compile <mission.json>` grava o script dela para o conjunto de regras em `exported\Missions`.

Um arquivo com erro é recusado com o motivo, assim como uma versão do formato mais nova do que a que o seu wkbai lê.

## O exemplo: Jarl's Ford <!-- #the-sample-jarls-ford -->

O código-fonte do wkbai (não o jogo instalado) traz uma campanha de exemplo, `samples\JarlsFord`: um mod do formato 3. Copie a pasta para a sua pasta de mods, e a tela da campanha mostrará “Jarl's Ford” (“O vau do jarl”) ao lado da Fazedor de reis. Ela se passa no mapa Quatro Picos do original, de modo que não contém nada do jogo, e todos os textos estão nos seus próprios arquivos.

- Quatro nós: o vau, depois o salão ou a perseguição, depois a coroa.
- O vau tem uma introdução em texto e um nível cinematográfico (a câmera circula o vau). Ele termina com uma escolha: poupar o jarl (o sinalizador `mercy` passa a 1 e o salão vem em seguida) ou queimar o salão dele (a perseguição vem em seguida), cada uma com seu encerramento.
- O salão lê o sinalizador: com misericórdia, os homens do jarl trazem ouro e comida. A coroa, o fim dos dois ramos, o lê de novo para as palavras finais.

> wkbai: as campanhas do original são arquivos `.cam`, e as missões delas, apenas script do conjunto de regras; campaign.json, mission.json, as ramificações, os sinalizadores e as quatro palavras de script são do próprio wkbai.
