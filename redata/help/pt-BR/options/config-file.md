---
title: Configurações sem menu
order: 90
translation-of: 479fcce2e1a5
---

# Configurações sem menu <!-- #settings-without-a-menu -->

Todas as configurações ficam num só arquivo, `wkconfig.json`, na pasta do wkbai ([arquivos e pastas](../files.md#wkbais-folder)), que o wkbai lê ao iniciar e grava quando você clica em OK nas Opções. Ele é gravado por inteiro ou não é gravado; assim, uma falha ou queda de energia durante a gravação mantém as configurações como estavam. Algumas configurações não têm lugar nos menus: servem para casos incomuns ou são mantidas pelos próprios menus. Você pode alterá-las no arquivo com um editor de texto enquanto o wkbai está fechado. Uma configuração ausente do arquivo fica com o valor padrão.

O arquivo é JSON: nomes entre aspas, depois dois-pontos e o valor, separados por vírgulas, por exemplo `"introVideo": false,`.

## gamePath <!-- #gamepath -->

A pasta da sua instalação de *Warrior Kings: Battles*, de onde o wkbai lê os arquivos do jogo. Padrão `"."`, a pasta em que o wkbai é executado. Quando essa pasta não tem `data.bcp`, o wkbai procura uma instalação do jogo no Steam e aponta `gamePath` para ela ([instalar o wkbai](../install.md#the-first-start)). Escreva cada barra invertida duas vezes: `"D:\\Games\\Warrior Kings Battles"`.

## gameVersion <!-- #gameversion -->

De qual jogo são os arquivos: `2` para *Warrior Kings: Battles*, `0` para o *Warrior Kings* original. O wkbai define isso na primeira execução: uma pasta de jogo com o programa do *Battles* ou o `WKB_Plus.bcp` dele é *Battles*. Se o terreno aparecer com texturas pretas ou erradas, confira se o valor é `2`.

## userPath <!-- #userpath -->

Sua própria pasta, para onde vão os jogos salvos, as gravações, as campanhas e os relatórios de falhas. Quando não está no arquivo (o padrão), é `%APPDATA%\wkbai`. Veja [arquivos e pastas](../files.md#your-own-folder).

## enhancedGraphics <!-- #enhancedgraphics -->

`true` (o padrão): o renderizador aprimorado do wkbai, necessário para todas as opções gráficas além das originais. `false`: o jogo desenhado como o original o desenha. Tem efeito após reiniciar.

## adapterIndex <!-- #adapterindex -->

Qual placa de vídeo usar quando o computador tem mais de uma, pelo número (0, 1, ...). Padrão `-1`: a escolha do sistema.

## windowWidth e windowHeight <!-- #windowwidth-and-windowheight -->

O tamanho da janela, em pixels, no [modo de exibição](system.md#display-mode) Em janela. Padrão 1280 x 720.

## ssaoRadius <!-- #ssaoradius -->

Até onde chega a [oclusão de ambiente](graphics/shadows-light.md#ambient-occlusion), em unidades: padrão 2,5. A intensidade dela está nas Opções ([Intensidade da oclusão de ambiente](graphics/shadows-light.md#ambient-occlusion-strength)).

## fogOfWarBrightness <!-- #fogofwarbrightness -->

O brilho com que a terra explorada, mas que nenhuma unidade sua vê no momento, é desenhada sob a [névoa de guerra](help:mechanic/fog-of-war): de 0 (preta) a 1 (tão clara quanto a terra visível). Padrão 0,55.

## stainedGlass <!-- #stainedglass -->

`true` (o padrão): o vitral do painel inferior esquerdo é desenhado como vidro de verdade, que desvia a luz. `false`: como a imagem plana do original.

## skyLight <!-- #skylight -->

`true` (o padrão): com [Brilhos nos modelos](graphics/models.md#model-highlights), a luz ao redor dos modelos e os reflexos deles assumem as cores do céu.

## skyMultiScatterFix <!-- #skymultiscatterfix -->

`true` (o padrão): com o [modelo de céu Físico](graphics/sky-weather.md#sky-model), o céu é azul-claro ao meio-dia e mais azul ao amanhecer e ao entardecer. `false`: o céu das versões anteriores, azul-marinho escuro ao meio-dia. A bruma, os reflexos e a luz do céu são iguais nos dois casos.

## modelSpecular <!-- #modelspecular -->

Com Brilhos nos modelos: a intensidade dos brilhos. Padrão 1.

## terrainOriginalLight <!-- #terrainoriginallight -->

`true` (o padrão): as encostas voltadas para o lado oposto ao sol ficam sempre ao menos um pouco iluminadas, como no original. Usado sem [Luz do céu](graphics/shadows-light.md#light-from-the-sky).

## chimneySmoke <!-- #chimneysmoke -->

`true` (o padrão): sai fumaça das chaminés dos modelos HD que as têm.

## drips <!-- #drips -->

`true` (o padrão): gotas caem dos modelos HD que as têm.

## forest <!-- #forest -->

`true` (o padrão): as árvores paradas são guardadas e desenhadas pela placa de vídeo, muito mais rápido em mapas com grandes florestas ([árvores ao vento](graphics/terrain-grass.md#trees-in-the-wind)). `false`: todas as árvores são desenhadas do modo antigo, uma a uma.

## introVideo <!-- #introvideo -->

`true` (o padrão): o vídeo de abertura do original é exibido antes do menu principal, se estiver na pasta do jogo. `false`: vai direto ao menu.

## playerName <!-- #playername -->

Seu nome no multijogador; é definido na [tela Multijogador](../ui/frontend/multiplayer/index.md#name).

## joinAddress <!-- #joinaddress -->

O último endereço em que você entrou; é definido em [Endereço do anfitrião](../ui/frontend/multiplayer/index.md#host-address), na tela Multijogador. Padrão `localhost`.

## hostPort <!-- #hostport -->

A porta de rede usada pelas partidas que você cria e consultada pela lista de partidas locais: padrão 1234. Os convidados então entram com `address:port`.

## hostBind <!-- #hostbind -->

Ao criar uma partida: o endereço de rede em que os convidados são aceitos, quando o computador tem vários. Padrão: todos.

## modsPath <!-- #modspath -->

A pasta em que o [gerenciador de mods](../ui/frontend/mods.md) procura as pastas de mods. Padrão `mods`.

## modAllowList <!-- #modallowlist -->

Para um anfitrião com **Mods: só os do anfitrião**: os mods que os convidados podem ter além dos do anfitrião, como uma lista de nomes de pasta ou ids, por exemplo `["BetterTrees", "hd-music"]`.

## gfxValidation <!-- #gfxvalidation -->

`true`: a interface gráfica verifica cada chamada e informa os erros, muito mais devagar. Só para encontrar erros gráficos. Padrão `false`.

## madeSwimAnimations <!-- #madeswimanimations -->

`true` (o padrão): as unidades sem animação de natação própria recebem uma que o wkbai cria a partir do andar delas e são desenhadas na superfície da água enquanto nadam ([nadar](../mechanics/water-and-currents.md#swimming)). `false`: nenhuma é criada; quem nada usa a animação de andar, mais lenta.

## editorSaveFormat <!-- #editorsaveformat -->

O formato em que o [editor de mapas](../ui/editor/saving.md#save-map) salva. Quando não está no arquivo (o padrão): a pasta de mapa própria do wkbai, `saved\Maps\<name>.wkbai`. `"original"`: os arquivos do jogo original, um nível `.lvl` e um mapa `.bcm`, como as versões anteriores do wkbai salvavam ([o formato original](../ui/editor/saving.md#saving-in-the-original-format)).

## hiddenWindow <!-- #hiddenwindow -->

`true`: o jogo abre a janela oculta. Ele continua desenhando, e as capturas de tela dos testes de desempenho são feitas, mas nada aparece na tela; serve para ferramentas que produzem imagens de mapas. Padrão `false`.

## windowTitle <!-- #windowtitle -->

Um nome acrescentado ao título da janela, exibido como `wkbai - <name>`, para distinguir vários jogos abertos ao mesmo tempo. Quando não está no arquivo: o nome na variável de ambiente `WKBAI_TITLE`, se ela estiver definida; senão, o título é apenas `wkbai`.

## Mantidas pelos menus <!-- #kept-by-the-menus -->

Estas também estão no arquivo, gravadas pelos menus correspondentes: `graphicsPreset` e `graphicsPresetVersion` (a [qualidade gráfica](graphics/quality.md) com que as configurações foram salvas, para atualizações futuras; alterá-las aqui não tem efeito imediato), `graphicsPresetNote` (depois que uma atualização mudou o Ultra: um aviso que a página Qualidade ainda precisa mostrar, uma vez), `keyBindings` (a página [Teclado](controls/keyboard.md)), `matchmaking` (a página [Online](online.md); o servidor em si: [Hospedar um servidor Nakama](../multiplayer/nakama-server.md)), `disabledMods` e `modLoadOrder` (a [tela Mods](../ui/frontend/mods.md)) e `agentControl` (a página [Controle por agente](agent-control.md)). Todas as outras opções são salvas com um nome próprio; os ids de ajuda delas (`option/<name>`) contêm esse nome.
