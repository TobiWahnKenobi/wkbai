---
title: Camponeses à noite e no inverno
order: 35
translation-of: 45610cde73b3
---

# Camponeses à noite e no inverno <!-- #peasants-at-night-and-in-winter -->

> **wkbai.** Tudo isto é do próprio wkbai. O jogo original não tem dia, noite nem estações. Só acontece quando a aba *Estações e tempo* da sala ativa esses recursos ([a aba do tempo](../ui/frontend/skirmish/weather.md)).

Dois botões decidem:

| Botão | Exige | Padrão na sala |
|---|---|---|
| **Camponeses dormem à noite** | dia e noite ligados | ligado |
| **Lavradores passam o inverno em casa** | estações ligadas | ligado |

## Noite <!-- #night -->

- **Ao anoitecer** (quando a luz do dia cai abaixo da metade), cada camponês vai a pé para o abrigo mais próximo do seu lado: uma casa, uma aldeia, o solar, uma torre de menagem, um castelo ou um palácio. Um alicerce não conta, nem uma construção com menos de 10% da solidez. As saídas se distribuem ao longo de meio minuto.
- **No caminho e lá dentro,** o camponês não pode ser selecionado nem receber ordens. No caminho, os inimigos ainda podem atacá-lo.
- **Quem constrói, repara ou apaga incêndios** e os camponeses a caminho de virar milicianos terminam primeiro o que estão fazendo e só depois entram.
- **Ao amanhecer,** eles saem e voltam ao trabalho que tinham: a mesma árvore, mina, fazenda ou loja, ou a mais próxima do mesmo tipo num raio de 40 m, se aquela não existir mais.
- **Nada de coleta à noite.** Um camponês dentro de casa não traz nada.
- **Na construção:** sob a barra de vida de cada abrigo seu com camponeses dentro, um emblema mostra uma lua (a noite) ou um floco de neve (o inverno) e quantos estão lá. Selecione a construção, e o painel diz, por exemplo, “4 camponeses dormindo aqui” ou “3 camponeses abrigados do inverno”. Eles continuam contando nas suas estatísticas.
- **O caminho é apressado.** A ida e a volta são aceleradas (até o dobro da velocidade) para levarem no máximo um vigésimo do dia.
- **Sem abrigo:** se o jogador não tem nenhum, o camponês para onde está até que um seja construído.
- **Abrigo perdido:** se a construção cair abaixo de 10% ou for destruída, o camponês sai e procura o próximo abrigo (ou vai trabalhar, se for dia).
- **Incêndio:** quando um abrigo pega fogo, quem dorme nele e quem está a caminho sai para apagar as chamas e depois repara a construção. Quando terminam, voltam para dentro se ainda for noite; senão, voltam ao trabalho. Ninguém entra num abrigo em chamas.
- **O alarme:** à noite ou no inverno, um soldado inimigo a menos de 30 m de um abrigo acorda os camponeses que dormem naquela construção, e só eles. Os que estão a caminho dela vão para outro abrigo ([acordados pelo inimigo](#woken-by-the-enemy)).
- **Povoado removido:** quando uma aldeia ou cidade é removida, os camponeses que dormem nela passam para outro povoado seu e caminham até o próximo abrigo, em vez de se perderem com ela.

## Acordados pelo inimigo <!-- #woken-by-the-enemy -->

Os camponeses acordados por um inimigo à porta fazem a primeira destas coisas que for possível:

1. **Apagam um incêndio** num dos seus abrigos num raio de 60 m.
2. **Reparam** um abrigo danificado num raio de 60 m, se houver ali pelo menos cinco dos seus camponeses para cada soldado inimigo.
3. **Fogem** para o abrigo seguro mais próximo e continuam dormindo lá. Um abrigo seguro não tem inimigos por perto nem está em chamas.
4. **Correm** do inimigo, se não houver abrigo seguro. Voltam para a cama quando ele vai embora.

**Eles não trabalham à noite.** Camponeses acordados à noite, por causa de um inimigo ou de um incêndio, recusam-se até o amanhecer a cultivar, cortar lenha, minerar, trabalhar numa loja ou erguer novas construções, mesmo que você mande. Você ainda pode movê-los, mandá-los apagar incêndios e fazer reparos e convocá-los para a milícia. Lavradores acordados no inverno recusam o trabalho da mesma forma.

## Inverno <!-- #winter -->

- **Lavradores** entram no primeiro anoitecer do inverno e saem no primeiro amanhecer da primavera. Os outros camponeses mantêm o dia normal.
- **O suprimento continua.** Um lavrador abrigado ainda conta para o seu suprimento de comida, reduzido no inverno como o de qualquer lavrador ([os campos no inverno](seasons-weather.md#fields-in-winter)).
- **Ofícios de inverno.** Cada lavrador abrigado acrescenta **0,2%** à madeira e ao ouro que seus camponeses entregam, no máximo **5%** (25 lavradores). A pedra também recebe o bônus, na forma de materiais. A comida, não. A barra superior mostra o valor, por exemplo “Ofícios +1,4%”.

## O que isso significa para você <!-- #what-it-means-for-you -->

- Sua renda para à noite. Colete de dia o que a noite não vai trazer e guarde comida para o inverno.
- Os campos e as minas de uma cidade adormecida ficam vazios: a noite é uma boa hora para saquear, para você e para os seus inimigos. Um ataque a uma casa ou aldeia não acorda o resto da cidade, por isso mantenha soldados perto dos abrigos mais afastados.
- A contagem de camponeses ociosos não inclui os que estão entrando, abrigados ou esperando.

![Camponeses voltando a pé para uma aldeia ao anoitecer](shot:mech-peasants-dusk)
