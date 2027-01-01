---
title: Treinamento e pesquisa
order: 65
translation-of: c2d4a624e5a9
---

# Treinamento e pesquisa <!-- #training-and-research -->

## Treinar unidades <!-- #training-units -->

Selecione uma construção e clique no botão de uma unidade no painel de comandos ([painel de comandos](../ui/hud/command-panel.md)).

- **O preço é pago no clique.** Cada clique põe mais uma unidade na fila, atrás das outras. Cancelar uma unidade da fila (clique no ícone dela) devolve o preço inteiro.
- **Estados do botão:**
  - aceso: você pode treiná-la agora;
  - cinza: você ainda não tem recursos para ela ou está no limite de população; ela será treinada assim que for possível;
  - pálido: falta uma construção ou pesquisa (a dica diz qual), ou o seu [alinhamento](alignment.md) a exclui;
  - com um aviso: treiná-la faria o seu exército passar do suprimento de comida ([comida e consumo](population-and-food.md)). Você ainda pode treiná-la.
- **Tempo de treinamento.** Uma unidade cresce dentro da construção, um tanto fixo a cada momento, até ter todos os pontos de vida. Por isso, uma unidade grande demora mais que uma pequena. A barra de progresso da construção mostra o avanço.
- **O limite de população** pausa a fila enquanto você está nele ([população](population-and-food.md#the-population-limit)).
- **Ponto de encontro.** Com a construção selecionada, clique com o botão direito no chão (ou numa árvore, fazenda, mina ou boneco de treino): as novas unidades vão para lá e, se for um trabalho, começam a fazê-lo.

## Pesquisa <!-- #research -->

Algumas construções oferecem **pesquisas** (também chamadas de melhorias) em vez de unidades. Cada jogador paga uma pesquisa uma única vez, e ela vale para todas as suas unidades, inclusive as treinadas depois.

- Clique no botão da pesquisa; o preço é pago na hora, e a barra da construção se enche, um passo por segundo, até o fim. Um gongo soa quando ela termina.
- Se a construção for destruída antes do fim da pesquisa, você pode começá-la de novo em outro lugar.
- A dica do botão mostra a pesquisa e o que ela faz. As páginas de [melhorias](../upgrades/index.md) trazem todas.

## Armaduras e armas <!-- #armour-and-weapons -->

A [ferraria](../buildings/blacksmith.md) melhora as armaduras e as armas de cada classe em três níveis. Cada nível multiplica o ataque ou a armadura da classe:

| Nível | Multiplicador | Liberado por |
|---|---|---|
| 1 | ×1,15 | a própria ferraria |
| 2 | ×1,3 | um [mosteiro](../buildings/monastery.md), um [bosque sagrado](../buildings/temple.md) ou uma [serraria](../buildings/sawmill.md) |
| 3 | ×1,45 | a [universidade](../buildings/university.md) |

As quatro classes são pesquisadas separadamente:

| Classe | Armadura | Armas |
|---|---|---|
| Infantaria pesada | [Armadura de escamas](../upgrades/heavy-infantry-scalemail.md), [cota de malha](../upgrades/heavy-infantry-chainmail.md), [armadura de placas](../upgrades/heavy-infantry-plate-armour.md) | [Aço de Damasco](../upgrades/heavy-infantry-damascene-blade.md), [aço caldeado](../upgrades/heavy-infantry-pattern-welded-blade.md), [aço temperado](../upgrades/heavy-infantry-tempered-steel-blade.md) |
| Infantaria leve | [Armadura de couro](../upgrades/light-infantry-leather-armour.md), [couro endurecido](../upgrades/light-infantry-hardened-leather-armour.md), [armadura de argolas](../upgrades/light-infantry-ringmail-armour.md) | [Pontas de ferro](../upgrades/light-infantry-iron-tipped-weapon.md), [pontas de aço](../upgrades/light-infantry-steel-tipped-weapon.md), [armas perfurantes](../upgrades/light-infantry-armour-piercing-weapon.md) |
| Cavalaria pesada | [Barda de couro](../upgrades/heavy-cavalry-leather-barding.md), [barda de malha](../upgrades/heavy-cavalry-mail-barding.md), [barda de placas](../upgrades/heavy-cavalry-plate-barding.md) | [Ferraduras](../upgrades/horse-shoe.md), [estribos](../upgrades/stirrup.md), [cavalos de guerra](../upgrades/warhorse.md) |
| Cavalaria leve | [Gibão acolchoado](../upgrades/light-cavalry-quilted-hauberk.md), [barda de malha](../upgrades/light-cavalry-mail-barding.md), [barda de placas](../upgrades/light-cavalry-plate-barding.md) | [Pontas de ferro](../upgrades/light-cavalry-iron-tipped-weapon.md), [pontas de aço](../upgrades/light-cavalry-steel-tipped-weapon.md), [armas perfurantes](../upgrades/light-cavalry-armour-piercing-weapon.md) |

Os multiplicadores entram no cálculo do dano ([combate](combat.md#hand-to-hand-damage)): armas melhores aumentam o ataque antes da armadura; armaduras melhores aumentam a armadura que é descontada.

## Pesquisas econômicas <!-- #economy-research -->

| Pesquisa | Onde | Efeito |
|---|---|---|
| [Arado pesado](../upgrades/heavy-plough.md), [arreio de cavalo](../upgrades/horse-harness.md), [rotação de culturas](../upgrades/crop-rotation.md) | [Casa das guildas](../buildings/guildhall-stone.md) | suprimento de comida por lavrador 6, 10, 15 ([comida](population-and-food.md#the-food-support)) |
| [Moinho de vento avançado](../upgrades/advanced-windmill.md), [serraria avançada](../upgrades/advanced-sawmill.md) | [Universidade](../buildings/university.md) | bônus do moinho ou da serraria ×2,5 em vez de ×2 |
| [Visão compartilhada](../upgrades/reconnaissance.md) | [Entreposto comercial](../buildings/trading-post.md) | seus aliados veem o que as suas unidades veem ([névoa de guerra](fog-of-war.md#allies)) |

![O painel de comandos de uma ferraria com as pesquisas de armaduras e armas](shot:mech-research-blacksmith)
