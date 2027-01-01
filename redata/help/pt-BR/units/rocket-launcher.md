---
title: Lança-foguetes
order: 10
translation-of: a64f5d62baec
---

# Lança-foguetes

<!-- gen:icon -->
![Lança-foguetes](game:interface/icons/characters/tech_missile_launcher.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Rocket Launcher
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 500 madeira, 500 ouro |
| Tempo de construção | 80 s |
| Consumo de comida | 2 |
| Pontos de vida | 400 |
| Armadura | 5 (frente 5, lados 5, retaguarda 5) |
| Ataque corpo a corpo | 20 a cada 6 s |
| Campo de visão | 16 (80 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

O lança-foguetes dispara foguetes que ignoram a armadura. Um [sapador](sapper.md) o constrói por 500 de madeira e 500 de ouro em 80 segundos, depois da pesquisa [Foguetes de guerra](../upgrades/rocketry.md). Tem 400 pontos de vida e armadura 5 e sai atrelado: é preciso desatrelá-lo para atirar, e desatrelado ele não anda.

## Habilidades <!-- #abilities -->

- **[Disparar foguete](../commands/fire-rocket.md):** de 25 m a 200 m de distância. Um foguete tira 150 pontos de vida e 250 de solidez de tudo num raio de 10 m do impacto, e 60 pontos de vida e 80 de solidez de tudo num raio de 30 m. A unidade ou construção atingida em cheio perde mais 150 e 250. Armadura, pesquisas e resistência a flechas não contam, e ele também atinge as suas unidades e as dos aliados.
- **Munição:** um foguete por barra de mana cheia; ela recarrega em cerca de 38 segundos, mais rápido perto de um [carroção de suprimentos](supply-wagon.md).
- **[Atrelar](../commands/limber.md)** (5 segundos) o prepara para andar com velocidade 3; **[Desatrelar](../commands/unlimber.md)** o monta de novo. Atrelado, ele não pode atirar.
- Montado, as flechas só lhe causam um quarto do dano.

## Forte contra <!-- #strong-against -->

- **Formações compactas:** um único foguete pode destroçar um bloco inteiro de homens.
- **Alvos muito blindados:** o [Arcanjo](michael.md), gigantes, elefantes e a [legião de mortos-vivos](undead-legion.md) levam o dano inteiro.
- **Construções:** 580 pontos de solidez da construção atingida.

## Fraco contra <!-- #weak-against -->

- **Cavalaria:** um [cavaleiro](knight.md) causa 24 por golpe, e, montado, o lança-foguetes não atira a menos de 25 m nem pode fugir.
- **Cadência lenta:** um foguete a cada 38 segundos.
- **Suas próprias tropas** perto do alvo.

## Treinado em / construído por <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Construído por:** [Sapador](sapper.md) (a máquina é montada no local como uma construção e depois sai rodando)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- [Foguetes de guerra](../upgrades/rocketry.md)
<!-- /gen:needs -->

## Leva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada: não libera nenhuma construção, unidade ou pesquisa.
<!-- /gen:leads -->

## Ordens <!-- #commands -->

<!-- gen:commands -->
- [Capturar](../commands/capture.md)
- [Interrogar](../commands/interrogate.md)
- [Atrelar](../commands/limber.md)
- [Não disparar](../commands/hold-fire.md)
- [Disparar à vontade](../commands/fire-at-will.md)
- [Disparar foguete](../commands/fire-rocket.md)
- [Parar](../commands/halt.md)
- [Repor munição](../commands/resupply.md)
- [Proteger a próxima unidade selecionada](../commands/guard.md)
- [Desatrelar](../commands/unlimber.md)
- [Fugir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Dicas <!-- #tips -->

- [Atrele-o](../commands/limber.md) para mover e [desatrele-o](../commands/unlimber.md) para atirar; planeje onde ele vai ficar.
- Dispare contra as formações inimigas antes que suas tropas cheguem perto, nunca no meio de um corpo a corpo.
- Proteja-o de perto: depois de montado, ele não tem como escapar.
