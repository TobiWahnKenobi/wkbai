---
title: Boneco de treino
order: 10
translation-of: d9a2412df57e
---

# Boneco de treino

<!-- gen:icon -->
![Boneco de treino](game:interface/icons/buildings/TrainingDummy.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Training Dummy
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 50 madeira |
| Tempo de construção | 20 s |
| Solidez (estado da construção) | 50 |
| Custo de reparo | 50 madeira |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

O boneco de treino permite que os soldados pratiquem sem lutar: as unidades enviadas a ele com a ordem [Treinar](../commands/train.md) o golpeiam e aos poucos ganham [experiência](../mechanics/experience.md). Exige um quartel e custa só 50 de madeira.

## Efeito <!-- #what-it-does -->

- **Quatro por vez.** Um boneco tem quatro lugares, dois na frente e dois atrás. Uma quinta unidade enviada a ele segue para o boneco mais próximo com lugar livre a até 350 m, seu ou de um aliado; se não houver nenhum, ela espera perto daquele em que você clicou.
- **Quanto.** Cada golpe rende 0,0025 de experiência. O treino termina na **metade** do máximo da unidade: 0,375 para as tropas simples do começo (150 golpes), 0,5 para a maioria das outras (200 golpes). A unidade então para sozinha e avisa que concluiu o treino.
- **Quem.** A maioria dos soldados, a pé e a cavalo: arqueiros, lanceiros, homens de armas, cavaleiros, outras tropas montadas, mosqueteiros, batedores, mercenários, as tropas pagãs. Camponeses, milícia, religiosos e máquinas de cerco não podem treinar.
- **O botão “Treinar”** aparece nos seus soldados assim que você tem um boneco. Uma formação enviada para treinar se desfaz, e seus membros treinam um a um.
- **Direto para o treino.** Coloque o ponto de encontro de uma construção em um boneco: os novos recrutas começam a treinar assim que saem.
- **Quanto vale.** A experiência soma a sua parte a cada golpe corpo a corpo (com 0,5, metade a mais) e faz os disparos caírem mais perto do alvo ([experiência](../mechanics/experience.md#what-it-does)).

## Defesa <!-- #defence -->

- **Solidez:** 50.
- **O que causa dano:** os soldados mal deixam um arranhão (0,1 por golpe). Quem faz o serviço são as máquinas de cerco, os sapadores e o fogo ([cerco](../mechanics/siege.md#structural-damage)).
- **Fogo:** cada flecha incendiária que acerta tem 15% de chance de provocar um incêndio. Se ninguém fizer nada, o fogo cresce até consumir a construção e pode saltar para outras a até 25 m. Mande camponeses [apagar o fogo](../commands/extinguish.md).
- **Reparo:** os camponeses fazem o [reparo](../commands/repair.md), e o custo é pago aos poucos, durante o trabalho ([solidez e reparo](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construído por <!-- #built-by -->

<!-- gen:trained -->
- **Construído por:** [Camponês](../units/peasant.md), [Sapador](../units/sapper.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Quartel](barracks-stone.md)
<!-- /gen:needs -->

## Leva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada de novo: não treina unidades nem oferece pesquisas.
<!-- /gen:leads -->

## Ordens <!-- #commands -->

<!-- gen:commands -->
- Nenhuma própria.
<!-- /gen:commands -->

## Dicas <!-- #tips -->

- Construa dois ou três ao lado do quartel e coloque o ponto de encontro do quartel em um deles.
- Treine também a cavalaria: cavaleiros e outras tropas montadas ganham tanto quanto os soldados a pé.
- O boneco só leva a unidade até a metade; o resto da experiência precisa vir das batalhas.
- O boneco de um aliado também serve para as suas tropas.
