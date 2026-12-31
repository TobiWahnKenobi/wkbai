---
title: Adversários da IA
order: 180
translation-of: 85434996e7f6
---

# Adversários da IA <!-- #ai-opponents -->

Os jogadores controlados pelo computador são os **generais da IA**: senhores com nome próprio, cada um com retrato, história e personalidade. Você os escolhe na sala ou deixa que o jogo os sorteie ([a sala da escaramuça](help:ui/frontend/skirmish)).

## Níveis <!-- #tiers -->

Cada general tem um nível, que define principalmente o tamanho do exército e da cidade que ele pode ter:

| Nível | Limite de população |
|---|---|
| **Recruta** | metade do limite do jogador humano |
| **Veterano** | três quartos do limite do jogador humano |
| **Elite** | o limite inteiro |

## Personalidade <!-- #personality -->

A personalidade de um general é um conjunto de valores, cada um de 0 a 100. É com eles que você cria seus próprios generais no [Editor de generais da IA](help:ui/frontend/generaleditor):

- **Guerra:** econômico ou militar, saque ou cerco, o caminho preferido (Paganismo, Renascença ou Império), infantaria ou cavalaria, tropas pesadas ou leves, liderança, fervor.
- **Diplomacia:** mensagens bajuladoras, neutras ou arrogantes, a frequência com que fala e faz ofertas, ganância, traição, orgulho, cordialidade, loquacidade ([diplomacia](diplomacy.md)).

## Como a IA joga <!-- #how-the-ai-plays -->

A IA de *Warrior Kings: Battles* é feita quase toda de scripts do conjunto de regras: é a IA “Fazedor de reis”, que o wkbai executa como ela é:

- ela planeja cidades e aldeias, põe os camponeses para trabalhar e constrói conforme o caminho escolhido;
- treina a melhor unidade que pode para cada função e recorre a outras mais baratas quando lhe falta a construção, a pesquisa ou o dinheiro;
- reúne exércitos para defender, saquear e sitiar, guarnece torres e convoca a milícia quando é atacada;
- usa os poderes dos sacerdotes, os espiões e a diplomacia conforme a sua personalidade.

## As opções de IA do wkbai <!-- #wkbais-ai-choices -->

> **wkbai.** Além dos scripts originais, o wkbai oferece outras maneiras de um general da IA jogar:

| Opção | Onde | O que é executado |
|---|---|---|
| **Os scripts do Fazedor de reis** (padrão) | | os scripts do original, com a camada de guerra do wkbai: ela defende o palácio, as cidades e os camponeses, envia ondas de ataque proporcionais ao limite de população, contra-ataca e recua quando está em desvantagem |
| **Uma IA em Lua** | o botão da IA na aba dos jogadores, para a posição de IA selecionada ([jogadores](help:ui/frontend/skirmish/players/luaai)) | um script Lua joga por esse general (o *Advanced*, que vem incluído, ou o de um mod); a camada de guerra fica desligada para ele |
| **Ministérios** | o mesmo botão, para a posição de IA selecionada; também com uma IA em Lua | o general vira um governo de ministérios comandado por um estrategista, por cima dos scripts ([abaixo](#the-ministry-ai)) |

- **IA agressiva** (configuração da sala, ligada por padrão): a IA Fazedor de reis constrói primeiro o quartel e o estábulo (com a [IA ministerial](#the-ministry-ai), um quartel e depois fazendas, antes do estábulo), mantém um mínimo de camponeses, concentra os ataques no inimigo mais próximo e divide os lavradores entre os seus povoados. Desligada, a IA joga só com os scripts do original e fica muito mais passiva.
- **Camponeses grátis para a IA** (configuração da sala, ligada por padrão): cada IA recebe o preço de um camponês, 50 de comida, a cada 30 segundos durante os primeiros 20 minutos. Desligue se quiser uma IA que comece nas mesmas condições que você ([configurações](help:ui/frontend/skirmish/settings/aiFreePeasants)).
- **Tempo e noite:** as IAs do wkbai se abrigam do frio, guardam comida para o inverno, combatem incêndios e podem esperar a noite para atacar ([estações e tempo](seasons-weather.md)).
- **No mar:** toda IA usa navios quando o mapa tem água entre ela e os inimigos ([abaixo](#the-ai-at-sea)).
- **Arqueiros e recuo com disparos:** um soldado da IA desiste de uma perseguição em que não ganha terreno, e os exércitos da IA deixam de lado os inimigos que seus soldados não conseguem alcançar. Assim, já não dá para fazê-los andar em círculos nem encurralá-los contra a água. Os arqueiros da própria IA que disparam enquanto recuam continuam contando como livres para defender a base.
- **Jogadores que saem** de uma partida multijogador podem ser substituídos por um general da IA ([multijogador](multiplayer.md)).

## A IA ministerial <!-- #the-ministry-ai -->

> **wkbai.** Escolhida para cada posição de IA com o botão da IA na aba dos jogadores ([jogadores](help:ui/frontend/skirmish/players/luaai)).

O general vira um governo de ministérios (economia, trabalho, obras, pesquisa, guerra, inteligência, diplomacia e, no mar, um almirantado) comandado por um estrategista, por cima dos scripts do Fazedor de reis. Os ministérios agem apenas com base no que as unidades e construções do próprio general viram.

- **O que ela vê:** suas unidades, enquanto estiverem no campo de visão de uma unidade ou construção dela (as dos aliados não contam), e suas construções, depois que as tiver visto. Um exército que ela não viu não a alarma, seus saqueadores e arqueiros não vão atrás de unidades que não enxergam, e seus espiões precisam primeiro ter encontrado o seu palácio. Duas coisas ela sabe sem olhar: onde cada jogador começa, como a sala mostra, e aquilo que [a IA no mar](#the-ai-at-sea) usa para escolher desembarques e alvos, que é igual para todas as IAs e não depende do campo de visão.
- **O que ela lembra:** ela se lembra das suas unidades depois que saem de vista, mas confia menos numa informação quanto mais velha ela for: a de um exército em marcha se apaga em um ou dois minutos, a de uma construção dura muitos minutos. Ela leva em conta para onde um exército ia; por isso, um que marcha na direção das suas construções a preocupa mais do que um que se afasta. Quando a imagem que tem de um exército perto da base já se apagou, envia um soldado veloz para olhar de novo. Ela esquece uma unidade que viu morrer, uma que não está mais lá quando volta a ver o lugar e qualquer uma que não veja há três minutos. Só usa milicianos como vigias quando não tem mais ninguém e há um inimigo por perto.

- **Guerra:** o ministério da guerra envia seus generais em missões: arrasar uma cidade, matar camponeses, imobilizar o inimigo. Só avança contra um palácio inimigo com pelo menos 20 soldados livres; exércitos menores arrasam outras construções e fazem saques. Defende primeiro as próprias cidades e camponeses e, quando é atacado, convoca a milícia, mas só o tanto que falta aos soldados. Quando os inimigos chegam ao palácio, os defensores primeiro se reúnem ali (num raio de cerca de 80 m), chamando de volta os dispersos, e só contra-atacam quando os que se juntaram são fortes o bastante, em vez de entrar na luta um a um. Conta monges e hordas balbuciantes entre os combatentes, tanto na defesa quanto no ataque. Treina soldados antes de erguer mais construções e deixa um batedor de vigia no caminho de entrada das suas terras. Um exército inimigo que desembarca em qualquer ponto da ilha dela faz a guarda aumentar e traz as missões de volta quando o desembarque é mais forte do que as tropas que estão em casa. A rapidez com que chama as missões de volta (por uma ameaça à base, um exército a caminho, um desembarque) depende da personalidade: um general militar insiste por mais tempo, um econômico volta mais cedo. Numa partida a dois, a abertura não passa de 60 camponeses até a guarda da base estar pronta, para que os soldados venham antes; com três ou mais jogadores, ela não os limita. A distância até o ponto de partida do inimigo mais próximo também muda a abertura: entre 400 e 600 m, numa partida a dois sem noites, ela para em 25 camponeses em vez de 60; abaixo de 400 m, constrói uma [taverna](../buildings/tavern-wood.md) logo cedo (e a loja de que ela precisa) a partir do minuto 2, para ter [mercenários](../units/mercenary.md), que custam ouro mas nenhuma comida. **Ataque rápido à base:** quando seis ou mais inimigos chegam a menos de 250 m do palácio e superam a defesa em metade ou mais, todos os camponeses menos cinco pegam em armas como milícia e lutam até um minuto depois de o último inimigo ter sido visto; enquanto cinco ou mais soldados estiverem livres, a camada de guerra os deixa lutando em vez de mandá-los de volta ao trabalho. Passado o perigo, os milicianos sem inimigos por perto voltam a ser camponeses e retornam aos campos. **Às portas do palácio:** quando o inimigo ali é mais forte do que todos os seus soldados, os camponeses que trabalham por perto fogem em vez de continuar trabalhando no meio do inimigo. Depois de um saque que danificou várias construções, até cinco camponeses de cada vez as reparam.
- **Campanhas contra o palácio:** a partir de mais ou menos o minuto 25, quando já sabe onde fica um palácio inimigo, ela forma contra ele um exército de campanha de pelo menos 30, maior se a guarda for forte. O general recebe uma lista: os soldados que ainda faltam, um ou dois sapadores, dois ou três aríetes e, se for um general que gosta de cercos, uma manganela. Ele reserva só para essa lista uma parte do que entra, que nada mais pode gastar, e compra com ela. Enquanto o exército se reúne, os sapadores constroem os aríetes (ou um trabuco, se já pesquisado) no ponto de encontro, e o exército marcha com eles quando a lista está completa ou depois de uns 8 minutos. Enquanto isso, só saem saques e iscas, para manter você ocupado, e os espiões esperam a marcha começar para provocar seus incêndios.
- **Caráter:** o quanto ela se prepara antes de atacar e o quanto recorre à astúcia dependem da personalidade e do alinhamento do general. Um construtor monta uma campanha maior e segura os pequenos ataques antes da primeira; um general astuto envia uma isca quando a campanha parte.
- **Economia:** com a IA agressiva ligada, ela planeja até dez fazendas depois do primeiro quartel, antes de construir o estábulo. Mais tarde, constrói mais fazendas assim que tem 250 de madeira de sobra, e um camponês ocioso vai para uma fazenda dela que esteja sem trabalhador, num raio de cerca de 200 m, antes de ir cortar lenha. Quando o solar já virou torre de menagem, ela constrói um [moinho de vento](../buildings/windmill.md) junto a um depósito em que muitas fazendas entregam e uma [serraria](../buildings/sawmill.md) junto a um em que muitos lenhadores entregam, do lado dos trabalhadores, para que o caminho de volta passe por ali; constrói antes uma casa das guildas, se o moinho ou a serraria precisar de uma. Ela economiza a madeira para essas obras.
- **Todas as unidades do seu alinhamento:** quando os soldados de linha estão prontos, ela também treina apoios (sacerdotes, monges, druidas, súcubos), máquinas, monstros e espiões. Não treina mais apoios do que o plano pede: um jogador imperial da IA mantém 2 ou 3 monges por mosteiro, e não dezenas. Os sapadores constroem lança-foguetes e trabucos. As unidades usam seus poderes: Possuir, Profanar, as maldições e tempestades, as invocações, Detonar. Os apoios e espiões acompanham os ataques a palácios e cidades, com as máquinas à frente. Ela ergue as construções e faz as pesquisas que essas unidades exigem antes do que o plano normal previa; assim as põe em campo mais cedo e, em partidas de quatro, é mais forte. Os apoios ficam atrás da linha de combate e recuam quando um soldado se aproxima, as máquinas disparam primeiro contra torres e fortes, e os espiões trabalham sozinhos: observam os quartéis e depois põem fogo nas construções menos vigiadas.
- **O nível mais alto:** ela junta comida, madeira e ouro para a próxima construção do plano e para as grandes pesquisas (legião de mortos-vivos, invocar Abadom, invocar o Arcanjo, cruzada, a melhoria da bombarda, pólvora, foguetes de guerra), extrai mais ouro enquanto economiza e constrói o observatório e o arcanum que a legião de mortos-vivos exige. Assim, em partidas longas, suas unidades mais fortes aparecem mais cedo.
- **Saques:** os saqueadores vão primeiro atrás dos monges inimigos, porque eles curam os feridos, e depois atrás dos camponeses. Os arqueiros se afastam dos soldados que chegam perto demais antes de disparar de novo.
- **Inverno:** com as estações ligadas e os lavradores passando o inverno em casa, no fim do outono ela calcula de quantos lavradores precisa para manter 1,5 vez a comida que consome e manda os outros cortar lenha até a primavera ([os camponeses no inverno](peasant-lodging.md#winter)).
- **Suas colônias:** ela reserva o ouro de que o solar ou o castelo de uma colônia precisa e o extrai para isso ([a IA no mar](#the-ai-at-sea)).
- **Ataques noturnos:** com o recolhimento dos camponeses ligado, quando eles já entraram em casa para passar a noite (os dela e, portanto, os dos inimigos), ela não envia saques contra camponeses, mas ataca mais cedo e com uma vantagem menor.
- **Obras:** ela mantém seus canteiros de obras a uns 275 m do palácio de um inimigo e não planeja aldeias em terras aonde seus camponeses não consigam ir a pé.
- **Diplomacia:** ela tem memória. O que perde para um jogador deixa rancor (duas vezes mais fundo se confiava nele), e o tributo de um jogador deixa gratidão; os dois se apagam em alguns minutos. Um rancor profundo leva à guerra e atrai seus ataques; a confiança traz ofertas de paz e alianças, e ela aceita as suas ofertas quando confia bastante em você. Um general traiçoeiro pode romper uma aliança com alguém em quem não confia ([diplomacia](diplomacy.md)).

## A IA no mar <!-- #the-ai-at-sea -->

> **wkbai.** A IA do original nunca usa navios.

Toda IA (os scripts do Fazedor de reis, a IA agressiva, uma IA em Lua e a IA ministerial) lê o mapa. Quando há água entre ela e os inimigos, e o mar é o caminho mais curto ou o único, ela constrói um [porto](../buildings/dock-wood.md), treina [cocas](../units/cog.md) e barcos de guerra, transporta seus exércitos, desembarca-os numa praia segura, reagrupa-os e ataca. Seus barcos de guerra combatem os navios inimigos, atacam os portos inimigos e disparam contra a costa.

- **Colônias:** uma IA pode ocupar outras ilhas por causa dos recursos. Ou constrói um solar próprio na ilha, quando isso é permitido e a ilha tem o bastante para compensar o custo, ou abre uma linha de suprimentos por mar: a carroça da aldeia da ilha até um porto, uma coca até o porto de casa, uma carroça até o solar ([linhas de suprimentos](../commands/set-up-oversea-supply-route.md)).
- **Colonos no mar:** eles embarcam numa coca que parou perto deles, e a coca se aproxima da margem para buscar os que ainda esperam; se ela não consegue, eles vão a pé até a margem ao lado dela. Barcos de guerra acompanham a coca dos colonos e, depois que colonos se perderam junto a uma ilha, nenhum outro vai para lá sem dois barcos de guerra.
- **Um castelo mais cedo:** quando uma ilha vale um solar mas a IA ainda não pode construir outro, ela ergue a construção que libera a torre de menagem e depois a que libera o castelo, conforme as regras do jogo; a do castelo espera até haver ouro para ela.
- **Jogos salvos** guardam os navios, travessias e colônias de cada IA (e as missões navais da IA ministerial), de modo que uma partida carregada continua com eles.
- **Mapas de ilhas:** “Três Ilhas” e “Quatro Ilhas” ainda não aceitam generais da IA na sala, como no original.

![A lista de jogadores da sala com três generais da IA de níveis diferentes](shot:mech-ai-lobby)
