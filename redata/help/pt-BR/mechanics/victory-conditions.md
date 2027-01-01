---
title: Vitória e derrota
order: 190
translation-of: a5177036a651
---

# Vitória e derrota <!-- #victory-and-defeat -->

## Modo Padrão <!-- #standard-mode -->

- **Você perde** quando o seu último solar, torre de menagem, castelo ou palácio é destruído. Tudo o mais que é seu cai junto: suas unidades somem e suas construções desabam. Você também perde se não lhe restar nada.
- **Você vence** quando é o último jogador de pé ou quando todos os que restam são seus aliados: aliados vencem juntos.
- Quem perde é avisado por uma mensagem; pode ficar e assistir ao resto da partida, sem a névoa ([névoa de guerra](fog-of-war.md#settings)), ou sair.

### Peça do rei <!-- #king-piece -->

Com **Peça do rei** ligado na sala, cada jogador tem também um **rei**, que no início fica diante do solar. Ele tem a aparência do senhor do seu lado e muda com o seu [alinhamento](alignment.md).

- **Você perde** quando o seu rei é morto ou quando a sede em que ele se instalou é destruída. Para mudar de sede, ele entra em outra das suas.
- Mantenha-o em segurança: ponha-o numa guarnição, dê-lhe escolta e não o mande para a guerra.

## Modo Valhalla <!-- #valhalla-mode -->

Uma batalha sem economia: exércitos comprados antes da partida lutam por bandeiras.

- **O exército:** na aba *Alistamento* da sala, cada jogador gasta **Pontos de recursos** (2500 por padrão) em companhias do seu alinhamento ([Alistamento](help:ui/frontend/skirmish/army)). No início, tudo é retirado, menos o seu solar, e as suas companhias se reúnem em volta dele e se formam em coluna.
- **Comida:** você começa com a *Comida no modo Valhalla* (20.000 por padrão) para sustentar o exército; não há fazendas para produzir mais.
- **Vidas:** com *Vidas por unidade* definido, um soldado morto volta como reforço nos pontos de encontro do seu solar enquanto tiver vidas. *Infinitas* (o padrão) traz todos de volta.
- **Bandeiras:** o mapa tem bandeiras que podem ser capturadas (4 por padrão). [Capture](../commands/capture.md) uma levando uma unidade até ela. Cada bandeira em seu poder soma seus pontos de vitória ao seu placar a cada segundo.
- **Você vence** ao alcançar o **Limite de pontos de vitória** (10.000 por padrão) ou ao ser o último exército de pé (com os seus aliados).

As regras das bandeiras são os scripts “King of the Hill” (Rei da colina) do conjunto de regras.

> **wkbai.** O script original dizia a quem alcançava o Limite de pontos de vitória que tinha perdido, e ao perdedor que tinha vencido. A correção do wkbai dá a vitória ao jogador certo.

## A campanha <!-- #the-campaign -->

Cada província da [campanha Fazedor de reis](campaign.md) tem os próprios objetivos, apresentados no início e em Objetivos da missão (O). Vencer conquista a província; perder leva você de volta ao menu principal sem ganhar nada.

![A mensagem de vitória depois da queda do último solar inimigo](shot:mech-victory-message)
