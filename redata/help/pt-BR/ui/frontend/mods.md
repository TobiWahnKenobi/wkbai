---
title: Mods
order: 80
translation-of: 20256ab7471d
---

# Mods <!-- #mods -->

O gerenciador de mods lista todos os mods que o wkbai encontrou e permite ligar ou desligar cada um e escolher a ordem deles.

![A tela Mods com alguns mods na lista](shot:frontend-mods)

## De onde vêm os mods <!-- #where-mods-come-from -->

- **Pacotes:** arquivos `.bcp` ao lado do `data.bcp` do jogo, na pasta do jogo.
- **Pastas:** a pasta `data\` da pasta do jogo e cada pasta de mod dentro da pasta `mods` (a configuração `modsPath` em `wkconfig.json` pode indicar outra pasta; veja [configurações sem menu](../../options/config-file.md#modspath)).
- O `data.bcp` do próprio jogo é sempre carregado primeiro, abaixo de todos os mods. A segunda linha da tela avisa isso.

## A lista de mods <!-- #the-list-of-mods -->

Uma linha por mod, com o nome e a versão e, abaixo, a descrição (ou o tipo do mod) e as campanhas que ele traz. Se um mod ligado tem um problema, o problema aparece em vermelho abaixo do nome, no lugar da descrição. Quando há mais mods do que cabem, a roda do mouse rola a lista.

## Ligado e Desligado <!-- #on-and-off -->

O primeiro botão de cada linha deixa o mod **Ligado** ou **Desligado**. Um mod desligado fica cinza e não é carregado.

## Subir e Descer <!-- #up-and-down -->

**Subir** e **Descer** movem um mod na lista. Assim que você move um, a lista passa a ser a sua própria ordem de carregamento: um mod mais abaixo prevalece sobre os que estão acima sempre que mudam o mesmo arquivo. A linha no alto da tela diz qual ordem está em uso.

## Aplicar <!-- #apply -->

Carrega os mods como a lista os mostra agora. Acende quando você muda alguma coisa. As mudanças só valem depois que você clica aqui.

## Ordem original <!-- #original-order -->

Volta à regra do jogo original: cada arquivo vem do pacote ou da pasta que tiver a cópia mais recente, seja qual for a ordem da lista. Só fica aceso enquanto a sua própria ordem está em uso; depois, clique em Aplicar.

## Voltar <!-- #back -->

Volta ao [menu principal](main.md) sem aplicar as mudanças pendentes. Esc faz o mesmo.

## Dicas <!-- #tips -->

- Se dois mods disputam o mesmo arquivo, coloque mais abaixo o que você quer que prevaleça.
- No multijogador, um mod que muda as regras do jogo precisa ser igual ao do anfitrião; mods que só mudam o visual ou os sons são livres. O anfitrião escolhe o rigor dessa regra; veja [as configurações do anfitrião](multiplayer/host.md#mods).

> wkbai: o jogo original não tem gerenciador de mods; ele simplesmente lê todos os pacotes e a pasta `data`, e o arquivo mais recente prevalece. O wkbai mantém isso como Ordem original.
