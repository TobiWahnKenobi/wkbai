---
title: Salvar, testar e compartilhar
order: 90
translation-of: 04e6e4562abe
---

# Salvar, testar e compartilhar <!-- #saving-testing-and-sharing -->

Os botões na parte de baixo da [janela do editor de mapas](index.md#the-map-editor-window) guardam o seu trabalho, permitem testá-lo e criam novos mapas. Eles funcionam da mesma forma em todos os modos.

## Salvar mapa <!-- #save-map -->

Salva o mapa com o **Nome do mapa** como um mapa seu, no [formato de mapa](map-format.md) do próprio wkbai: uma única pasta, `My map.wkbai`, que contém o mapa e o nível dele. A mensagem “Arquivo salvo: Maps\My map.wkbai (em Escaramuça)” confirma.

- O mapa que você abriu fica como estava. Salvar de novo com o mesmo nome atualiza o que você salvou antes.
- A pasta guarda o que você mudou à mão separado do que o mapa era no começo: as suas pinceladas de altura, os quadrados que você pintou, os objetos que colocou, moveu ou removeu e a água. As ferramentas de criadores de mapas que reconstroem o mapa a partir das regras dele mantêm as suas edições à mão.
- Um nome não pode conter `\ / : * ? " < > |`; se contiver, o editor diz “Nome inválido”.
- Se não for possível gravar o mapa (disco cheio, um arquivo que não pode ser substituído), o editor diz “Falha ao salvar” e o motivo, e o mapa que você tinha salvado antes fica como estava. As partes que não puderam ser gravadas junto com ele (as regiões que você editou à mão, a latitude, o clima, as marés) aparecem em laranja abaixo dos botões.
- A partir daí, o mapa salvo aparece na lista do [Editor de mapas](../frontend/map-editor.md) e em Escaramuça.
- Para continuar a trabalhar nele depois: menu principal, **Editores**, **Editor de mapas**, o seu mapa, **Editar**.
- O jogo original não lê esse formato. Para salvar os arquivos do original em vez disso, veja [salvar no formato original](#saving-in-the-original-format); para jogar o seu mapa no original, veja [Exportar para o original](#export-for-the-original).

## Salvar e jogar <!-- #save-and-play -->

Salva e, em seguida, inicia o seu mapa como um jogo para um jogador, para você testá-lo na hora. O editor fica desligado nessa partida. Para voltar a editar, vá ao menu principal e abra o seu mapa na lista do Editor de mapas.

Para jogá-lo contra generais da IA com as suas próprias configurações, inicie-o em [Escaramuça](../frontend/skirmish/index.md).

## Verificar <!-- #check -->

Procura os erros que estragam uma partida e os lista em laranja abaixo dos botões:

- **“sem câmera inicial”:** um jogador cuja visão começaria no canto do mapa;
- **“sem unidades nem construções”:** um jogador que começa sem nada;
- **“sem acesso por terra”:** um jogador a cuja posição inicial um camponês não consegue chegar a pé partindo da do primeiro jogador. Há água, montanhas ou outro solo que as unidades terrestres não atravessam no caminho. Em um mapa de ilhas, é assim que deve ser; nos outros, abra uma passagem.

O jogador neutro e o jogador dos bárbaros ficam de fora. “Nenhum problema encontrado” quer dizer que está tudo certo.

## Novo mapa em branco <!-- #new-blank-map -->

Primeiro pergunta e depois transforma o mapa aberto em um mapa vazio do mesmo tamanho:

- solo plano, todo com uma só textura: a escolhida no modo [Texturas](textures.md) ou grama simples, se nenhuma foi escolhida;
- sem lagos;
- sem objetos além dos jogadores. As câmeras iniciais e os recursos deles ficam.

O mapa mantém o tamanho, o céu e as texturas. **Limpar o mapa** faz a mudança; **Cancelar** desiste. Desfazer não traz o mapa antigo de volta, mas o arquivo que você abriu não mudou: salve o mapa em branco com um novo nome.

## Novo mapa de outro tamanho <!-- #new-map-of-another-size -->

Cria um mapa novo e vazio de qualquer tamanho e o abre no editor.

1. Primeiro digite o nome do mapa em **Nome do mapa**: o novo mapa é salvo com ele.
2. Clique em **Novo mapa de outro tamanho…**
3. Defina **Largura (quadrados de 5 m)** e **Altura (quadrados de 5 m)**: de 16 a 1024 quadrados cada (no início, o tamanho do mapa aberto). 128 quadrados são 640 m.
4. Clique em **Criar**.

O novo mapa é como um [mapa em branco](#new-blank-map): plano, com uma só textura, sem lagos, só com os jogadores. As câmeras iniciais deles vão para dentro da nova área se estavam fora. O jogo volta ao menu por um instante e abre o novo mapa com o editor. O mapa que você tinha aberto continua como foi salvo.

O novo mapa é gravado primeiro no formato do original (`<name>.lvl`). Depois, **Salvar mapa** o salva como uma pasta de mapa com o mesmo nome e, daí em diante, as listas mostram só a pasta.

## Um nome para Escaramuça <!-- #name-it-for-skirmish -->

A sala de escaramuça descobre pelo nome quantas posições iniciais um mapa tem. Um nome que começa com o número de jogadores e a palavra inglesa “Player”, como **“2 Player Green Vale”**, recebe esse número; qualquer outro, como “Green Vale”, recebe duas.

O lugar do mapa na lista depende de como ele foi salvo:

- **Com o nome “2 Player Green Vale”** (uma pasta de mapa ou um mapa no [formato original](#saving-in-the-original-format)): ele aparece entre os mapas de escaramuça como “Green Vale (2)”, e o [filtro de jogadores](../frontend/skirmish/settings.md#players-filter) o encontra.
- **Com qualquer outro nome:** no fim da lista, com o próprio nome, só com o filtro em Todos.

Use o número de jogadores que o seu mapa realmente tem: os que aparecem no modo [Jogadores](players.md) como **Human Player** (jogador humano). É o número que tinha o mapa de que você partiu.

## Onde ficam os arquivos <!-- #where-the-files-go -->

Tudo vai para a sua pasta de usuário, `%APPDATA%\wkbai\saved`, nunca para a pasta do jogo:

| Arquivo | O que é |
|---|---|
| `Maps\<name>.wkbai\` | A pasta do mapa: o mapa, o nível e a água ([formato de mapa](map-format.md#whats-in-a-map-folder)) |
| `Regions\<name>.json` | As regiões da linha do tempo (só se você as editou) |

## Compartilhar um mapa <!-- #sharing-a-map -->

Para dar o seu mapa a um amigo que joga o wkbai, envie a pasta `<name>.wkbai` inteira (e o arquivo das regiões, se houver). Ela vai em `saved\Maps`, na pasta de usuário dele, ou na pasta `Maps` de um mod. A pasta `build` que está dentro pode ficar de fora: o wkbai a cria de novo quando o mapa é carregado pela primeira vez.

No multijogador, uma pasta de mapa conta como lógica do jogo, assim como um nível: todos os jogadores precisam da mesma cópia ([mods no multijogador](../../mechanics/mods.md#mods-in-multiplayer)).

## Salvar no formato original <!-- #saving-in-the-original-format -->

Com `"editorSaveFormat": "original"` no `wkconfig.json` ([configurações sem menu](../../options/config-file.md#editorsaveformat)), **Salvar mapa** e **Salvar e jogar** gravam os arquivos do jogo original em vez de uma pasta de mapa, como faziam as versões anteriores do wkbai:

| Arquivo | O que é |
|---|---|
| `Save_Games\<name>.lvl` | O nível: jogadores, objetos, zonas, aliases |
| `Maps\<name>\<name>.bcm` | O mapa: alturas, quadrados, lagos, céu e o minimapa |
| `Maps\<name>\<name>.wkbmap` | Os extras do wkbai: alturas finas e lagos além do 63º (só quando necessário) |
| `Maps\<name>\<name>.water` | O projeto da água (só quando há um) |
| `Maps\Map_Textures\<name>.lttt` | A tabela de conversão de texturas do mapa, copiada do mapa de que você partiu (se ele tiver uma) |

A mensagem “Arquivo salvo: My map.lvl (em Escaramuça)” confirma. Para compartilhar um mapa assim, envie esses arquivos; eles vão nas mesmas pastas da pasta de usuário do outro jogador.

## Exportar para o original <!-- #export-for-the-original -->

O *Warrior Kings: Battles* original pode jogar mapas feitos no editor do wkbai, mas só lê mapas empacotados em arquivos na sua própria pasta, e a tela Escaramuça dele lista apenas os próprios mapas. **Exportar para o original…** empacota o seu mapa para ele:

1. Clique em **Exportar para o original…**
2. Em **Substituir também em Escaramuça**, escolha:
   - **Nenhum (só em Carregar jogo):** você inicia o mapa pela tela Carregar jogo do original;
   - **um dos mapas de escaramuça do original:** o seu mapa toma o lugar desse mapa na lista de escaramuças do original, com o nome dele. Escolha um com o mesmo número de jogadores que o seu.
3. Clique em **Exportar**. O editor primeiro salva o seu mapa, no formato original, e depois grava dois arquivos em `saved\Export`, na sua pasta de usuário: `<name>.bcp` (o mapa) e `<name>.sav` (o nível).
4. Copie `<name>.bcp` para a pasta do jogo original, ao lado do `data.bcp` dele, e `<name>.sav` para a pasta `saved\Save_Games` dele.

Para desfazer a substituição de um mapa de escaramuça, remova o arquivo `.bcp` da pasta do original.

**O que o original vê:** as alturas em degraus inteiros (as suas colinas ficam um pouco arredondadas para baixo), os 63 primeiros lagos e o seu solo, objetos, jogadores, zonas e aliases. Ele não tem projetos de água, cachoeiras, regiões marítimas nem regiões da linha do tempo.
