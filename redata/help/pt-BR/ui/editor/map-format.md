---
title: O formato de mapa do wkbai
order: 95
translation-of: 86a650713c5f
---

# O formato de mapa do wkbai <!-- #wkbais-map-format -->

O wkbai guarda os mapas que cria em um formato próprio: uma **pasta de mapa**, `<name>.wkbai`, que reúne o mapa, o nível e a água dele. O [editor de mapas](index.md) salva nesse formato, e o wkbai joga tanto os mapas do jogo original quanto as pastas de mapa. Esta página é para criadores de mapas; para jogar um mapa, basta encontrá-lo em [Escaramuça](../frontend/skirmish/settings.md#the-map-list).

## Por que uma pasta <!-- #why-a-folder -->

- **Uma só coisa para compartilhar.** O mapa, o nível e o projeto da água andam juntos.
- **As suas edições à mão ficam separadas.** A pasta guarda o que um criador de mapas mudou à mão em camadas próprias, por cima daquilo de que o mapa foi feito. Quando o mapa é construído de novo a partir da origem (por uma ferramenta ou depois de uma importação), as suas pinceladas de altura, os quadrados pintados e os objetos movidos permanecem.
- **Sem os limites antigos.** Qualquer número de lagos, alturas mais finas, uma velocidade para cada rio e penhascos retos que cruzam a diagonal da grade ([abaixo](#cliffs-across-the-diagonal)).

O jogo original não lê pastas de mapa. Para jogar um mapa no original, use [Exportar para o original](saving.md#export-for-the-original).

## O que há em uma pasta de mapa <!-- #whats-in-a-map-folder -->

| Arquivo | O que é |
|---|---|
| `map.json` | As configurações do mapa: o tamanho, a borda, a escala de altura, o céu, o sol e a neblina, as texturas, o material do solo, os jogadores, opcionalmente o dia, as estações e o tempo próprios (abaixo) e, também opcional, o plano de que o terreno é feito ([o terreno a partir de um plano](#the-land-from-a-plan)) |
| `heights.png` | As alturas, como uma imagem em tons de cinza de 16 bits com um ponto para cada canto de um quadrado de 5 m; o norte fica em cima |
| `heights.hand.png` | O que os pincéis do editor acrescentaram às alturas |
| `layers\source.png` | Um mapa de alturas ou um terreno real de que as alturas foram feitas (opcional; veja [mapas de alturas e terreno real](#heightmaps-and-real-land)) |
| `tiles.hand.json` | Os quadrados pintados à mão |
| `water.json` | Os lagos (qualquer número) e o [projeto da água](water.md): superfície, regiões marítimas, cursos d’água e suas velocidades, cachoeiras |
| `level.txt` | O nível: jogadores, objetos, zonas, aliases, e quais objetos foram feitos pelas regras do mapa e quais à mão |
| `minimap.png` | A imagem do minimapa (opcional) |
| `build\` | Criada pelo wkbai, nunca editada (veja [a pasta build](#the-build-folder)) |

São simples arquivos JSON, de texto e imagens PNG, então um criador de mapas também pode mudá-los com outras ferramentas.

## Onde o wkbai as encontra <!-- #where-wkbai-finds-them -->

- `saved\Maps`, na sua [própria pasta](../../files.md#your-own-folder), onde o editor salva;
- a pasta `Maps` de um [mod](../../mechanics/mods.md) ativado;
- `saved\Maps`, na pasta do jogo.

A sala de escaramuça e o Editor de mapas listam cada pasta uma só vez. Uma pasta chamada “2 Player Green Vale” aparece entre os mapas de escaramuça como “Green Vale (2)” e é encontrada pelo filtro de jogadores; com qualquer outro nome, ela fica no fim da lista, com o filtro em Todos, e tem uma vaga de jogador para cada uma das suas posições iniciais. Um nível com o mesmo nome de uma pasta não aparece outra vez.

## O dia e o tempo do próprio mapa <!-- #the-maps-own-day-and-weather -->

O `map.json` de um mapa pode ter um bloco `environment`: se o mapa tem dia e noite e quanto dura um dia, a hora e a lua com que começa, se tem estações, quanto duram, qual vem primeiro e o quanto são rigorosas, com que frequência o tempo muda e que tipos de tempo podem vir. O bloco também pode ter a `latitude` do mapa (graus, de -75 a 75, negativo para o sul; 47 se faltar), que define o caminho do sol e a duração do dia ([Sol e latitude](latitude.md)); a `fog` (em uma partida com [Tipos de neblina](../frontend/skirmish/weather.md#kinds-of-fog) ligado na sala: `strength` para o tempo de neblina, `morning`, `sea` e `hills`, cada uma mantida nessa força, de 0 a 1, durante toda a partida; se for omitida, o tempo decide; o mapa não pode ligar os tipos de neblina); o `climate` (a chave de um clima: `oceanic`, `continental`, `mediterranean`, `steppe`, `desert`, `river oasis`, `monsoon`, `rainforest`, `subarctic`, `maritime subarctic` (também `maritime` ou `subpolar oceanic`), ou `classic`; `auto` o calcula a partir da latitude e dos quadrados, e o mesmo vale para uma pasta de mapa sem `climate`; [Clima](climate.md)); `warmCurrent` (`true` para uma corrente marítima quente diante da costa do mapa, como a Corrente do Golfo: estações mais amenas, sobretudo os invernos além de 40° norte ou sul, e um clima marítimo mais ao norte; [o clima do mapa](../../mechanics/climate.md#how-the-map-sets-its-climate)); e as `tides`: a amplitude de sizígia de uma costa aberta em metros, a hora da preamar e uma amplitude para cada região marítima ([Marés](tides.md)). Uma nova partida nesse mapa, iniciada pela sala, começa com esses valores no lugar das configurações da [aba Estações e tempo](../frontend/skirmish/weather.md) deixadas no padrão. Uma configuração mudada na sala fica como foi definida lá.

## O terreno a partir de um plano <!-- #the-land-from-a-plan -->

Em vez de pintar cada colina à mão, um criador de mapas (ou um assistente de IA) pode descrever o terreno no `map.json` e deixar que o wkbai faça as alturas:

- **`terrain`:** o terreno em geral: a altura de base, o nível do mar e a largura das praias, o quanto o terreno é acidentado (ruído) e o quanto a água e o tempo o desgastaram (erosão).
- **`features`:** uma lista de formas, cada uma em uma posição em metros, como se colocam os objetos: **hill** (colina), **range** (uma serra ao longo de uma linha, com passagens), **plateau** (planalto, com rampas de subida), **valley** (vale), **basin** (bacia), **coast** (costa), **island** (ilha), **river** (rio, com vaus), **pass** (passagem), **terraces** (terraços) e **flat** (um local plano, por exemplo para uma base). Cada uma pode ter um nome e uma nota sobre a sua função (“a base do jogador 1”, “o vau”).

`wkbai --author terrain "<folder>"` transforma o plano em `heights.png`: primeiro as formas, depois as irregularidades e o desgaste e, por último, as passagens, as rampas e os leitos dos rios, para que continuem transitáveis. O mesmo plano com a mesma semente dá sempre o mesmo terreno. Onde fica o mar, a água da pasta recebe um lago. O comando responde com números sobre o terreno: as alturas, a inclinação, por que parte dele as unidades podem andar (a maioria se mantém em encostas de até 45 graus) e, para cada forma, se ela saiu como pedida: um planalto plano o bastante para construir, uma passagem ou rampa não íngreme demais, um rio que nunca corre morro acima. `wkbai --author terrain-stats "<folder>"` dá os mesmos números do terreno como ele está agora.

**Rios com água:** um rio do plano com `"water": true` (e, se você quiser, uma `"speed"` em metros por segundo) também recebe a água: uma única superfície inclinada que desce ao longo do trajeto, com corredeiras, cascatas e quedas onde o terreno cai ([cachoeiras](../../options/graphics/water.md#waterfalls)). `grade` suaviza o leito até uma queda uniforme ao longo desse número de metros; `"trough": false` deixa de fora o vale largo que o rio escava primeiro, para rios em um terreno real que já tem os seus vales. A água nunca fica acima das margens, e os lagos do terreno mantêm as bordas. Onde o terreno ao lado é plano e mais baixo que a água, ele recebe uma margem natural baixa (no máximo meio metro acima da água), para que a água termine na curva do próprio rio, e não em degraus da grade de quadrados. Onde a margem teria que subir mais de 0,75 m, o terreno fica como está; o relatório da construção (`terrain.generated.riverBanks`) conta esses lugares e indica um a cada 50 (`leftLowAt`).

**As suas edições à mão ficam.** O plano só grava `heights.png`. O que você mudou com os [pincéis de altura](terrain.md) está em `heights.hand.png`, que nunca é tocado e continua sendo somado por cima.

## O solo a partir de regras <!-- #the-ground-from-rules -->

As texturas do solo também podem vir de regras, em `ground`, no `map.json`: uma predefinição (temperado, nórdico ou seco), o material para onde nenhuma regra se aplica e uma lista de regras, das quais vale a primeira que se aplicar. Uma regra indica um material (como grama, rocha, areia ou neve) e quando ele é usado: pela altura, pela altura acima do mar, pela inclinação, pela curvatura do terreno, pela umidade, perto de um rio ou do mar, por uma máscara pintada e assim por diante. `wkbai --author materials "<folder>"` pinta os quadrados com elas: escolhe um material para cada ponto e depois, para cada quadrado, uma imagem cujos lados combinem com os dos vizinhos segundo as regras de borda do próprio banco de texturas, para que um solo passe ao outro sem emendas. Os quadrados que você pintou à mão ficam. O comando responde com a quantidade de cada material e os lugares onde os quadrados não combinaram; com `--png`, também com um mapa visto de cima. `wkbai --author material-presets` lista os materiais e as predefinições.

Um material é uma mistura de solos, como nos mapas originais: manchas grandes de bordas irregulares e outras menores espalhadas entre elas. `patchScale` define o tamanho das manchas maiores, e o peso de cada solo define a parte que lhe cabe. A grama, por exemplo, é sobretudo GRASS1, com GRASS3 e um pouco de GRASS4. A maioria dos outros materiais incluídos tem um segundo solo em manchas pequenas: praia (SAND2, SAND3), terra de cultivo (GRASS2, GRASS1), prado (GRASS3, GRASS2), grama seca e grama árida (GRASS3), encosta (ROCK1), grama rochosa (GRASS1), cascalho (GRASS5) e lama (GRASS1). Onde três desses solos se encontram, [transições geradas](#generated-transitions) os unem.

## Transições geradas <!-- #generated-transitions -->

As texturas do jogo não têm transição para muitos pares de solos, como de grama para rocha ou de areia para encosta, e nenhuma para três solos que se encontram em um quadrado. Onde as regras do solo precisam de uma, o wkbai a cria:

- **Feitas no seu computador:** elas são misturadas a partir das imagens do próprio jogo (as do pacote HD, quando está ligado) na primeira vez que uma partida carrega as texturas do solo, o que demora um pouco uma única vez (várias ao mesmo tempo, em todos os núcleos do processador menos um). Enquanto isso, a tela de carregamento mostra “Criando as transições do solo (só uma vez)” com uma contagem e uma barra própria, e a janela continua respondendo; a sala de escaramuça não as cria mais ao abrir (ela espera pela tela de carregamento da partida). Quando uma pasta de mapa é [construída](#the-build-folder), a janela “Preparando o mapa” (na sala de escaramuça e no editor de mapas) também as cria e dedica a elas a maior parte da barra. Elas ficam em `saved\Maps\Map_Textures\Generated`, na sua pasta de usuário. São criadas de novo no carregamento seguinte quando muda uma imagem de que vêm, por exemplo quando você liga ou desliga o pacote HD ou as imagens de solo de um mod. Se você apagar essa pasta, todas são criadas outra vez. Elas nunca são distribuídas, e as transições do próprio jogo sempre são usadas primeiro; uma gerada só preenche um padrão que falta ao jogo.
- **Bordas que as regras deixam de fora:** duas imagens que as regras de borda do banco de texturas não permitem lado a lado são aceitas mesmo assim quando os pixels delas combinam bem o bastante para que nenhuma emenda apareça.

Com as duas coisas, os quadrados em que nenhuma imagem combina são raros: em mapas grandes de terreno real e acidentado, algumas dezenas, onde antes eram milhares. O relatório da construção ainda os indica.

## Bases a partir de regras <!-- #bases-from-rules -->

`players` e `bases`, no `map.json`, dispõem as bases dos jogadores quando o mapa é construído:

- **Posições iniciais:** o `start` de cada jogador é um lugar em metros, ou `"auto"` para que a construção escolha um (`bases.auto` para todos os jogadores sem um). As posições escolhidas ficam o mais longe possível umas das outras, afastadas da borda do mapa e da água, em solo plano e com espaço suficiente para construir.
- **O centro cívico** (um solar, a menos que `base` indique outra construção) vai para o lugar mais próximo da posição inicial em que as regras do próprio jogo deixariam um camponês construí-lo. Ele fica virado para o meio do mapa e tem uma cidade própria, então o jogador pode construir casas em volta dele desde o primeiro minuto.
- **Construções:** `buildings` (as de um jogador, ou `bases.buildings` para todos) lista com o que mais cada base começa: quantas construções, a que distância do centro cívico e de que lado (para o meio, para o lado oposto ou em uma direção). Cada uma vai para o lugar mais próximo que as regras do jogo permitem, com um caminho livre diante da porta do centro cívico.
- **Os camponeses** ficam em fileiras diante da porta.

O relatório da construção (`bases`) diz para onde foram cada posição inicial, cada centro cívico e cada construção e indica o que não encontrou lugar.

## Bosques e recursos a partir de regras <!-- #woods-and-resources-from-rules -->

`scatter`, no `map.json`, distribui por regra as árvores e os recursos do mapa cada vez que ele é construído, em nome do jogador neutro: florestas nos materiais escolhidos, com densidade, espaçamento, agrupamento, inclinação e distância das bases, até um máximo; ouro e pedra em grupos perto das bases ou por todo o mapa.

- **Florestas por habitat:** uma regra com `habitat` faz a floresta crescer onde as árvores cresceriam: em manchas de solo bom, mais nas encostas sombreadas do que nas ensolaradas, com mais chance perto da água, mas não em filas ao longo dela, rareando em direção às terras altas, com clareiras e nunca em margens encharcadas. `cover` define a parte do terreno coberta de floresta; a regra respeita um limite de árvores por quilômetro quadrado (`maxPerKm2`, 700 por padrão, mais ou menos o que têm os mapas originais), então os bosques são densos onde existem, em vez de ralos por toda parte.
- **Recursos justos:** os grupos perto das bases (`fair`, ligado por padrão) são dispostos da mesma forma para todas: o mesmo número, do mesmo tamanho, às mesmas distâncias; só o lado muda.
- **Outras regras** podem seguir a umidade do solo (`moisture`) ou uma camada pintada (`densityMask`). A mistura de árvores de uma floresta pode mudar com a altura (`objectsHigh`) ou seguir uma camada pintada com `"highMask"` (por exemplo, uma imagem de onde ficam os pinheiros). Nada é colocado na água, em solo íngreme, sobre outro objeto, junto a uma construção ou em uma cidade. Os recursos perto das bases são colocados primeiro, depois o resto. O relatório da construção conta o que foi colocado, para cada regra e cada base.

## Terras distantes guardadas <!-- #stored-far-land -->

Uma pasta de mapa pode trazer as terras em volta dele: `farland.png` (alturas de 16 bits, com o norte em cima) e `farland.json` (onde fica o canto sudoeste, o tamanho das células, a menor e a maior altura e o nível do mar). Com [Estender o mapa](../../options/graphics/terrain-grass.md#extend-map) ligado, essas terras são desenhadas em volta do mapa no lugar de colinas e costas inventadas e se fundem com ele a partir da borda.

## Indicações para as terras distantes <!-- #hints-for-the-far-land -->

Mesmo sem terras distantes guardadas, um mapa pode dizer o que há além das suas bordas: `farland`, no `water.json`, é uma lista de indicações que Estender o mapa segue. Cada uma tem um `kind`, uma direção (`toward`: o nome de um ponto cardeal em inglês, como `"east"`, ou graus; o norte é o alto do mapa) e a largura do ângulo que cobre, visto do meio do mapa (`spread`, 90 graus por padrão):

- **`sea`:** mar além desse lado, com a sua própria costa; `level` define a altura dele quando o mapa não tem um mar próprio.
- **`land`:** terra firme, sem mar.
- **`mountains`:** serras altas.
- **`lowland`:** terreno suave, sem as colinas agrestes.
- **`river`:** o rio que sai do mapa mais perto de `at` (ou todos os desse lado) vai se curvando para essa direção à medida que avança.

`from` define a que distância da borda (em quadrados, no mínimo 8) a indicação está com força total, e `weight`, a força dela. Um mapa sem indicações mostra as terras distantes como antes.

## As verificações da água <!-- #the-water-checks -->

Quando uma pasta de mapa é construída, a água dela é verificada. O relatório da construção (`water`) e `wkbai --author describe` listam o que foi encontrado, com os lugares em metros:

- **Lagos:** o tamanho e a profundidade de cada um e se é o mar ou um lago. Um lago que vaza pela borda do mapa, que passa para o vale vizinho muito além de onde está pintado, que inunda mais da metade do mapa ou que submerge um lago mais baixo gera um aviso; uma poça também: um lago grande com menos de um metro de profundidade em toda parte.
- **Rios:** que parte do trajeto de cada um tem água, o trecho seco mais longo, os lugares em que a água sobe rio abaixo (uma barragem no caminho) e a velocidade. Os quadrados pintados como rio que ficam secos são indicados.
- **Quedas e corredeiras:** todas as cachoeiras que serão desenhadas, com a largura e a altura da queda, todas as cachoeiras colocadas que não desenham nada e os trechos íngremes desenhados como águas brancas.
- **Rios que saem do mapa** e todas as indicações para as terras distantes; uma indicação de rio sem nenhum rio que saia do mapa ali gera um aviso.

## Verificações de posicionamento e equilíbrio <!-- #placement-and-fairness-checks -->

O relatório da construção (`placement`, `fairness`) e `wkbai --author describe`, este também para mapas originais, verificam os objetos:

- **Posicionamento:** cada construção é comparada com as regras de construção do próprio jogo, como se um camponês a estivesse colocando ali: solo, inclinação, espaço e a cidade dela. As que não passam são indicadas com o lugar. Também são indicadas as unidades que estão dentro de uma construção ou em água funda e os recursos no solo de uma construção.
- **Equilíbrio:** para cada base, a madeira, o ouro, a pedra e a comida num raio de 200 m (`bases.fairnessRadiusM`), o solo que ela poderia cultivar e o rival mais próximo. Se a base mais pobre tem menos de três quartos da madeira, do ouro ou da pedra da mais rica, isso gera um aviso.

Os materiais são dados: `Maps\Materials\All_Textures.json` para as texturas do jogo; um mod ou conjunto de texturas traz o seu próprio arquivo do mesmo tipo para o seu banco de texturas.

## Mapas de alturas e terreno real <!-- #heightmaps-and-real-land -->

- **Uma imagem de mapa de alturas** (`wkbai --author heightmap`): uma imagem em tons de cinza (PNG de 8 ou 16 bits, um arquivo bruto, um `.hgt` do SRTM ou um GeoTIFF), recortada e ajustada a um intervalo de alturas, vira a base do plano (`layers\source.png`). As formas do plano se fundem com ela, então dá para escavar rios e passagens nela.
- **Terreno real** (`wkbai --author elevation`): dados de elevação de um lugar real, de arquivos GeoTIFF do Copernicus GLO-30 ou `.hgt` do SRTM ou, para a Grã-Bretanha, do OS Terrain 50 do Ordnance Survey (folhas `.asc` na grade nacional britânica, `"source": "os-terrain-50"`), adaptados ao mapa: comprimidos até o tamanho dele, com as encostas mantidas ou mais íngremes, aplainados onde são íngremes demais para jogar, e com o mar localizado. O wkbai nunca baixa nada: sem os arquivos, `wkbai --author elevation-tiles` indica as folhas de que o lugar precisa, onde consegui-las, o tamanho e a licença delas. A licença dos dados e os créditos que ela exige vão para as referências do `map.json`; mantenha-os quando compartilhar o mapa. Mapas de lugares reais podem trazer mais créditos, por exemplo dos bosques e rios, em `region.data`.

## A pasta build <!-- #the-build-folder -->

Antes que uma pasta de mapa possa ser jogada, o wkbai a constrói em `build\`, dentro dela: um mapa, um nível e a água na forma que o jogo carrega, com um relatório do que encontrou. Ele faz isso sozinho quando a pasta é nova, quando algo nela mudou ou quando uma nova versão do wkbai constrói os mapas de outra forma (como a que trouxe [o solo a partir de regras](#the-ground-from-rules)), por isso o primeiro carregamento depois de uma mudança demora um pouco mais. Na sala de escaramuça, isso acontece em segundo plano, com uma janela “Preparando o mapa” e uma barra de progresso ([a lista de mapas](../frontend/skirmish/settings.md#the-map-list)). Você pode apagar `build\` a qualquer momento ou deixá-la de fora ao compartilhar o mapa; se ela for junto, o mapa carrega no outro computador sem ser construído de novo, desde que mantenha o nome e o lugar entre os mapas, nada nele tenha mudado e os dois computadores tenham a mesma versão do wkbai.

A construção numera os jogadores como nos mapas originais (o jogador neutro é o 1026; os jogadores, a partir do 1027), então as regras do jogo que citam um jogador também funcionam nos mapas feitos no wkbai: por exemplo, uma carroça que perdeu o condutor, a diplomacia da IA e as construções ao longo dos caminhos. As pastas de mapa construídas por um wkbai mais antigo são construídas de novo uma vez, na primeira vez que são carregadas.

## Penhascos que cruzam a diagonal <!-- #cliffs-across-the-diagonal -->

O jogo desenha cada quadrado de 5 m como dois triângulos. O jogo original sempre corta todos os quadrados pela mesma diagonal, então um penhasco ou uma costa íngreme que cruza a grade no outro sentido sai serrilhado, com um degrau por quadrado. Nos mapas do próprio wkbai, cada quadrado é cortado pela diagonal cujos cantos têm as alturas mais próximas, e assim esse penhasco é uma única parede reta; com a [tesselação do terreno](../../options/graphics/terrain-grass.md#terrain-tessellation) ligada, o solo suavizado respeita essas paredes. Um penhasco em outro ângulo (que não siga uma linha, uma coluna nem uma diagonal) ainda forma pequenos degraus; distribuir a altura em rampa por alguns metros os alisa.

`heights.split`, no `map.json`, define o corte: `"auto"` é o novo, `"fixed"` o do original. Sem ele, os mapas feitos no wkbai (e os mapas originais salvos pelo editor) usam `"auto"`; os mapas importados (abaixo) mantêm `"fixed"`, e os próprios mapas originais são desenhados como sempre foram. Os pincéis de altura do editor atualizam os cortes enquanto você pinta.

O jogo também segue o corte:

- **As unidades ficam sobre o solo como ele é desenhado**, então nada flutua sobre o canto cortado de um penhasco nem afunda nele.
- **Dá para andar nos cantos cortados do topo de um penhasco:** um quadrado do topo cuja metade plana está nivelada conta por essa metade. O próprio penhasco continua bloqueando, assim como a metade plana ao pé dele.
- **As sombras com ray tracing** são projetadas pelos penhascos como eles são desenhados.
- **A metade plana de um quadrado de penhasco** mostra o solo do planalto ou do fundo do vale ao lado em vez da imagem do penhasco, então a borda do penhasco também segue a diagonal.

## Importar um mapa original <!-- #importing-an-original-map -->

`wkbai --author import "<level>"` transforma um mapa original (por exemplo, `2 Player 4 Peaks.lvl`) em uma pasta de mapa em `saved\Maps`, com todos os quadrados como eram. Um mapa importado é jogado exatamente como o original. Salvar um mapa original pelo editor também faz dele uma pasta de mapa, com as suas mudanças incluídas.

## O catálogo e a descrição <!-- #the-catalog-and-describe -->

Dois comandos ajudam um criador de mapas a ver o que pode ir em um mapa e o que há em um. Eles funcionam sem abrir a janela do jogo e escrevem a resposta em JSON:

- `wkbai --author catalog`: tudo o que pode ir em um mapa, lido do conjunto de regras e dos bancos de texturas carregados (então as unidades e texturas de um mod também estão ali): todas as unidades, construções e objetos por tipo, com a área que ocupam e o que contêm; todos os grupos de texturas do solo, com o tipo de terreno, como as unidades passam por ele e que texturas podem fazer divisa com ele; os céus, as árvores e os limites de tamanho de um mapa. As [transições geradas](#generated-transitions) são contadas (`generatedGroups`), mas não listadas com os grupos do jogo. `--mod <name>` lê um mod; `--mod none`, só o jogo.
- `wkbai --author describe "<map>"`: um mapa em números, seja uma pasta ou um nível original: o tamanho, as alturas e inclinações, a água, quanto tem de cada solo e os objetos por tipo e jogador. `--png <file>` também o desenha visto de cima.
- `wkbai --author <folder>` constrói uma pasta de mapa; o relatório, com os avisos e os quadrados a que se referem, é o `report.json` na pasta `build` dela.

## A verificação do mapa e as prévias <!-- #the-map-check-and-previews -->

`wkbai --author check "<map>"` verifica um mapa, seja uma pasta ou um nível original, de uma só vez e indica cada problema com o lugar em metros, a gravidade (um erro: não dá para jogar o mapa como previsto; um aviso: convém corrigir; ou algo que vale saber) e uma sugestão de correção:

- **Jogadores:** um jogador sem unidades nem construções ou sem câmera inicial.
- **O terreno:** por que parte dele um camponês pode andar, o que bloqueia o resto (inclinação, terreno, água) e as terras isoladas da principal. Terras isoladas com construções, unidades, ouro ou pedra geram um aviso, com uma rampa de acesso como correção.
- **Caminhos entre as posições iniciais:** para cada duas posições, a distância, o caminho por terra e o quanto ele é mais longo, e o ponto mais estreito. Posições sem caminho por terra entre elas são um erro.
- **Posicionamento, água e equilíbrio:** como nas [verificações da água](#the-water-checks) e nas [verificações de posicionamento e equilíbrio](#placement-and-fairness-checks), e também o rival mais próximo por terra de cada posição inicial, o solo alto perto de cada uma, as passagens estreitas e o quanto o mapa é simétrico.
- **Emendas:** quadrados cujas imagens de solo não se unem, com o solo que faria a ligação.

`--out <file>` grava o relatório em JSON; `--png <file>` desenha os problemas no mapa.

`wkbai --author preview "<map>" --dir <folder>` desenha o mapa visto de cima em cerca de um segundo: o relevo, por onde as unidades podem andar (com os caminhos entre as posições iniciais e os pontos mais estreitos), a água, os círculos de equilíbrio em volta das bases, os problemas e o minimapa. Também grava câmeras acima do solo para cada posição inicial, os primeiros problemas, cada lado e a água (as quedas, os lagos e o rio perto do meio), para tirar imagens dentro do jogo. O jogo tira essas imagens sem a interface, com tempo limpo, nas configurações Ultra, com as terras distantes e o mapa inteiro à vista. Com [`hiddenWindow`](../../options/config-file.md#hiddenwindow), o jogo tira essas imagens sem mostrar a janela.

## Criar mapas com um assistente de IA <!-- #designing-maps-with-an-ai-assistant -->

A pasta `tools\agent` do código-fonte tem um segundo servidor para assistentes de IA como o Claude Code, `wkbai_author_mcp.py`, ao lado do servidor do [controle por agente](../../options/agent-control.md). Com ele, um assistente pode criar mapas: consultar o catálogo, descrever mapas existentes, criar uma nova pasta de mapa, importar um mapa original, ler e mudar o `map.json` de uma pasta, planejar e fazer o terreno ([o terreno a partir de um plano](#the-land-from-a-plan)), definir a água (lagos, cursos d’água e suas velocidades, mares, quedas e [indicações para as terras distantes](#hints-for-the-far-land)) e ler [as verificações da água](#the-water-checks), definir as [marés](tides.md) e ler o que a baixa-mar de sizígia faz, definir o [clima](climate.md) e ler o que resulta da latitude e dos quadrados do mapa, dispor as [bases](#bases-from-rules) e os [bosques e recursos](#woods-and-resources-from-rules) e ler as [verificações de posicionamento e equilíbrio](#placement-and-fairness-checks), pintar o solo por regras ([o solo a partir de regras](#the-ground-from-rules)), trazer um mapa de alturas ou um terreno real ([mapas de alturas e terreno real](#heightmaps-and-real-land)), construir o mapa, [verificá-lo e desenhar prévias](#the-map-check-and-previews), com imagens do próprio jogo. Ele também pode abrir um mapa no jogo e mudá-lo ali: alturas (com rampas que sobem penhascos), solo, lagos e objetos; verificá-lo, tirar imagens, desfazer e salvar. Cada mudança é um passo de desfazer do editor de mapas. Isso passa pelo [controle por agente](../../options/agent-control.md#changing-a-map). Antes de usar dados de elevação reais, ele diz de que arquivos precisa e de onde eles vêm, para que você decida se vai buscá-los. O jogo que ele abre funciona com a janela oculta, a menos que você peça para vê-la. Os mapas dele vão para uma pasta de trabalho própria ou para `saved\Maps`, na sua própria pasta, para aparecerem em Escaramuça. As notas no próprio arquivo explicam como configurá-lo.

`tools\agent\MAP_AUTHORING.md` é o guia do assistente: o que perguntar sobre o clima e a água, a ordem dos passos e a regra de que todo riacho começa em uma nascente e corre até um lago ou o mar. A única exceção é um grande rio que vem de fora do mapa e transborda todos os anos, como o Nilo, onde o clima e a latitude combinam com um oásis fluvial. `tools\agent\examples` contém dois mapas prontos, 3 Player Fallen City e um vale do Nilo, em forma de receitas: os passos do assistente em ordem, com notas sobre cada escolha. `run_recipe.py` repete uma receita dessas do começo ao fim.

## No multijogador <!-- #in-multiplayer -->

Uma pasta de mapa conta como lógica do jogo, assim como um nível: todos os jogadores precisam da mesma cópia, ou a sala diz que a lógica não coincide ([mods no multijogador](../../mechanics/mods.md#mods-in-multiplayer)).

> wkbai: o jogo original não tem pastas de mapa; os mapas dele são um mapa `.bcm` e um nível `.lvl` dentro dos seus arquivos empacotados. O wkbai continua lendo esses arquivos, e o editor ainda pode gravá-los ([salvar no formato original](saving.md#saving-in-the-original-format)).
