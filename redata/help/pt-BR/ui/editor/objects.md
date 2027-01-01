---
title: Objetos
order: 40
translation-of: 731d3806e827
---

# Objetos <!-- #objects -->

O modo **Objetos** põe coisas no mapa: construções, unidades, árvores, afloramentos de pedra e jazidas de ouro, adereços e marcadores. Ele tem duas ferramentas, **Colocar** e **Selecionar, mover, girar**.

![O modo Objetos, colocando um solar](shot:editor-objects)

## Colocar <!-- #place -->

Escolha o que colocar e quem será o dono e clique no solo. Cada clique coloca um objeto.

### Classe <!-- #class -->

O tipo de objeto:

- **Construções:** solares, casas, quartéis, muros, torres… São colocadas prontas, não como obras.
- **Personagens:** camponeses, soldados, navios, animais.
- **Fontes de recursos (árvores…):** coisas que contêm recursos: árvores, afloramentos de pedra e jazidas de ouro.
- **Adereços:** elementos do cenário.
- **Marcadores:** marcas no mapa usadas pela IA e pelos scripts do jogo.

### Jogador <!-- #player -->

O dono do novo objeto. A lista traz todos os jogadores do mapa, inclusive o jogador neutro.

- **As unidades e construções iniciais** pertencem ao jogador que começa com elas.
- **Os animais** pertencem ao jogador neutro nos mapas do próprio jogo.
- **Árvores, afloramentos e jazidas:** para ver de quem são no mapa de que você partiu, selecione um com o Modo desenvolvedor ligado ([abaixo](#select-move-turn)) e veja o **Dono**.

### Direção <!-- #facing -->

Para onde o novo objeto fica virado, de -180° a 180°. Depois de colocá-lo, use **R** e **Shift+R** para girá-lo mais ([Girar](#turning)).

### Filtro <!-- #filter -->

Digite parte de um nome, em inglês, para encurtar a lista: “manor”, “peasant”, “tree”, “gold”, “stone”. Tanto faz usar maiúsculas ou minúsculas.

### A lista de tipos <!-- #the-type-list -->

Todos os tipos de objeto da classe escolhida que existem no conjunto de regras, com o nome que têm nos dados do jogo. Clique em um; ele continua escolhido até você escolher outro.

## Selecionar, mover, girar <!-- #select-move-turn -->

Selecione objetos como no jogo: clique em um ou arraste um retângulo. “Seleção: 3” diz quantos são. Depois use os botões ou as teclas abaixo.

**O que dá para selecionar:** como no jogo, só as suas próprias unidades e construções: as do jogador que você é no editor. Para selecionar objetos de qualquer um, inclusive árvores e afloramentos, abra o depurador (**F2**) e marque **Modo desenvolvedor** na janela *Depuração da interface do cliente* ([ferramentas de desenvolvedor](../../controls/developer-tools.md#debugger-f2)).

### Mover (G) <!-- #move-g -->

A seleção acompanha o mouse, e cada objeto mantém o seu lugar no grupo. Um clique com o botão esquerdo a solta ali; um clique com o direito a devolve ao lugar de antes.

### Girar <!-- #turning -->

- **Girar +15 (R)** e **Girar -15 (Shift+R)** giram cada objeto selecionado em 15° em torno do próprio centro.
- **Girar +90** e **Girar -90** o giram em um quarto de volta.

A área que uma construção ocupa gira com ela.

### Remover (Delete) <!-- #remove-delete -->

Remove do mapa os objetos selecionados. **Delete** faz o mesmo em qualquer modo. Desfazer os traz de volta com o tipo, o dono, o lugar e a direção; os atributos e as ordens se perdem.

## Propriedades <!-- #properties -->

Com exatamente um objeto selecionado, as propriedades dele aparecem abaixo dos botões: o número e o tipo e, em seguida:

### Nome <!-- #name -->

O nome próprio do objeto. A maioria não tem.

### Dono <!-- #owner -->

O jogador a quem ele pertence. Escolha outro para entregá-lo: uma construção passada a outro jogador é dele desde o começo.

### Atributos <!-- #items -->

Os valores do objeto, como a madeira de uma árvore ou o ouro de uma jazida. Cada um tem uma caixa com o valor; **x** o remove.

- **Filtro de atributos** encurta a lista **Novo atributo**.
- **Novo atributo** e **Adicionar** dão ao objeto um atributo da lista do conjunto de regras, com o valor 1. Mude o valor depois.

Toda mudança vale na hora. A mudança em um campo vira um passo de desfazer quando você sai do campo.

## Dicas <!-- #tips -->

- **Uma posição inicial** é o solar de um jogador e alguns camponeses. Veja [posições iniciais](make-a-map.md#7-set-up-the-start-positions).
- **Recursos:** ponha árvores perto de cada posição inicial, para a madeira, e afloramentos de pedra e jazidas de ouro ao alcance. Atenção: a configuração [Recursos aleatórios](../frontend/skirmish/settings.md#randomise-resource) da sala (Médio por padrão) retira os afloramentos de pedra e as jazidas de ouro do próprio mapa e espalha outros. Só com Desligado os seus ficam. As árvores nunca mudam. Veja [recursos](../../mechanics/resources.md).
- **Mapas justos:** dê a cada posição inicial os mesmos recursos às mesmas distâncias.
