---
title: Experiência
order: 80
translation-of: 9a70a898a59f
---

# Experiência <!-- #experience -->

As unidades melhoram lutando. Cada unidade tem um valor de **experiência** que começa em 0 e cresce até o máximo do seu tipo. O painel de seleção o mostra como um arco de 16 segmentos em volta do retrato da unidade ([painel de seleção](../ui/hud/selection-panel.md)).

## Como se ganha <!-- #how-it-is-gained -->

| Ação | Experiência ganha |
|---|---|
| um golpe corpo a corpo que acerta | 0,008 |
| uma flecha disparada ou um dardo lançado | 0,016 |
| uma bala disparada | 0,008 |
| um disparo de máquina de cerco, uma flecha incendiária, um tiro de metralha, um foguete | 0,02 |
| um golpe em um [boneco de treino](../buildings/training-dummy.md) | 0,0025 |

O **máximo** é 0,75 para as tropas simples do começo (lanceiros, arqueiros, lançadores de dardos, batedores, mercenários e outras), 1 para a maioria das demais e 1,15 para algumas grandes unidades e heróis. No máximo, o ganho para.

## Efeito <!-- #what-it-does -->

- **Corpo a corpo:** a experiência soma a cada golpe essa parte do ataque da unidade. Com 0,75, um golpe causa 75% a mais antes da armadura; com 1, o dobro.
- **Projéteis:** com experiência, os disparos caem mais perto do alvo. A dispersão de um arqueiro no alcance máximo cai de 3 m para 2,25 m com a experiência completa; a de uma manganela ou de um trabuco cai pela metade. O dano do projétil não aumenta.
- **Em formação**, cada membro luta com a própria experiência ou com a média da formação, a que for maior ([formações](formations.md)).

## Boneco de treino <!-- #training-dummy -->

Um [boneco de treino](../buildings/training-dummy.md) (depois que você tem um quartel) permite que os soldados ganhem experiência sem lutar:

- **Quatro de cada vez.** Um boneco tem quatro lugares, dois na frente e dois atrás. Uma quinta unidade enviada para lá vai ao boneco mais próximo com lugar livre, num raio de 350 m, ou espera.
- **Só até a metade.** O treino para na metade da experiência máxima da unidade; o resto tem de ser conquistado em batalha.
- Use [Treinar](../commands/train.md) ou marque o ponto de encontro de um quartel em um boneco, para que os recém-treinados comecem logo a praticar.

![O arco de experiência no painel de seleção de um cavaleiro veterano](shot:mech-experience-arc)

> **wkbai.** O wkbai também conta os abates e a idade de cada unidade, dá um nome a ela e transforma os melhores combatentes em heróis: veja [histórico das unidades e heróis](unit-history.md). Isso não muda a maneira como lutam.
