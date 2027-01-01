---
title: Salvar como
order: 35
translation-of: 930477d27d97
---

# Salvar como <!-- #save-game-as -->

Salva com um nome a partida que você está jogando. Esta janela se abre pelo [menu do jogo](ingame-menu.md) (Esc), com **Salvar como** e também com **Salvar jogo** na primeira vez que você salva uma partida.

![A janela Salvar como](shot:frontend-save)

## A lista de jogos salvos <!-- #the-list-of-saves -->

Os jogos que você já salvou. Um clique em um deles copia o nome para o campo abaixo, para você salvar por cima. Um clique duplo salva por cima direto (depois da pergunta).

## Nome do arquivo <!-- #filename -->

O nome com que o jogo será salvo. De início, é o último nome usado para esta partida. Os caracteres que um nome de arquivo não aceita (`\ / : * ? " < > |`) são ignorados, e um nome só com pontos não é aceito.

## Salvar <!-- #save -->

Salva o jogo. Se já existir um jogo salvo com esse nome, o jogo pergunta se você quer substituí-lo. Enter no campo do nome faz o mesmo. Quando a gravação termina, aparece “Jogo salvo” e você volta ao menu do jogo; se não for possível gravar, uma mensagem avisa. Cada jogo salvo é gravado primeiro ao lado do seu lugar, descarregado no disco e só colocado no lugar quando está completo: se o jogo parar no meio, se faltar luz ou se o arquivo anterior não puder ser substituído (por ser somente leitura, por exemplo), o jogo salvo anterior fica como estava. Os restos de uma gravação interrompida são apagados.

## Voltar <!-- #back -->

Volta ao menu do jogo sem salvar.

## Dicas <!-- #tips -->

- **Salvar jogo**, no menu do jogo, salva direto por cima do último nome usado, sem esta janela.
- Dá para salvar jogando sozinho e como anfitrião de uma partida multijogador. Um convidado na partida de outra pessoa não pode salvar; os botões ficam cinza.

> wkbai: os jogos são salvos no formato do próprio jogo original; por isso, parecem os jogos salvos do original. Algumas coisas que o original guarda ainda não são salvas: o andamento do plano da IA recomeça depois de carregar.
