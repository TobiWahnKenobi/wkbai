---
title: Cavaleiro
order: 10
translation-of: ae699ce3f9f5
---

# Cavaleiro

<!-- gen:icon -->
![Cavaleiro](game:interface/icons/characters/unaligned_knight.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Knight
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 100 comida, 15 ouro |
| Consumo de comida | 2 |
| Pontos de vida | 180 |
| Armadura | 14 (frente 12, lados 5, retaguarda 1) |
| Ataque corpo a corpo | 29 a cada 2,5 s |
| Velocidade | 8,5 |
| Campo de visão | 4 (20 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

O cavaleiro é a cavalaria pesada imperial: 180 pontos de vida, armadura de 12 na frente, 5 nos lados e 1 na retaguarda, e um golpe de 29 pontos com velocidade 8,5. Custa 100 de comida e 15 de ouro e exige a [Cavalaria andante](../upgrades/chivalry.md) ou uma [estátua do Arcanjo](../buildings/michael-statue.md).

![Cavaleiros em cunha atacando em carga arqueiros inimigos](shot:gamedata-knight-charge)

## Treinado em / construído por <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Treinado em:** [Estábulo](../buildings/stables.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- [Cavalaria andante](../upgrades/chivalry.md)
- Só para o lado imperial ou neutro: o botão some assim que você constrói: [Mastro de maio](../buildings/maypole.md) (o caminho pagão).
<!-- /gen:needs -->

## Leva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada: não libera nenhuma construção, unidade ou pesquisa.
<!-- /gen:leads -->

## Ordens <!-- #commands -->

<!-- gen:commands -->
- [Capturar](../commands/capture.md)
- [Pegar a carroça](../commands/take-cart.md)
- [Entrar na formação](../commands/join-formation.md)
- [Parar](../commands/halt.md)
- [Atacar à vontade](../commands/aggression.md)
- [Manter posição](../commands/passivity.md)
- [Interrogar](../commands/interrogate.md)
- [Atacar (Attack)](../commands/attack.md)
- [Guarnecer](../commands/garrison.md)
- [Transformar tropas em camponeses](../commands/military-unit-convert-to-peasant.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Formar](../commands/formation.md)
- [Treinar](../commands/train.md)
- [Repor munição](../commands/resupply.md)
- [Proteger a próxima unidade selecionada](../commands/guard.md)
- [Fugir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Habilidades <!-- #abilities -->

- **Cunha.** Em [cunha](../mechanics/formations.md), o primeiro golpe de cada cavaleiro causa o triplo do dano.
- **Recuo após o choque.** O cavaleiro que golpeia de frente uma infantaria pesada em formação, sem estar em cunha, recua depois do golpe e se afasta 25–35 m.
- **[Pegar a carroça](../commands/take-cart.md):** pode tomar uma carroça cujo condutor foi morto.
- **[Estátua do Arcanjo](../buildings/michael-statue.md):** quando fica pronta, todos os seus cavaleiros viram [cavaleiros imperiais](celestial-knight.md).

## Forte contra <!-- #strong-against -->

Os valores de dano abaixo são por golpe ou por disparo, antes dos bônus de pesquisa, experiência, altura e formação: o ataque menos a armadura do lado atingido (veja [Combate](../mechanics/combat.md)).

- **Tropas de tiro.** 27 por golpe contra um arqueiro ou um mosqueteiro: dois golpes para cada um. De frente, as flechas lhe causam 3 e as balas, 8.
- **Máquinas de cerco**: 24 por golpe contra uma manganela ou uma bombarda; as máquinas são consideradas fracas contra a cavalaria pesada.
- **Flancos e retaguarda da infantaria**: 23 no flanco de um [homem de armas](pikeman.md), 28 na retaguarda.

## Fraco contra <!-- #weak-against -->

- **Piques e lanças de frente.** Um [homem de armas](pikeman.md) lhe causa 23, um [piqueiro imperial](man-at-arms.md) 26, um [guerreiro do sol](pagan-pikeman.md) 28, e de frente ele recua depois de um golpe, a menos que ataque em cunha. O jogo considera piques, lanças e milícia fortes contra a cavalaria pesada.
- **Cavalaria leve**: os lançadores de dardos e os arqueiros montados são considerados fortes contra ele e rápidos demais para serem alcançados.
- **Ficar preso no corpo a corpo**: a armadura da retaguarda é de 1.

## Dicas <!-- #tips -->

- Ataque em carga arqueiros, máquinas de cerco e os flancos da infantaria; evite a frente de uma linha de piques.
- Forme uma cunha antes da carga: o primeiro golpe causa o triplo do dano.
- A armadura da retaguarda é de 1: se ele ficar preso no corpo a corpo, retire-o e faça uma nova carga.
