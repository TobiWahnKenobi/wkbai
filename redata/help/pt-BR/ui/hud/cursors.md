---
title: Cursores
order: 110
translation-of: 8c542a385e99
---

# Cursores <!-- #cursors -->

Com algo selecionado, o ponteiro do mouse mostra **o que um clique com o botão direito faria** naquele ponto. Sobre uma árvore, o ponteiro de um camponês vira um machado; sobre um inimigo, o de um soldado vira uma espada. Sem nada selecionado, ou sem nada para fazer ali, ele é a seta simples.

O cursor e o clique direito sempre concordam: o que o cursor mostra é a ordem que o clique direito dá.

## Os cursores comuns <!-- #the-common-cursors -->

As imagens são do próprio jogo; os arquivos ficam em `Interface\`, na sua instalação.

| Cursor | Arquivo | Ordem | Quando aparece |
|---|---|---|---|
| ![](game:Interface/C_DEFAULT.TGA) | C_Default | – | Nada para fazer aqui |
| ![](game:Interface/C_Move.tga) | C_Move | Mover | Sobre terreno aberto |
| ![](game:Interface/c_attack_normal.tga) | c_attack_… | Atacar | Sobre um inimigo: veja [abaixo](#attack-cursors) |
| ![](game:Interface/c_chop_wood.tga) | c_chop_wood | Cortar uma árvore | Um camponês sobre uma árvore com madeira, com menos de 5 lenhadores nela |
| ![](game:Interface/c_minerock.tga) | c_minerock | Extrair (pedra ou ouro) | Um camponês sobre um afloramento de pedra ou uma jazida de ouro |
| ![](game:Interface/C_Food.tga) | C_Food | Trabalhar na fazenda | Um camponês sobre uma fazenda sua em que ninguém trabalha |
| ![](game:Interface/C_Deliver.tga) | C_Deliver | Entregar recursos | Alguém com uma carga, sobre uma construção que a recebe |
| ![](game:Interface/c_repair.tga) | c_repair | Concluir a obra, Reparar | Um construtor sobre uma construção inacabada ou danificada que não está em chamas |
| ![](game:Interface/c_entre.tga) | c_entre | Guarnecer, entrar | Sobre uma construção ou carroça com lugar |
| ![](game:Interface/C_Defend.tga) | C_Defend | Proteger | Sobre qualquer unidade ou construção sua ou de um aliado |
| ![](game:Interface/C_Train.tga) | C_Train | Treinar | Um soldado que ainda está aprendendo, sobre um boneco de treino com lugar |
| ![](game:Interface/c_heal.tga) | c_heal | Curar, Repor munição | Um curandeiro sobre uma unidade ou formação ferida |
| ![](game:Interface/c_shop.tga) | c_shop | Comerciar na loja, trocar mercadorias por ouro | Um lojista ou mercador sobre uma loja ou um mercado |
| ![](game:Interface/c_board.tga) | c_board | Subir a bordo | Sobre um barco com lugar |
| ![](game:Interface/c_follow.tga) | c_follow | Seguir | Sobre uma unidade (segure **F**) |
| ![](game:Interface/c_join_formation.tga) | c_join_formation | Entrar na formação | Um soldado sobre uma formação |
| ![](game:Interface/c_arson.tga) | c_arson | Incendiar | Sobre uma construção inimiga |

**Proteger é a ordem de reserva sobre o que é seu.** Sobre uma fazenda em que já se trabalha, sobre um boneco de treino com cinco soldados ou com um soldado que já treinou metade, o cursor é Proteger: está certo, as outras ordens não cabem ali.

Cada ordem do conjunto de regras pode trazer seu próprio cursor: feitiços, atos de Deus, a captura de construções, a explosão de portões, o trabalho dos sacerdotes e dos druidas. As ordens de um mod trazem os delas.

## Cursores de ataque <!-- #attack-cursors -->

Sobre uma unidade inimiga, um combatente mostra uma de três espadas:

- **verde:** o confronto favorece a sua unidade (segundo os valores do conjunto de regras para quais tipos de unidade se saem bem contra quais);
- **vermelha:** favorece o inimigo;
- **simples:** não favorece muito nenhum dos dois, ou o alvo é uma construção.

## Projéteis e máquinas de cerco <!-- #missiles-and-siege-engines -->

Arqueiros, mosqueteiros e máquinas de cerco mostram:

- **uma flecha** onde podem atirar;
- **uma flecha em chamas** contra uma construção, quando atiram fogo;
- **“perto demais”** dentro do alcance mínimo de uma máquina de cerco;
- **“fora de alcance”** além de onde ela chega.

## Mais de uma ordem <!-- #more-than-one-order -->

Muitas vezes, várias ordens cabem no mesmo ponto: um soldado sobre uma construção aliada pode protegê-la ou guarnecê-la. O cursor mostra a primeira que cabe, na ordem em que o conjunto de regras as lista, com Mover sempre por último.

- **E** passa para a próxima ordem que cabe ali ([Próxima ordem no cursor](../../controls/keys.md#selection-and-orders)); depois da última, volta à primeira. A escolha vale até o seu próximo clique com o botão esquerdo.
- **F** pressionado: a ordem Seguir, onde ela cabe; **G** pressionado: Proteger.

## Cursores de patrulha <!-- #patrol-cursors -->

Com **R** pressionado (e algo selecionado), o cursor vira o cursor de patrulha; com **Shift+R**, o de ponto de passagem. Um clique com o botão direito faz então patrulhar. Veja [Ordens](../../controls/orders.md#patrol).

> wkbai: o cursor é escolhido como no original: as ordens que têm cursor, sem os feitiços e os atos de Deus, com Mover por último. Uma formação oferece só o que seus membros oferecem, mais os ataques próprios de formação.
