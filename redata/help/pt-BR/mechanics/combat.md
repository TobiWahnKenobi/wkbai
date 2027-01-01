---
title: Combate
order: 70
translation-of: a0609edd2625
---

# Combate <!-- #combat -->

## Classes de unidades <!-- #unit-classes -->

Toda unidade de combate pertence a uma classe, e as classes se vencem umas às outras em círculo:

| Classe | Exemplos | Papel típico |
|---|---|---|
| **Infantaria pesada** (HI) | [Homem de armas](../units/pikeman.md), [piqueiro imperial](../units/man-at-arms.md) | segura uma linha; detém a cavalaria de frente |
| **Infantaria leve** (LI) | [Arqueiro](../units/archer.md), [mosqueteiro](../units/gunner.md), [lançador de dardos](../units/javelineer.md) | desgasta o inimigo à distância |
| **Cavalaria pesada** (HC) | [Cavaleiro](../units/knight.md), [ginete de batalha](../units/heavy-horseman.md) | atropela as tropas de tiro; ataca pelos flancos e pela retaguarda |
| **Cavalaria leve** (LC) | [Escudeiro](../units/mounted-spearman.md), [batedor](../units/scout.md) | reconhecimento, saques, perseguição |
| **Armas de cerco** (SW) | [Manganela](../units/mangonel.md), [trabuco](../units/trebuchet.md) | construções, tropas amontoadas |

Cada tipo de unidade tem também uma avaliação da sua eficácia contra cada classe; é essa avaliação que o cursor de ataque mostra.

O cursor de ataque indica como é o confronto: **verde** quando a sua unidade é claramente mais eficaz contra o alvo do que ele contra ela, **vermelho** quando é o contrário e sem cor nos outros casos.

## Dano corpo a corpo <!-- #hand-to-hand-damage -->

Cada golpe causa:

> (ataque × pesquisa de armas + ataque × bônus de altura + ataque × experiência) × bônus de ataque da formação
> − armadura do lado atingido × pesquisa de armaduras × bônus de armadura da formação

e nunca menos de 0.

- **Armadura por lado.** Toda unidade tem um valor de armadura para a frente, a esquerda, a direita e a retaguarda. Conta o lado da vítima que está virado para o atacante. A maioria das unidades é protegida sobretudo na frente, então um golpe no flanco ou nas costas costuma entrar inteiro.
- **Altura.** Golpear de cima para baixo acrescenta até metade do ataque; em terreno plano ou de baixo para cima, nada.
- **A experiência** acrescenta a sua própria parte do ataque (até +75% ou +100%, veja [experiência](experience.md)).
- **A pesquisa** multiplica o ataque e a armadura (×1,15, ×1,3, ×1,45; [treinamento e pesquisa](upgrades-and-research.md#armour-and-weapons)).
- **As formações** multiplicam os dois mais uma vez ([formações](formations.md#bonuses)).
- **Três de cada vez.** No máximo três unidades lutam corpo a corpo contra o mesmo inimigo; as outras procuram outra vítima por perto.
- **Carga.** A cavalaria galopa até o alvo, mas a carga em si não causa dano a mais. Só o primeiro golpe de uma cunha causa (abaixo).
- **O primeiro golpe da cunha** causa o triplo do dano ([formações](formations.md)). Todos os montados participam da carga, tanto em cunha quanto em linha ou em coluna, e não só os da frente ([lutar em formação](formations.md#fighting)).
- **Cavalaria contra piques.** A cavalaria pesada que ataca de frente uma infantaria pesada em formação se afasta depois do golpe, a menos que ataque em cunha.

## Projéteis <!-- #missiles -->

- **O alcance** é o campo de visão da unidade em metros (valor de visão × 5): um arqueiro enxerga e dispara a 70 m. Um terreno mais alto aumenta os dois ([névoa de guerra e visão](fog-of-war.md#how-far-a-unit-sees)).
- **Cadência:** cerca de um disparo a cada 3 s para um arqueiro, 4 s para um mosqueteiro, 7 s para uma manganela, 12 s para um trabuco; cada vez um pouco mais rápido ou mais lento, ao acaso.
- **Mira, não dados.** Não há sorteio de acerto: um projétil atinge o que encontra na sua trajetória. Cada disparo se dispersa em torno do alvo, mais quanto maior a distância e menos quanto mais experiente o atirador. Um arqueiro inexperiente no alcance máximo erra por até 3 m; um mosqueteiro, por até 5 m. Os disparos contra uma construção não se dispersam: vão todos para o mesmo ponto dela.
- **Por cima de obstáculos.** Arqueiros e lançadores de dardos disparam em arco por cima de muros e colinas quando não veem o alvo diretamente, mas com muito menos precisão (o triplo da dispersão). **Os mosqueteiros precisam de uma linha de visão livre** e, sem ela, não disparam.
- **Dano:** o dano do projétil × pesquisa, menos a armadura do lado atingido, mas sempre pelo menos 1. Disparar de cima acrescenta 5% por metro de altura, até o dobro. A infantaria pesada em círculo sofre 30% menos com projéteis.
- **Alcance mínimo.** As manganelas não conseguem disparar a menos de 15 m; os trabucos e as bombardas, a menos de 20 m; os lança-foguetes, a menos de 25 m.
- **Munição.** As unidades de tiro levam uma quantidade limitada (um arqueiro, 6 disparos; um mosqueteiro, 16); as máquinas de cerco, poucos. A munição se repõe sozinha, devagar. Um [carroção de suprimentos](../units/supply-wagon.md), uma torre, um forte, o quartel ou o arsenal a repõem mais depressa. As flechas incendiárias gastam munição rapidamente.

## Dano em área e fogo amigo <!-- #splash-and-friendly-fire -->

- **Os projéteis de todo tipo** (flechas, balas, dardos, bolas de canhão, foguetes) passam por árvores e plantações e pelas unidades suas e dos seus aliados. **As construções os detêm**, também as suas e as dos aliados.
- **As pedras de manganelas, trabucos e bombardas** ferem **todos num raio de 8 m** do ponto em que caem, com um décimo do dano: inclusive as suas unidades e as dos aliados.
- **Os foguetes** ignoram a armadura e ferem tudo num raio de 30 m, e muito mais a menos de 10 m.
- Quem dispara fica visível por alguns segundos para o dono do alvo, mesmo na névoa de guerra.

## Posturas <!-- #stances -->

São definidas no painel de comandos da unidade ([ordens](../commands/index.md)):

- **[Não disparar](../commands/hold-fire.md)** / **[Disparar à vontade](../commands/fire-at-will.md)**: as unidades de tiro esperam uma ordem ou disparam no que entra no alcance.
- **[Manter posição](../commands/hold-ground.md)**: a unidade não anda até os alvos.
- **[Fustigar](../commands/skirmish-mode.md)**: arqueiros e mosqueteiros recuam diante dos inimigos que se aproximam, mantendo uma distância de cerca de metade do alcance de tiro (um arqueiro, uns 35 m), e disparam enquanto recuam.
- Unidades de tiro forçadas ao corpo a corpo se defendem com uma adaga.

## Feridos e à beira da morte <!-- #wounded-and-dying -->

- Uma unidade em formação que cai a **15%** dos pontos de vida sai da formação e corre para a aldeia ou a sede mais próxima.
- Os camponeses entram em pânico quando são atingidos ([camponeses](peasants-and-work.md#danger)).
- Não existe moral: os soldados não debandam.

## Cura <!-- #healing -->

- **Os [carroções de suprimentos](../units/supply-wagon.md)** curam e reabastecem as unidades aliadas por perto.
- **Os [monges](../units/monk.md)** e algumas unidades santas curam.
- Uma ovelha abatida deixa carne: uma unidade ferida pode comê-la, 5 pontos de vida por mordida.

![Arqueiros em linha disparam de uma colina contra a cavalaria](shot:mech-combat-archers-hill)

> **wkbai.** Os abates são contados por unidade no [histórico das unidades](unit-history.md).
