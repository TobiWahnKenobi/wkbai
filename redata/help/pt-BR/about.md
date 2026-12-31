---
title: Sobre o wkbai
order: 950
translation-of: ae0a4af35fb5
---

# Sobre o wkbai <!-- #about-wkbai -->

O wkbai é um novo motor para o jogo de estratégia em tempo real *Warrior Kings: Battles* (2003). É um projeto independente de fãs, feito com a ajuda de IA e do estudo de como o jogo original funciona.

## Sem afiliação <!-- #not-affiliated -->

O wkbai não é de forma alguma afiliado à Black Cactus Games, aos criadores, às distribuidoras ou aos detentores dos direitos de *Warrior Kings* e *Warrior Kings: Battles*, nem é endossado por eles ou ligado a eles. Também não tem ligação com o wkbre2 nem com seu autor, AdrienTD. *Warrior Kings* é uma marca dos seus proprietários.

O wkbai não contém nenhuma parte do jogo: nem código de programa, nem mapas, modelos, texturas, sons ou textos. Você precisa da sua própria cópia de *Warrior Kings: Battles*, que o wkbai lê ([instalar o wkbai](install.md)). As capturas de tela da ajuda são feitas no seu computador, a partir da sua cópia, e nunca são distribuídas.

## A licença <!-- #the-licence -->

O wkbai é software livre sob a **GNU General Public License, versão 3** (GPL-3). O texto completo está no arquivo `LICENSE`, ao lado de `wkbai.exe`. Em resumo:

- Você pode usar o wkbai para qualquer fim e dar cópias a qualquer pessoa.
- Você pode modificá-lo. Se distribuir uma versão modificada, ela precisa estar sob a mesma licença e vir com o código-fonte.
- O wkbai vem sem nenhuma garantia.

## O código-fonte <!-- #the-source-code -->

O arquivo `SOURCE.txt`, ao lado de `wkbai.exe`, informa a versão exata do código-fonte com que a sua cópia foi gerada e onde obtê-lo de graça.

O wkbai é uma versão modificada do **wkbre2**, o motor de código aberto de AdrienTD para *Warrior Kings* e *Warrior Kings: Battles*, também sob a GPL-3. Todo o crédito pelo wkbre2 é de AdrienTD e dos seus colaboradores.

## O trabalho de outras pessoas <!-- #other-peoples-work -->

O wkbai é feito com outros softwares livres, cada um sob a própria licença, todas compatíveis com a GPL-3. O arquivo `THIRD-PARTY-NOTICES.md` os lista com suas versões, e a pasta `licenses` contém os textos completos das licenças. Entre eles:

| Componente | O que faz no wkbai | Licença |
|---|---|---|
| Diligent Engine | desenha o jogo com Direct3D 12 e Vulkan | Apache-2.0 |
| SDL | a janela, o teclado e o mouse | Zlib |
| OpenAL Soft | som 3D | LGPL-2.0 ou posterior |
| mpg123 | toca a música | LGPL-2.1 |
| Lua | os scripts dos menus e da interface, as IAs em Lua | MIT |
| Dear ImGui | desenha as formas e os textos dos menus e das janelas e as ferramentas de desenvolvimento | MIT |
| AMD FidelityFX | upscaling e antisserrilhado FSR | MIT |
| Cabeçalhos da API AMD FSR | permitem que o plugin FSR 4 do wkbai se comunique com os arquivos da AMD | MIT |
| ENet | jogo em rede | MIT |
| MD4C, lunasvg | as páginas e os diagramas desta ajuda | MIT |

As duas bibliotecas LGPL são arquivos DLL separados, por isso podem ser substituídas por outras compilações da mesma versão.

**Não fazem parte do wkbai:** os arquivos FSR 4 assinados pela AMD, que você mesmo pode acrescentar ([AMD FSR 4](options/graphics/anti-aliasing.md#amd-fsr-4)); o plugin do wkbai que os usa é código do próprio wkbai, sob a licença MIT. O servidor de jogos Nakama, que você pode hospedar para partidas online, é um programa à parte da Heroic Labs, sob a licença Apache-2.0 ([hospedar um servidor Nakama](multiplayer/nakama-server.md)).

## Créditos <!-- #credits -->

A tela [Créditos](ui/frontend/credits.md) do menu principal mostra as pessoas que fizeram *Warrior Kings: Battles* e, depois, as do wkbai.
