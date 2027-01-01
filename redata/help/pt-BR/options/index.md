---
title: Opções
order: 30
translation-of: 67ac7608e9a7
---

# Opções <!-- #options -->

As configurações do wkbai: gráficos, controles e teclas, interface, som, tela, jogo online e controle por agente. Cada configuração tem sua própria entrada nestas páginas, com o que ela faz, os valores possíveis e o padrão e, no caso dos gráficos, quanto ela pesa no desempenho.

![A tela Opções, Gráficos > Visão e neblina](shot:options-view)

> wkbai: as outras janelas do wkbai (Estatísticas, Linha do tempo, os painéis do editor de mapas, o painel do ambiente e as janelas de desenvolvedor) são desenhadas nas cores de Warrior Kings: janelas marrom-escuras, barras de título, abas e botões de bronze, marcas de seleção e controles deslizantes dourados e texto cor de pergaminho.

## Abrir as opções <!-- #opening-the-options -->

- **No menu principal:** Opções.
- **Durante uma partida:** Esc e depois Opções, ou **F10** a qualquer momento (a tecla [`openOptions`](help:key/openOptions) pode ser alterada). O jogo continua aberto ao fundo, e a maioria das mudanças aparece na hora.

## As abas <!-- #the-tabs -->

A fileira superior de abas contém os grupos; Gráficos, Controles e Som têm uma segunda fileira com suas páginas.

| Aba | Páginas |
|---|---|
| **Gráficos** | [Qualidade](graphics/quality.md), [Visão e neblina](graphics/view-fog.md), [Céu e tempo](graphics/sky-weather.md), [Sombras e luz](graphics/shadows-light.md), [Água](graphics/water.md), [Terreno e grama](graphics/terrain-grass.md), [Modelos](graphics/models.md), [Imagem](graphics/picture.md), [Antisserrilhado](graphics/anti-aliasing.md), [Efeitos](graphics/effects.md) |
| **Controles** | [Teclado](controls/keyboard.md), [Mouse](controls/mouse.md), [Câmera](controls/camera.md) |
| **Interface** | [Interface](interface.md) |
| **Som** | [Geral](sound.md), [Ambiente](ambience.md) |
| **Sistema** | [Sistema](system.md) |
| **Online** | [Online](online.md) |
| **Controle por agente** | [Controle por agente](agent-control.md) |

Cada grupo lembra a página que você tinha aberta nele. Algumas configurações não têm lugar nos menus; elas estão listadas em [configurações sem menu](config-file.md).

## Os tipos de configuração <!-- #the-kinds-of-setting -->

- **Ligado / Desligado:** um botão que liga e desliga a configuração.
- **Escolha:** um botão que mostra a escolha atual; cada clique passa à seguinte e, depois da última, volta à primeira.
- **Controle deslizante:** arraste o botão deslizante; o valor aparece ao lado.
- **Texto:** um campo para digitar; enquanto está vazio, mostra uma sugestão em cinza, e vale o padrão.
- **Acinzentada:** uma configuração que não tem efeito com as outras como estão (a entrada dela diz do que ela precisa).
- **(após reiniciar):** a configuração é salva com OK, mas só tem efeito na próxima vez que o wkbai iniciar.
- **Mais do que cabe na tela:** uma barra de rolagem na borda direita da página: arraste-a, clique na trilha para pular até ali ou use a roda do mouse.

## OK e Cancelar <!-- #ok-and-cancel -->

- **OK** salva todas as mudanças no arquivo de configurações `wkconfig.json` e aplica as que precisam disso, como os volumes de som, Estender o mapa e as configurações online.
- **Cancelar** (ou Esc) devolve todas as configurações a como estavam quando você abriu as Opções, inclusive as teclas.

## Padrão <!-- #default -->

Em todas as páginas de Gráficos, exceto Qualidade, o botão **Padrão**, no canto inferior esquerdo, devolve as configurações daquela página aos padrões do wkbai. Eles não são as configurações da sua [qualidade gráfica](graphics/quality.md): para recuperá-las, escolha a qualidade de novo. As outras páginas ficam como estão. OK mantém a mudança; Cancelar a desfaz junto com o resto.

## Por onde começar nos gráficos <!-- #where-to-start-with-graphics -->

Veja em [Gráficos](graphics/index.md) o que cada página faz, quais configurações pesam mais e o que reduzir num computador mais lento.

> wkbai: as Opções do original têm um punhado de configurações em poucas páginas. As do wkbai são próprias, muito mais numerosas, desenhadas com os controles deslizantes e botões do original. As opções do original que ainda importam (Encaixe da câmera, Um clique seleciona todas as unidades, Som 3D) também estão aqui.
