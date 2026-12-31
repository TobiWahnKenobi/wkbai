---
title: Bispo
order: 10
translation-of: 6d7cf7e31c67
---

# Bispo

<!-- gen:icon -->
![Bispo](game:interface/icons/characters/celestial_bishop.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Bishop
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 200 comida, 50 ouro |
| Consumo de comida | 5 |
| Pontos de vida | 100 |
| Armadura | 5 (frente 5, lados 3,75, retaguarda 0,5) |
| Ataque corpo a corpo | 20 a cada 2 s |
| Velocidade | 4 |
| Campo de visão | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

O bispo é o clérigo imperial mais graduado e vem da [catedral](../buildings/cathedral-stone.md). Ele invoca atos de Deus: visões, cegueira, peste, inverno, raio, a Ira dos Céus, terremoto e a estrela cadente Absinto. Tem 100 pontos de vida, armadura de 5 na frente, um golpe de 20 pontos e armadura contra flechas.

## Treinado em / construído por <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Treinado em:** [Catedral](../buildings/cathedral-stone.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Catedral](../buildings/cathedral-stone.md)
<!-- /gen:needs -->

## Leva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada: não libera nenhuma construção, unidade ou pesquisa.
<!-- /gen:leads -->

## Ordens <!-- #commands -->

<!-- gen:commands -->
- [Capturar](../commands/capture.md)
- [Visões](../commands/inflict-vision.md)
- [Infligir cegueira](../commands/inflict-blindness.md)
- [Espalhar a peste](../commands/inflict-plague.md)
- [Desencadear Fimbulvetr](../commands/inflict-fimblewinter.md)
- [Invocar raio](../commands/inflict-lightning.md)
- [Invocar a Ira dos Céus](../commands/inflict-firestorm.md)
- [Provocar terremoto](../commands/inflict-earthquake.md)
- [Invocar Absinto](../commands/inflict-wormwood.md)
- [Parar](../commands/halt.md)
- [Interrogar](../commands/interrogate.md)
- [Atacar (Attack)](../commands/attack.md)
- [Rezar](../commands/pray-at-church.md)
- [Rezar pela retidão](../commands/pray-for-righteousness.md)
- [Guarnecer](../commands/garrison.md)
- [Repor munição](../commands/resupply.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Proteger a próxima unidade selecionada](../commands/guard.md)
- [Fugir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Habilidades <!-- #abilities -->

**De onde vem o poder.** Os atos de Deus não gastam a mana do bispo, e sim a das suas catedrais (as catedrais dos aliados também contam); cada ato esvazia todas elas. Cada catedral guarda 100 no início, 400 com a [Cruzada](../upgrades/crusade.md), 1000 com a [Caça às bruxas](../upgrades/malleus-maleficarum.md) e 1200 quando você termina uma [estátua do Arcanjo](../buildings/michael-statue.md). Depois da Cruzada, cada catedral se enche sozinha, cerca de 0,7 por segundo. **[Rezar pela retidão](../commands/pray-for-righteousness.md)** em uma catedral acrescenta cerca de 0,5 por segundo por bispo, mesmo antes da Cruzada. Os atos de Deus alcançam 100 m (a cegueira, 200 m).

- **[Visões](../commands/inflict-vision.md):** 100. Mostra todas as unidades militares do dono do alvo.
- **[Infligir cegueira](../commands/inflict-blindness.md):** 400, depois da Cruzada. As unidades e construções a menos de 5 m do alvo não veem nada durante 45 s.
- **[Espalhar a peste](../commands/inflict-plague.md):** 300, depois da Cruzada. O alvo e até 13 unidades a menos de 20 m perdem 5–15 pontos de vida a cada 3 s, durante 30 s. Também pode atingir as suas próprias unidades.
- **[Desencadear Fimbulvetr](../commands/inflict-fimblewinter.md):** 300, depois da Caça às bruxas. Todas as unidades a menos de 30 m, de qualquer lado, ficam congeladas no lugar durante 60 s.
- **[Invocar raio](../commands/inflict-lightning.md):** 700, exige a estátua. A unidade atingida perde 400 pontos de vida; as unidades a menos de 12 m perdem até 480, mais quanto mais perto estiverem. Uma construção atingida pega fogo.
- **[Invocar a Ira dos Céus](../commands/inflict-firestorm.md):** 1000, depois da Caça às bruxas. Durante 16 s, todas as unidades a menos de 30 m perdem 8 pontos de vida a cada 2 s (64 no total), e as construções a menos de 20 m podem pegar fogo.
- **[Provocar terremoto](../commands/inflict-earthquake.md):** 900, depois da Caça às bruxas. Todas as unidades e construções a menos de 50 m perdem 30–120 pontos de vida e 200–420 de solidez.
- **[Invocar Absinto](../commands/inflict-wormwood.md):** 1000, exige a estátua. Uma estrela cadente cai perto do alvo: as construções a menos de 20 m são arrasadas, as unidades a menos de 10 m perdem cerca de 250 pontos de vida, e todas as unidades a menos de 30 m perdem uma parte aleatória dos pontos de vida, que pode chegar a todos eles.
- **[Rezar](../commands/pray-at-church.md):** em uma igreja; os camponeses que vão lá orar trazem mais de volta (devoção 3).
- **Malogro:** falham as maldições, os enredamentos e as possessões do inimigo lançados contra unidades a menos de 50 m dele.

> **wkbai.** O raio só arranha uma construção (6% da solidez), mas ainda a incendeia; no jogo original, ele tirava 350 fixos.

## Forte contra <!-- #strong-against -->

- **Exércitos aglomerados e cidades.** O terremoto, Absinto, a peste e a Ira dos Céus atingem tudo em um círculo amplo, sem que a armadura conte.
- **Arqueiros**: com a armadura contra flechas e a armadura frontal de 5, uma flecha não lhe faz nada de frente. O jogo o considera forte contra arqueiros e máquinas de cerco.

## Fraco contra <!-- #weak-against -->

Os valores de dano abaixo são por golpe ou por disparo, antes dos bônus de pesquisa, experiência, altura e formação: o ataque menos a armadura do lado atingido (veja [Combate](../mechanics/combat.md)).

- **Cavalaria e mosqueteiros.** Um cavaleiro causa 24 por golpe, uma bala 15; ele tem 100 pontos de vida.
- **Tempo.** Os grandes atos exigem pesquisa, uma estátua e muita oração.
- **Combates embolados**: a peste, o Fimbulvetr, o raio, o terremoto e Absinto também ferem as suas próprias unidades na área.

## Dicas <!-- #tips -->

- Mantenha um ou dois bispos rezando em uma catedral a partida inteira; é isso que enche a reserva.
- Ataque antes do encontro dos exércitos, enquanto só o inimigo está na área.
- Mantenha os bispos bem atrás da linha: 100 pontos de vida não duram muito.
