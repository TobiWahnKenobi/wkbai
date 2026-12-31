---
title: Coca
order: 10
translation-of: 11258b803fbc
---

# Coca

<!-- gen:icon -->
![Coca](game:interface/icons/characters/unaligned_cog.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Cog
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 25 comida, 150 madeira, 10 ouro |
| Consumo de comida | 1 |
| Pontos de vida | 700 |
| Armadura | 5 (frente 25, lados 10, retaguarda 5) |
| Ataque corpo a corpo | 20 a cada 2 s |
| Velocidade | 6 |
| Campo de visão | 15 (75 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

A coca é o navio de transporte: leva tropas, carroças e máquinas pela água e pode transportar mercadorias entre portos. Tem 700 pontos de vida e armadura de 25 na proa, 10 nos lados e 5 na popa, e nenhuma arma. Custa 25 de comida, 150 de madeira e 10 de ouro no [porto](../buildings/dock-wood.md).

## Treinado em / construído por <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Treinado em:** [Porto](../buildings/dock-wood.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada além da construção que treina a unidade e do custo.
<!-- /gen:needs -->

## Leva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada: não libera nenhuma construção, unidade ou pesquisa.
<!-- /gen:leads -->

## Ordens <!-- #commands -->

<!-- gen:commands -->
- [Parar](../commands/halt.md)
- [Entregar recursos (coca, porto de destino)](../commands/cog-set-up-drop-off-dock.md)
- [Reparar (no porto)](../commands/docking.md)
- [Embarcar a próxima unidade selecionada](../commands/pick-up-passenger.md)
- [Desembarcar](../commands/unload-passengers.md)
- [Proteger a próxima unidade selecionada](../commands/guard.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Habilidades <!-- #abilities -->

- **Passageiros.** Leva 40: um soldado ou um cavaleiro conta como 1, uma carroça como 3, um aríete, uma bombarda ou uma carroça explosiva como 5. Outros navios, o Arcanjo e Abadom não podem embarcar.
  - **[Subir a bordo](../commands/board-vessel.md)** (na unidade) ou **[Embarcar a próxima unidade selecionada](../commands/pick-up-passenger.md)** (na coca): as unidades embarcam a até 6 m; a coca espera por quem vai embarcar a até 40 m de distância.
  - **[Desembarcar](../commands/unload-passengers.md):** cada passageiro é deixado na terra mais próxima. A coca precisa estar junto a uma margem onde as tropas possam andar.
  - **Naufrágio.** Se a coca afundar em alto-mar, todos a bordo se afogam; perto da margem, são deixados em terra.
- **[Entregar recursos (coca, porto de destino)](../commands/cog-set-up-drop-off-dock.md):** uma linha de suprimentos por mar. A coca espera no seu porto até haver 50 de mercadorias ou mais, carrega até 500, leva tudo ao depósito ultramarino do porto (ou ao seu porto mais próximo que tenha estrada até o palácio) e repete.
- **[Reparar (no porto)](../commands/docking.md):** a menos de 25 m do seu porto, o navio recupera 10 pontos de vida por segundo, ao custo de 1 madeira por segundo.

## Forte contra <!-- #strong-against -->

- Nada: ela não tem ataque.

## Fraco contra <!-- #weak-against -->

Os valores de dano abaixo são por golpe ou por disparo, antes dos bônus de pesquisa, experiência, altura e formação: o ataque menos a armadura do lado atingido (veja [Combate](../mechanics/combat.md)).

- **Navios de guerra.** Uma bala de [galeaça](bombard-boat.md) causa 25 na proa e 40 no lado; um [brulote](fire-boat.md) causa 20 por flecha no lado, três flechas a cada 2 s.
- **Carroças explosivas a bordo**: se uma explodir, a coca é destruída.

## Dicas <!-- #tips -->

- Limpe as águas com navios de guerra antes de mandar uma coca carregada.
- Vire a proa para o inimigo: armadura de 25 na frente contra 10 nos lados.
- Desembarque as tropas onde a margem é plana e aberta; do contrário, elas não conseguem descer.
