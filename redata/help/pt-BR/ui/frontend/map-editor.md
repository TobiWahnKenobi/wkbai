---
title: Editor de mapas
order: 90
parent: ui/frontend/editors
translation-of: 161771be06bf
---

# Editor de mapas <!-- #map-editor -->

Escolha um mapa para mudar. Ele abre em pausa, com a janela do [editor de mapas](../editor/index.md) ao lado: alturas, texturas do solo, água, objetos e jogadores. O que você cria é salvo como um novo mapa na sua pasta de usuário e passa a aparecer nesta lista e na sala de escaramuça. O mapa que você abriu nunca é alterado.

![A lista de mapas do Editor de mapas](shot:frontend-editlevels)

É a sua primeira vez no editor? [Criar um mapa de escaramuça](../editor/make-a-map.md) mostra tudo passo a passo.

## A lista de mapas <!-- #the-list-of-maps -->

Todos os mapas que você pode jogar: os de escaramuça, como “Quatro Picos (2)” (o nome e depois o número de jogadores), em seguida as províncias da campanha Fazedor de reis, com seus nomes, e depois os mapas salvos com o editor, cada um com o seu nome. O editor salva cada mapa como uma [pasta de mapa](../editor/map-format.md), que aparece no fim da lista com o nome completo (“2 Player Green Vale”). Já um mapa salvo no formato do original cujo nome começa com o número de jogadores aparece entre os mapas de escaramuça, como “Green Vale (2)”. Os tutoriais e os níveis da história não aparecem. Clique em um mapa para selecioná-lo; um clique duplo o abre.

O editor não pode acrescentar nem remover jogadores; por isso, escolha um mapa com o número de jogadores que você quer no seu.

## Editar <!-- #edit -->

Abre o mapa selecionado no editor. Um clique duplo em um mapa faz o mesmo.

## Voltar <!-- #back -->

Volta à tela [Editores](editors/index.md). Esc faz o mesmo.

## Dicas <!-- #tips -->

- Em um mapa aberto por aqui, **F8** ([`mapEditor`](help:key/mapEditor)) oculta e volta a mostrar o editor. Nas outras partidas, F8 não faz nada.
- Os modos, as ferramentas e as teclas do editor estão descritos em [o editor de mapas](../editor/index.md).
- O editor não está disponível no multijogador.

> wkbai: o jogo original não tem um editor de mapas dentro do jogo. Ele não consegue ler as pastas de mapa do wkbai, mas [Exportar para o original](../editor/saving.md#export-for-the-original) transforma seu mapa em arquivos que ele lê; nele, as alturas aparecem em degraus inteiros, e só os primeiros 63 lagos são vistos.
