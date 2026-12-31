---
title: Cerco
order: 110
translation-of: d3fe60d2ce65
---

# Cerco <!-- #siege -->

Construções e muros são resistentes. Uma espada ou uma lança causa só **0,1** de dano estrutural por golpe, por isso um exército sem máquinas de cerco pode levar uma eternidade com uma única casa. Para tomar uma cidade, você precisa das ferramentas certas.

## Dano estrutural <!-- #structural-damage -->

O dano às construções é contado à parte do dano às unidades. Alguns exemplos do conjunto de regras:

| Atacante | Dano estrutural |
|---|---|
| soldados, camponeses | 0,1 por golpe |
| [Sapador](../units/sapper.md) | 20 por golpe |
| [Aríete](../units/battering-ram.md), [fera fomoriana](../units/rock-thrower.md) | 40 por golpe |
| Pedra de [manganela](../units/mangonel.md) | 40 |
| Bala de [bombarda](../units/bombard.md) | 50 |
| Pedra de [trabuco](../units/trebuchet.md) | 65 |
| [Lança-foguetes](../units/rocket-launcher.md) | 135 por golpe; os foguetes, 250 perto de onde caem |
| [Elefante de guerra imperial](../units/war-elephant.md), elementais grandes | 80 a 100 |
| [Arcanjo](../units/michael.md), [Abadom](../units/abaddon.md) | 150 |

O fogo também causa dano contínuo ([as construções e a construção](buildings-and-construction.md#fire)).

## Máquinas de cerco <!-- #siege-engines -->

- **Alcance.** As máquinas de cerco disparam longe (uma manganela, 90 m; uma bombarda, 150 m; um trabuco, 160 m; foguetes, 200 m), mas não acertam nada que esteja perto: 15 m para uma manganela, 20 m para um trabuco ou uma bombarda, 25 m para foguetes.
- **Montagem.** Um trabuco é construído no local e fica ali: não pode se mover. Um lança-foguetes precisa ser desmontado para se mover ([Atrelar](../commands/limber.md), 5 segundos) e [montado](../commands/unlimber.md) para disparar. Manganelas e bombardas disparam na hora.
- **Dano em área.** As pedras atingem todos a até 8 m de onde caem, inclusive os seus homens ([combate](combat.md#splash-and-friendly-fire)). Quem constrói ou repara uma construção atingida também se fere.
- **O fogo grego** (pesquisa para o trabuco) incendeia construções num raio de 10 m.
- **A munição** acaba; um [carroção de suprimentos](../units/supply-wagon.md) reabastece as máquinas.
- **Proteja-as.** As máquinas de cerco são lentas e fracas de perto. A cavalaria leve e as tropas corpo a corpo acabam depressa com uma máquina sem escolta.

## Passar por cima dos muros e através deles <!-- #getting-over-and-through-walls -->

- **[Torre de cerco](../units/siege-tower.md):** encostada num muro, permite que as tropas dentro dela [subam](../commands/scale-siege-tower.md) e desçam do outro lado.
- **[Sapadores](../units/sapper.md)** cavam [minas explosivas](../buildings/explosive-mine.md) (pesquisa no arsenal) sob muros e construções e as detonam. Um sapador inimigo pode [desarmar](../commands/defuse-mine.md) uma mina.
- **[Espiões](../units/spy.md)** podem pôr fogo em construções ([Incendiar](../commands/arson.md)) e [explodir portões](../commands/blow-open-gates.md).
- **Caminho bloqueado:** quando os soldados não conseguem chegar ao alvo porque um muro ou uma construção inimiga está no caminho, eles atacam esse muro ou essa construção. Arqueiros e mosqueteiros atiram contra o obstáculo.

## Defesa <!-- #defending -->

- **Os muros** vêm com a cidade. As pesquisas da casa das guildas transformam a sua paliçada em muros de pedra e depois nos muros renascentistas e imperiais ([Melhoria: muro fortificado](../upgrades/stockade-to-unaligned-wall.md), [Melhoria: muro ameado](../upgrades/unaligned-wall-to-technological-wall.md), [Melhoria: muralha](../upgrades/technological-wall-to-celestial-wall.md)).
- **Os portões** deixam suas tropas saírem e mantêm os inimigos diante do muro. Abra e feche os portões no painel deles.
- **Torres e fortes** disparam quando têm guarnição ([guarnições](buildings-and-construction.md#garrisons)). Uma guarnição é expulsa, ilesa, quando a construção cai abaixo de 10%.
- **Repare** os muros com camponeses ([Reparar o muro](../commands/repair-wall.md)), mesmo sob ataque.

![Um trabuco e manganelas bombardeiam um muro de pedra, protegidos por homens de armas](shot:mech-siege-trebuchet)

> **wkbai.** Nem no original nem no wkbai dá para andar no alto dos muros: as tropas da torre de cerco descem no chão do outro lado.
