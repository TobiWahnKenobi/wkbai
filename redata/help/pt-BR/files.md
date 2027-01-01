---
title: Arquivos e pastas
order: 3
translation-of: 436a4a06c693
---

# Arquivos e pastas <!-- #files-and-folders -->

O wkbai usa três pastas. Ele lê a pasta do jogo, guarda suas configurações na própria pasta e grava todo o resto numa pasta pessoal sua.

## A pasta do jogo <!-- #the-games-folder -->

É a pasta do seu *Warrior Kings: Battles*, a que contém `data.bcp`. O wkbai só lê essa pasta e nunca grava nada nela. A configuração correspondente é `gamePath` ([instalar o wkbai](install.md#when-wkbai-cant-find-the-game)).

Os arquivos compactados (`.bcp`) ao lado de `data.bcp` e a pasta `data` do jogo são lidos como mods, como faz o jogo original ([a tela Mods](ui/frontend/mods.md)). Os jogos salvos na pasta `saved` do próprio jogo também podem ser carregados.

## A pasta do wkbai <!-- #wkbais-folder -->

É a pasta em que o wkbai está instalado, normalmente `%LOCALAPPDATA%\Programs\wkbai`, ou a pasta em que você o descompactou (a rigor, a pasta a partir da qual ele é iniciado):

- **`wkconfig.json`:** todas as suas configurações, inclusive as teclas ([configurações sem menu](options/config-file.md)).
- **`mods`:** as suas pastas de mods, cada uma com seu `mod.json`. A configuração `modsPath` pode apontar para outra pasta.
- **`redata`:** os menus, os scripts da interface, as IAs em Lua do próprio wkbai e esta ajuda. Deixe-a como está: uma atualização a substitui.

## A sua pasta pessoal <!-- #your-own-folder -->

`%APPDATA%\wkbai`: digite isso na barra de endereço de uma janela do Explorador de Arquivos do Windows para abri-la. Tudo o que o wkbai grava vai para lá:

| Pasta ou arquivo | O que contém |
|---|---|
| `saved\Save_Games` | os seus jogos salvos ([Salvar como](ui/frontend/save.md)) |
| `saved\Recordings` | partidas gravadas, uma pasta para cada ([jogos salvos e gravações](mechanics/saves-and-replays.md)) |
| `saved\Campaigns` | as suas campanhas ([Campanha](ui/frontend/campaign.md)) e as campanhas criadas por você, cada uma na própria pasta (`saved\Campaigns\<id>\campaign.json`, [criar campanhas e missões](mechanics/campaigns-and-missions.md)) |
| `saved\Armies` | os exércitos do modo Valhalla que você salvou ([Alistamento](ui/frontend/skirmish/army.md)) |
| `saved\Warrior Kings Game Set\AI Generals` | os generais da IA que você criou ([Editor de generais da IA](ui/frontend/general-editor.md)) |
| `saved\Unlocked Levels.txt` | os níveis que uma campanha liberou |
| `saved`, outras pastas | mapas que você criou no Editor de mapas e arquivos que substituem os do jogo (veja abaixo) |
| `crashes` | relatórios de falhas ([solução de problemas](troubleshooting.md#when-wkbai-crashes)) |
| `shadercache` | os shaders preparados para a sua placa de vídeo; pode excluir sem medo, o wkbai os cria de novo |
| `farlandcache` | a terra além da borda do mapa, guardada no disco ([Estender o mapa](options/graphics/terrain-grass.md#keep-the-far-land-on-disk)); pode excluir sem medo |
| `mapcache` | a água, as costas e as áreas alagáveis de cada mapa, calculadas uma vez e guardadas para que o mapa carregue mais rápido na próxima; no máximo 512 MB, e os mapas sem uso por 90 dias são descartados; pode excluir sem medo, o wkbai a cria de novo (`"mapDataCache": false` em `wkconfig.json` a desliga) |
| `help\shots` | as capturas de tela que esta ajuda mostra, depois de feitas |
| `HostMods` | mods que o anfitrião de uma partida multijogador enviou a você, só para aquela partida; o wkbai os remove depois dela |
| `chronicles` | linhas do tempo que você exportou como Markdown ou páginas da web ([Exportar](ui/hud/chronicle.md#export)) |
| `exported` | modelos exportados para criar mods ([mods](mechanics/mods.md#replacing-models-and-textures)) |
| `plugins` | os seus plugins de busca de partidas e de upscaling, se você tiver algum (já os arquivos da AMD para o [FSR 4](options/graphics/anti-aliasing.md#amd-fsr-4) vão para `plugins\fsr4` na pasta do wkbai) |
| `agent` | imagens feitas por um programa que joga pelo [controle por agente](options/agent-control.md) |
| `matchmaking.json` | a identificação deste computador para a busca de partidas online |

**Um arquivo em `saved` substitui o arquivo do jogo com o mesmo caminho** quando nem o jogo nem um mod o têm. Os mods também usam isso.

**Outro lugar:** a configuração `userPath` em `wkconfig.json` muda a sua pasta pessoal de lugar, por exemplo `"userPath": "D:\\wkbai-files",`. O wkbai passa então a usar essa pasta e não procura mais em `%APPDATA%\wkbai`.

**Do wkbre2:** o wkbai já se chamou wkbre2. Na primeira vez que é iniciado, ele copia uma pasta `%APPDATA%\wkbre2` antiga para `%APPDATA%\wkbai`. A pasta antiga fica como estava.

## Cópia de segurança <!-- #backing-up -->

Para proteger suas partidas, copie a pasta `saved` da sua pasta pessoal e o arquivo `wkconfig.json` da pasta do wkbai. Nada mais precisa de cópia: as outras pastas são recriadas automaticamente.
