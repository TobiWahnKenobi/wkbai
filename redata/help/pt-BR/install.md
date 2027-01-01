---
title: Instalar e iniciar o wkbai
order: 2
translation-of: b524ee2ffbae
---

# Instalar e iniciar o wkbai <!-- #installing-and-starting-wkbai -->

O wkbai é um novo motor para *Warrior Kings: Battles*. Ele não traz nenhum jogo: lê os mapas, os modelos, os sons e as regras da sua cópia.

## Do que você precisa <!-- #what-you-need -->

- **Sua própria cópia de *Warrior Kings: Battles*.** O wkbai precisa do arquivo `data.bcp` dela. Ele nunca altera a pasta do jogo; só a lê.
- **Windows de 64 bits.** Por enquanto, o wkbai só roda no Windows.
- **Uma placa de vídeo e um driver para Direct3D 12 ou Vulkan.** O wkbai desenha com um dos dois (veja [Renderizador](options/system.md#renderer)).
- **Para ray tracing (opcional):** uma placa de vídeo capaz de traçar raios nos shaders. Sem ela, as configurações de ray tracing recorrem ao método comum ([ray tracing](options/graphics/index.md#ray-tracing)).

## O que vem no pacote <!-- #whats-in-the-package -->

O wkbai vem com um instalador. Ele pergunta onde está o seu jogo e sugere a cópia do Steam, se encontrar uma. Instala o wkbai só para o seu usuário do Windows, sem direitos de administrador, normalmente em `%LOCALAPPDATA%\Programs\wkbai`; a pasta do próprio jogo é recusada. O menu Iniciar passa a ter o **wkbai** e a **ajuda do wkbai** (estas páginas no seu navegador).

A pasta do wkbai contém:

- `wkbai.exe`, o programa, e os arquivos DLL de que ele precisa;
- a pasta `redata`: os menus, os scripts da interface, as IAs em Lua e esta ajuda;
- `LICENSE`, `README.md`, `THIRD-PARTY-NOTICES.md`, a pasta `licenses` e `SOURCE.txt`: as licenças e onde está o código-fonte ([sobre o wkbai](about.md)).

Se você recebeu o wkbai como arquivo zip, descompacte-o numa pasta só dele em que você possa gravar, por exemplo em Documentos, e inicie-o a partir dela. Nos dois casos, mantenha todos esses arquivos juntos.

## A primeira inicialização <!-- #the-first-start -->

Inicie o **wkbai** pelo menu Iniciar ou por `wkbai.exe` na pasta dele. Na primeira vez, o wkbai:

1. **Procura o jogo.** Se a pasta indicada nas configurações não tiver `data.bcp`, ele procura a instalação de *Warrior Kings: Battles* do Steam, na pasta do próprio Steam e em todas as pastas de biblioteca do Steam. Quando a encontra, guarda essa pasta.
2. **Descobre qual é o jogo.** Uma pasta com o programa do *Battles* ou com seu `WKB_Plus.bcp` conta como *Warrior Kings: Battles*.
3. **Grava seu arquivo de configurações** `wkconfig.json` na pasta a partir da qual foi iniciado ([configurações sem menu](options/config-file.md)).
4. **Cria a sua pasta pessoal,** `%APPDATA%\wkbai`, para jogos salvos, gravações, campanhas e relatórios de falhas ([arquivos e pastas](files.md)).
5. **Exibe o vídeo de abertura do jogo**, se ele estiver na pasta do jogo, e depois mostra o [menu principal](ui/frontend/main.md). Esc, Espaço, Enter ou um clique com o botão esquerdo pula o vídeo.

### O idioma <!-- #the-language -->

Se o wkbai vem com mais de um idioma, uma nova instalação usa o idioma do Windows, desde que a tradução esteja completa. Caso contrário, **Escolha o idioma** aparece antes do menu principal: clique em um. Os marcados com “Incompleto: há partes em inglês” ainda estão sendo traduzidos. Você pode mudá-lo a qualquer momento em [Opções > Sistema > Idioma](options/system.md#language).

### Gráficos e shaders <!-- #graphics-and-shaders -->

Na primeira inicialização, o wkbai também escolhe uma [qualidade gráfica](options/graphics/quality.md#on-the-first-start) para a sua placa de vídeo; o [teste de desempenho](options/graphics/quality.md#benchmark) nas Opções mede e encontra a melhor.

A primeira inicialização, e a primeira vez que você carrega um mapa, demoram mais: o wkbai prepara os shaders para a sua placa de vídeo. Ele os guarda, por isso abre muito mais rápido nas próximas vezes. Depois de atualizar o driver, ele os prepara mais uma vez.

Junto com a janela do jogo, abre-se uma janela de texto. Ela mostra o que o wkbai está fazendo (o registro). Deixe-a aberta; fechá-la fecha o wkbai.

Depois, configure o jogo do seu jeito nas [Opções](options/index.md) ou vá direto para a [sua primeira escaramuça](getting-started.md).

## Quando o wkbai não encontra o jogo <!-- #when-wkbai-cant-find-the-game -->

Se o jogo não estiver numa pasta do Steam, o wkbai avisa que não encontra `data.bcp` e fecha. Informe então onde está o jogo:

1. Feche o wkbai.
2. Abra `wkconfig.json` (na pasta do wkbai) com um editor de texto, como o Bloco de Notas.
3. Defina `gamePath` como a pasta do jogo, a que contém `data.bcp`. Escreva cada barra invertida duas vezes: `"gamePath": "D:\\Games\\Warrior Kings Battles",`
4. Salve o arquivo e inicie o wkbai de novo.

Você também pode copiar `data.bcp` (com o resto da pasta do jogo) para a pasta do wkbai: o `gamePath` padrão é a própria pasta do wkbai.

## Atualizar o wkbai <!-- #updating-wkbai -->

Há dois instaladores para cada versão do wkbai:

- **A atualização** (`…-update-x64.exe`) é pequena: não inclui os sons que você já tem. Ela encontra sozinha o wkbai instalado. Se não puder atualizá-lo, diz por quê e não muda nada.
- **O completo** (`…-setup-x64.exe`) serve para todos. Mantenha a pasta que ele sugere.

Feche o wkbai antes. Nos dois casos, suas configurações e a pasta do jogo ficam como estão.

O wkbai pode [procurar novas versões](options/system.md#look-for-new-versions-once-a-day) e avisar você no menu principal.

Se você recebeu o wkbai como arquivo zip, a atualização não funciona: descompacte a nova versão por cima da antiga ou numa pasta nova. Seus jogos salvos, gravações, campanhas e exércitos ficam na sua pasta pessoal, e todas as versões os encontram. Se descompactar numa pasta nova e quiser manter suas configurações, copie `wkconfig.json` para ela.

> wkbai: o jogo original vem com um programa de inicialização, “Game Starter.exe”. O wkbai não precisa dele: o menu principal tem todas as opções e o [gerenciador de mods](ui/frontend/mods.md).
