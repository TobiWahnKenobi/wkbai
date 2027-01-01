---
title: Torre de cerco
order: 10
translation-of: cb16bbfa7590
---

# Torre de cerco

<!-- gen:icon -->
![Torre de cerco](game:interface/icons/characters/unaligned_Seige_tower.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Siege Tower
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 200 madeira |
| Tempo de construção | 30 s |
| Consumo de comida | 1 |
| Pontos de vida | 600 |
| Armadura | 5 (frente 15, lados 15, retaguarda 15) |
| Ataque corpo a corpo | 5 a cada 2 s |
| Velocidade | 3,5 |
| Campo de visão | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

A torre de cerco leva soldados a pé por cima de um muro. Um [sapador](sapper.md) a constrói em 30 segundos. Tem 600 pontos de vida, armadura 15 por todos os lados enquanto está fechada e só leva um quarto do dano das flechas.

## Habilidades <!-- #abilities -->

- **[Encostar a torre de cerco no muro](../commands/siege-tower-dock-with-wall.md):** clique num trecho de paliçada ou de muro de pedra. A torre vai até ele, abre-se e fica de frente para o muro. Se outra torre já usa esse trecho, ela escolhe o trecho livre mais próximo num raio de 25 m.
- **Enquanto está aberta**, ela não anda, e a armadura cai para 5 por todos os lados.
- **[Subir pela torre de cerco](../commands/scale-siege-tower.md):** seus soldados a pé sobem um a um pela torre aberta e descem cerca de 10 m adiante, do outro lado do muro. Arqueiros, caçadoras, mosqueteiros, lanceiros, homens de armas, guerreiras, mercenários, bárbaros, sapadores e também batedores podem subir; cavaleiros, não. Só as tropas do dono da torre podem usá-la.
- **[Fechar torre de cerco](../commands/close-siege-tower.md)** a fecha para que possa andar de novo.

## Forte contra <!-- #strong-against -->

- **Muros:** ela faz as tropas passarem por um muro sem derrubá-lo.

## Fraco contra <!-- #weak-against -->

- **Qualquer ataque enquanto está aberta** (armadura 5).
- **Máquinas de cerco pesadas:** pedras de trabuco, foguetes e minas.
- Não tem um ataque digno do nome (5 por golpe).

## Treinado em / construído por <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Construído por:** [Sapador](sapper.md) (a máquina é montada no local como uma construção e depois sai rodando)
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
- [Capturar](../commands/capture.md)
- [Parar](../commands/halt.md)
- [Encostar a torre de cerco no muro](../commands/siege-tower-dock-with-wall.md)
- [Interrogar](../commands/interrogate.md)
- [Atacar (Attack)](../commands/attack.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Repor munição](../commands/resupply.md)
- [Fugir](../commands/run-away.md)
- [Mover](../commands/move.md)
- [Fechar torre de cerco](../commands/close-siege-tower.md)
<!-- /gen:commands -->

## Dicas <!-- #tips -->

- Limpe os defensores do muro com tropas de tiro antes de mandar homens para o outro lado.
- Mande os homens subirem em fila contínua e reúna-os do outro lado do muro antes de lutarem.
- Use [Fechar torre de cerco](../commands/close-siege-tower.md) assim que as tropas passarem, para que ela recupere a armadura.
