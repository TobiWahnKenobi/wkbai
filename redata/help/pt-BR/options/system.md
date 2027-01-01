---
title: Sistema
order: 50
translation-of: d8e0cf03733d
---

# Sistema <!-- #system -->

O idioma, a janela, a interface gráfica e o tamanho da interface.

![A página Sistema](shot:options-system)

## Renderizador <!-- #renderer -->

A interface gráfica com que o wkbai desenha: **Direct3D 12** (o padrão) ou **Vulkan**. As duas têm a mesma aparência; experimente a outra se uma der problemas com o driver da sua placa de vídeo. Tem efeito após reiniciar.

## Idioma <!-- #language -->

O idioma dos menus, painéis e mensagens do wkbai, cada um escrito com o próprio nome. Um clique passa ao seguinte, e a mudança aparece na hora. Só estão aqui os idiomas que vieram com o seu wkbai.

- **Os textos do jogo original** (nomes, dicas, mensagens) também são traduzidos quando a sua cópia do jogo está em inglês. Os textos de uma cópia em outro idioma e os de mods ficam como estão.
- **A [linha do tempo](../ui/hud/chronicle.md#timeline)**, a exportação dela, os anúncios, o registro de eventos da gravação, os nomes dos generais da IA e os [nomes, idades e abates](../mechanics/unit-history.md) das unidades também seguem o idioma.
- **“Incompleto: há partes em inglês”:** alguns textos ainda não têm tradução e aparecem em inglês.
- **“Traduzido por máquina”:** ninguém revisou ainda algumas das traduções. O arquivo `redata\lang\TRANSLATING.md`, na pasta do wkbai, explica como ajudar.
- **No multijogador**, cada jogador tem o próprio idioma. O que os jogadores digitam no chat fica como foi escrito.

Numa instalação nova, o wkbai [escolhe o idioma ou pergunta](../install.md#the-language). Depois disso, ele só muda quando você o muda, não com uma atualização. Configurações de um wkbai anterior, de antes de haver idiomas, continuam em inglês até você escolher outro.

Esta ajuda tem uma escolha própria, [Idioma da ajuda](../using-help.md#the-help-window).

## Modo de exibição <!-- #display-mode -->

- **Em janela** (o padrão): uma janela que você pode mover e redimensionar.
- **Tela cheia sem bordas:** uma janela sem moldura do tamanho da área de trabalho; alternar para outros programas é rápido.
- **Tela cheia:** a tela dedicada ao jogo, na resolução da área de trabalho.

Tem efeito na hora.

## V-sync <!-- #v-sync -->

Ligado (o padrão): cada quadro espera pela tela; assim, a imagem nunca se rasga, e o jogo roda no máximo na taxa de atualização dela. Desligado: os quadros saem tão rápido quanto são feitos; é útil para medir a velocidade, mas a imagem pode se rasgar.

## Limite da taxa de quadros <!-- #frame-rate-limit -->

**Desligado** (o padrão): o jogo desenha tantos quadros por segundo quanto o V-sync e o seu computador permitem. De **30** a **240**: no máximo esse número. Um limite mais baixo mantém a placa de vídeo mais fria e silenciosa e economiza energia, por exemplo num notebook. Com o V-sync também ligado, vale o menor dos dois. Tem efeito na hora.

`"fpsLimit"` em wkconfig.json aceita qualquer valor de 10 a 1000, e 0 para desligar. O teste de desempenho das opções roda sem o limite.

## Mostrar FPS <!-- #show-fps -->

Desligado por padrão. Ligado: os quadros por segundo e os tempos de quadro aparecem no canto superior esquerdo.

## Resolução total da tela (DPI alto) <!-- #full-display-resolution-high-dpi -->

Desligado por padrão. Numa tela que o Windows amplia (125%, 150% e assim por diante):

- **Desligado:** o Windows estica a janela do wkbai; o jogo desenha na resolução mais baixa e fica menos nítido.
- **Ligado:** o jogo desenha na resolução real da tela, e quem é ampliada é a interface (veja Tamanho da interface).

Tem efeito após reiniciar.

## Tamanho da interface <!-- #interface-size -->

O tamanho com que a interface do jogo (painéis, botões, texto) é desenhada: **Automático** (o padrão) ou de **100%** a **200%**. Automático é a escala da própria tela com Resolução total da tela ligada; senão, 100%. Os menus sempre acompanham a altura da janela. Tem efeito após reiniciar.

## Procurar novas versões uma vez por dia <!-- #look-for-new-versions-once-a-day -->

Desligado até você dizer sim: o wkbai pergunta uma vez, antes do menu principal. Ligado: uma vez por dia, quando o menu principal aparece, o wkbai lê do GitHub um pequeno arquivo que informa a versão mais nova. Se a sua for mais antiga, o menu principal [avisa você](../ui/frontend/main.md#new-versions).

- **Nada é baixado nem instalado.** Você mesmo pega a nova versão, na página dela.
- **O que o GitHub vê:** o endereço IP do seu computador e o nome “wkbai”, nada mais sobre você.
- **Sem conexão**, nada acontece, e o wkbai tenta de novo na próxima vez que iniciar.
- **Cinza:** o seu wkbai veio sem essa função, por exemplo do Nexus Mods, cujas regras não a permitem sem autorização. Nesse caso, ele nunca pergunta nem procura.

> wkbai: tudo isto é próprio do wkbai.
