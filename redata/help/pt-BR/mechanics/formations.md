---
title: Formações
order: 90
translation-of: b14d96dd7a54
---

# Formações <!-- #formations -->

Oito ou mais soldados de um mesmo tipo podem se formar em bloco. Uma formação se move junta, luta junta e divide os golpes que recebe. Como dar a ordem está em [a ordem Formar](../commands/formation.md); esta página trata das regras.

## Entrar em formação <!-- #forming-up -->

- **Pelo menos 8** unidades. Tropas a pé e a cavalo, arqueiros e piques podem se misturar na mesma formação ([formações mistas](#mixed-formations)).
- **Quatro formas:** linha, coluna, círculo e cunha. A cunha é só para unidades pesadas.
- **Entrar:** outras unidades do tipo podem [entrar na formação](../commands/join-formation.md); ela se rearruma com elas.
- **Desfazer-se:** uma formação que cai abaixo de **8** membros se desfaz em unidades avulsas.

| Forma | Como se dispõe |
|---|---|
| **Linha** | pelo menos duas fileiras, até 12 por fileira |
| **Coluna** | cerca de dez fileiras de profundidade, estreita |
| **Cunha** | um na ponta, depois 2, 3, 4… |
| **Círculo** | anéis voltados para fora; o raio do anel externo é de 12 m ou mais |

## Bônus <!-- #bonuses -->

Uma formação multiplica o ataque e a armadura dos membros e muda a velocidade de marcha:

| Forma | Ataque | Armadura | Velocidade (a pé / a cavalo) | Divide um golpe com | Dano total sofrido |
|---|---|---|---|---|---|
| Linha | ×1,2 | ×1,2 | −10% / −10% | os 5 mais próximos | 60% |
| Coluna | ×0,7 | ×0,5 | +40% / ±0 | os 2 mais próximos | 20% |
| Cunha | ×1,5 | ×0,5 | ±0 / +10% | os 4 mais próximos | 40% |
| Círculo | ×1,0 | ×1,5 | ±0 / ±0 | os 8 mais próximos | 80% |

- **Uma armadura acima de 1 protege mais:** a armadura é descontada do ataque; assim, uma armadura de ×1,5 desconta de cada golpe metade a mais.
- **Dano dividido.** Um golpe de mais de 4 pontos de vida em um membro da formação não é absorvido só por ele: a parte indicada é distribuída por igual entre os membros mais próximos, incluindo o atingido. Uma linha que recebe um golpe de 10 perde 6 pontos de vida ao todo, 1,2 para cada um de 5 homens. Uma formação que ainda não está pronta (ainda marchando para os lugares) não divide.
- **O primeiro golpe da cunha** causa o triplo do dano, uma vez a cada ordem de cunha.
- **A infantaria pesada em círculo** sofre 30% menos com projéteis, e um círculo responde a ataques de todos os lados.
- **A experiência** é a média da formação para todos os que estão abaixo dela ([experiência](experience.md)).

## Lutar <!-- #fighting -->

- **Com ordem de atacar**, uma formação marcha até o alvo em bloco e ataca assim que chega: cada membro escolhe uma vítima a até 40 m e avança contra ela, a cavalo ou a pé, se ainda não a alcança. Todo membro que ainda não tem uma vítima é enviado contra uma; assim, a formação inteira luta, em linha ou em coluna como em cunha, e não só os primeiros a fazer contato. A cada 2,5 segundos, os que se afastaram mais de 30 m são chamados de volta e, terminada a luta, o bloco se refaz onde está.
- **Sem ordem**, uma formação de corpo a corpo não avança contra o que se aproxima. Ela reage aos golpes:
  - um golpe na **frente** de um membro (ou em qualquer ponto de um círculo) faz a formação inteira revidar;
  - um golpe no **flanco ou na retaguarda** de um membro o faz sair da formação e lutar sozinho; depois de 5 segundos, o resto da formação também entra na luta. O membro volta quando fica ocioso.
- **As formações de tiro** disparam dos seus lugares e nunca saem do bloco para disparar. Paradas, atiram em tudo o que está ao alcance e ignoram a ordem Não disparar. Atacadas corpo a corpo, revidam.
- **A carga de uma cunha** funciona da mesma forma: os cavaleiros da ponta golpeiam primeiro, e os demais entram na luta em poucos segundos, também quando a cunha recebe a ordem de atravessar o inimigo.
- **Entrar a cavalo no meio do inimigo:** um montado que acaba no meio de soldados inimigos, por exemplo depois que uma cunha atravessa uma linha de lançadores de dardos ou de outras tropas de fustigação, luta contra eles em vez de ficar parado no meio deles.
- **Depois de mudar de forma**, a formação conta como ociosa assim que está arrumada; por isso, os arqueiros e outras tropas de tiro dentro dela voltam a disparar nos inimigos que veem.
- **As tropas leves em formação não fustigam.**
- **Os membros gravemente feridos** (com 15% dos pontos de vida ou menos) saem e correm para casa.
- Não existe moral: uma formação não debanda.

## Mover-se <!-- #moving -->

- Uma formação marcha a três quartos da velocidade do membro mais lento, para que os de trás consigam alcançá-la.
- Um **círculo** não se move. Ele não aceita ordens de marchar, seguir, proteger ou atacar: mude a forma primeiro. Só luta contra inimigos a até 8 m.
- Em terreno acidentado, os membros podem sair dos seus lugares por um tempo e depois alcançar os outros.

## Formações mistas <!-- #mixed-formations -->

No original, uma formação mista tirava o espaçamento da unidade que viesse primeiro e punha cada membro onde ele estivesse por acaso; assim, os arqueiros iam parar na primeira fileira e os cavaleiros apertavam os lanceiros.

Com as **Formações mistas melhoradas** do wkbai (ligadas por padrão, [a opção](../options/controls/mouse.md#improved-mixed-formations)):

- os lugares são espaçados para o membro mais largo, mas nunca a mais de 25 m do centro, para que as pontas continuem na luta;
- em linha, coluna ou cunha, os montados ocupam as pontas; as tropas de corpo a corpo, as fileiras da frente; os arqueiros e mosqueteiros, as de trás;
- o alcance da formação até um alvo é avaliado para cada tipo de membro e, quando ela é enviada para lutar, seus arqueiros e mosqueteiros disparam em vez de puxar a espada.

O membro mais lento define o passo da formação nos dois casos.

![Uma linha de homens de armas resiste à cavalaria, com um círculo atrás](shot:mech-formations-line-orb)

> **wkbai.** Versões anteriores do wkbai deixavam só os três primeiros membros de uma formação lutar, enquanto os demais ficavam parados; agora todos lutam, como no original.
