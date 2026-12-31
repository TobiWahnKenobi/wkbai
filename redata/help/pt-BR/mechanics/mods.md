---
title: Mods
order: 230
translation-of: dc624d97d3bb
---

# Mods <!-- #mods -->

Um mod acrescenta arquivos aos do jogo ou os substitui. O wkbai lê as regras no conjunto de regras; por isso, um mod pode mudar quase todas as regras destas páginas. Como ligar e desligar os mods está em [a tela Mods](help:ui/frontend/mods).

## O que um mod pode mudar <!-- #what-a-mod-can-change -->

| Tipo | O que muda |
|---|---|
| **O conjunto de regras** (`Warrior Kings Game Set\*.cpp`, `.gsf`) | as regras: unidades, construções, custos, pontos de vida, dano, pesquisa, consumo, alinhamento, vitória, os scripts da IA |
| **Mapas e níveis** | novos mapas, níveis de campanha, cenários; também as [pastas de mapa](../ui/editor/map-format.md) do próprio wkbai na pasta `Maps` do mod |
| **Modelos, texturas, sons, música** | a aparência e o som das coisas (o wkbai também aceita texturas `.png`, `.dds` e `.ktx2` de qualquer tamanho no lugar das originais) |
| **Scripts Lua** | os menus e a interface do jogo; novos itens de menu e telas |
| **Campanhas** (`Campaigns\<id>\campaign.json`, formato 3) | novas campanhas ao lado da Fazedor de reis, ou a Fazedor de reis modificada ([criar campanhas e missões](campaigns-and-missions.md)) |
| **Textos** (`Languages\Add\<name>.txt`, formato 3) | novas linhas nos textos do jogo, ou linhas alteradas, por chave (abaixo) |
| **IAs em Lua** (`LuaAI\<name>.lua`) | novos jogadores da IA, escolhidos por posição na sala ([adversários da IA](ai-opponents.md)) |

- Um mod traz só os seus próprios arquivos. Um arquivo com o mesmo caminho de um arquivo do jogo o substitui.
- As tabelas de custos e pontos de vida desta ajuda leem o conjunto de regras carregado; portanto, mostram os números do mod.
- **As correções do próprio wkbai para o conjunto de regras** ficam em uma pasta de correções (`Warrior Kings Game Set\wkbai patches`), carregada depois do conjunto de regras. Um mod pode substituir uma correção por uma cópia sua ou acrescentar outras. As correções atuais consertam o final do Rei da colina, fazem com que os raios só arranhem as construções, acrescentam o bônus dos ofícios de inverno e permitem que a neve no telhado proteja uma construção do fogo (`Snow and Fire.cpp`, [chuva e neve sobre construções em chamas](seasons-weather.md#rain-and-snow-on-burning-buildings)).
- O WKB.exe conhece algumas dezenas de palavras-chave de script que nenhum script do jogo usa. O wkbai aceita todas, de modo que os mods feitos para o original que as usam funcionam.

## Substituir modelos e texturas <!-- #replacing-models-and-textures -->

O wkbai lê mais tipos de modelo e textura do que o original; assim, um mod pode trazer arte nova sem as ferramentas antigas do jogo.

- **Modelos glTF:** um arquivo `X.glb` ou `X.gltf` ao lado de um modelo do jogo `X.mesh3`, no mesmo caminho, é desenhado no lugar dele. Pode estar em um mod ou na pasta `saved` da [sua própria pasta](../files.md#your-own-folder). Um modelo glTF tem no máximo 65.535 vértices e nenhuma animação própria, e mantém os pontos de fixação do modelo original (bandeiras, fumaça, o lugar onde surgem as novas unidades).
- **Exportar os modelos do jogo:** `"exportGltf": ["Warrior Kings Game Set\\Buildings\\Manor"]` no `wkconfig.json` grava cada modelo dessa pasta e das subpastas (ou um único `.mesh3` indicado ali) como arquivo `.glb` na pasta `exported` da sua própria pasta, no caminho correspondente. Em seguida, o wkbai se fecha. Depois, tire a configuração de novo. Edite um modelo exportado e ponha-o em `saved`, no mesmo caminho, para testá-lo, por exemplo `saved\Warrior Kings Game Set\Buildings\Manor\Fully Built\DEFAULT.glb`.
- **Mapas de material:** ao lado de uma textura `T.tga`, os arquivos `T_albedo`, `T_normal`, `T_orm` (oclusão ambiente, rugosidade e metalicidade) e `T_emissive` (luz própria, como a de janelas iluminadas), cada um em `.png`, `.tga`, `.dds` ou `.ktx2`, dão ao renderizador aprimorado mais detalhes para todos os modelos que usam essa textura. O efeito aparece melhor com os [Brilhos nos modelos](../options/graphics/models.md#model-highlights) ligados. Um mapa `T_height` acrescenta relevo ([mapeamento de oclusão de paralaxe](../options/graphics/models.md#parallax-occlusion-mapping-models)).

Quando as regras de um mod citam uma imagem de ponteiro do mouse que o mod não traz, o wkbai usa o ponteiro normal do jogo e anota isso no registro.

## Mapas de material para o solo <!-- #material-maps-for-the-ground -->

As imagens do solo (`Maps\Map_Textures\<name>`, cada uma um atlas de 4 x 4 células) também podem ter mapas de material, ao lado da imagem substituta de um mod, na mesma pasta; qualquer um deles pode faltar:

- **`<name>_normal`:** as saliências da superfície como mapa de normais (+z para fora, no padrão do DirectX). Sem ele, usa-se o mapa de relevo do próprio jogo, como antes.
- **`<name>_orm`:** oclusão, rugosidade e metalicidade, para que o solo reflita o sol e o céu como os modelos. Sem ele, o solo é iluminado como antes.
- **`<name>_height`:** o relevo para o [mapeamento de oclusão de paralaxe](../options/graphics/terrain-grass.md#parallax-occlusion-mapping-terrain): branco é a superfície; preto, 12 cm abaixo dela.

Os mapas cobrem o atlas inteiro na mesma disposição da imagem, célula por célula. Desfoque e gere os mipmaps dentro de cada célula, nunca através da borda, já que as células são imagens sem relação entre si. Eles são lidos como dados lineares, não sRGB, e o mapa de normais deve corresponder às inclinações do mapa de altura.

As [transições geradas](../ui/editor/map-format.md#generated-transitions) do solo são misturadas a partir das imagens como foram carregadas, inclusive as de um mod, e refeitas no carregamento seguinte quando um mod muda uma delas. Para refazer todas, exclua `saved\Maps\Map_Textures\Generated` na sua pasta de usuário.

## Níveis que citam o que o conjunto de regras não tem <!-- #levels-that-name-what-the-game-set-lacks -->

Um nível feito para outro conjunto de regras, ou para um mod que não está ligado, pode dar aos seus objetos ordens ou tarefas que não existem no conjunto de regras com que você joga. O wkbai o carrega assim mesmo:

- **Uma ordem que o conjunto de regras não tem** é deixada de fora.
- **Uma tarefa que ele não tem** é substituída pela tarefa da própria ordem, quando há uma; senão, é deixada de fora.

Uma ordem sem tarefa nenhuma, que o conjunto de regras de um mod poderia definir, é recusada quando é dada.

Cada caso escreve no registro do jogo (a janela do console, veja [o registro](../troubleshooting.md#the-log)) uma linha que começa com `WARNING:`, com o objeto e o nome. Se um mapa se comporta de um jeito estranho, olhe ali primeiro: muitas vezes, isso quer dizer que um mod de que o mapa precisa está desligado ([a tela Mods](../ui/frontend/mods.md)).

## Ordem de carregamento <!-- #load-order -->

- **Ordem original** (o padrão): como no jogo original, vale a cópia mais recente de cada arquivo, seja qual for o mod ou o pacote em que está. Mods como o WKB Plus dependem disso.
- **A sua própria ordem:** mova um mod para cima ou para baixo na tela Mods; a partir daí, os mods mais abaixo na lista prevalecem sobre os de cima.
- O `mod.json` de um mod pode indicar os mods de que ele precisa. Um que falta aparece em vermelho; mesmo assim, o mod é carregado.

## Formato de mod 3 <!-- #mod-format-3 -->

O `mod.json` de um mod diz para qual formato ele foi feito (`"wkbai": 3`). O formato 3 acrescenta duas coisas:

- **Campanhas:** `Campaigns\<id>\campaign.json` no mod, com as missões dela ([criar campanhas e missões](campaigns-and-missions.md)). A tela Mods indica as campanhas de um mod, e a tela da campanha as lista.
- **Textos por chave:** um arquivo `Languages\Add\<name>.txt`, escrito como o `Language.txt` do jogo (`KEY "text"`), é incorporado aos textos do jogo: chaves novas são acrescentadas, e uma chave que o jogo já tem é substituída. Dê ao arquivo o nome do seu mod, pois arquivos de mesmo nome se substituem, como qualquer arquivo do jogo. Um arquivo que é UTF-8 válido do começo ao fim é lido como UTF-8; qualquer outro, como o texto do próprio jogo.

Os mods do formato 1 ou 2, ou sem formato, são carregados como antes. Um mod de um formato mais novo do que o que o seu wkbai lê é marcado como “feito para um wkbai mais novo” e carregado mesmo assim.

## Mods no multijogador <!-- #mods-in-multiplayer -->

Cada computador carrega por conta própria o conjunto de regras e o mapa e, por padrão, também processa a partida inteira ([lockstep](multiplayer.md)); por isso, as regras precisam ser iguais:

- **Os mods de lógica** (scripts do conjunto de regras, mapas, níveis e jogos salvos) precisam ser os mesmos do anfitrião.
- **Os mods só de aparência** (modelos, texturas, sons, scripts da interface) são livres: cada jogador pode usar os seus.
- **A escolha do anfitrião** (configurações da sala): a mesma lógica do anfitrião (padrão), o anfitrião envia os seus mods de lógica aos convidados para esta partida, nenhum mod ou só os mods do anfitrião. Um convidado que não atende à condição fica sabendo o motivo. Quando o anfitrião envia os seus mods, um convidado cujo computador não consegue gravar um deles (por causa de um disco cheio, por exemplo) não entra com só metade deles: a recusa da sala diz “Não é possível usar os mods do anfitrião” e qual arquivo falhou. Antes disso, os mods que sobraram de uma partida anterior são apagados.

![A tela Mods com dois mods ligados](shot:mech-mods-screen)
