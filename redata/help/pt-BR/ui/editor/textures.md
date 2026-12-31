---
title: Texturas
order: 20
translation-of: 432ee4d9daa5
---

# Texturas <!-- #textures -->

O modo **Texturas** pinta as imagens do solo. O mapa é uma grade de quadrados com 5 m de lado, e cada quadrado mostra uma textura: grama, terra, rocha, areia, neve, leito de rio ou uma transição entre duas delas.

Escolha um grupo e uma textura, segure o botão esquerdo do mouse sobre o solo e mova o mouse. Todo quadrado cujo centro está dentro do pincel recebe a textura.

## Grupo <!-- #group -->

As texturas do mapa vêm em grupos, listados pelo nome.

- **Materiais:** um só tipo de solo, como `GRASS1`, `SAND1`, `SNOW3` ou `MOUNTAIN1`.
- **Transições:** o encontro de dois materiais, como `CLIFF1-SAND1` ou `GRASS1-SNOW4`. Pinte-as ao longo da divisa entre dois materiais, para que um passe suavemente ao outro em vez de se encontrarem em uma borda dura e quadrada.

Os grupos são os do conjunto de texturas que o mapa usa, então podem variar de um mapa para outro.

## A lista de texturas <!-- #the-texture-list -->

As texturas do grupo escolhido, cada uma com o seu número, o arquivo de imagem e, entre parênteses, o lugar que ocupa nessa imagem. Clique em uma para pintar com ela. As texturas de um material são variações do mesmo solo; misturá-las disfarça as repetições.

## Raio (m) <!-- #radius-m -->

O tamanho do pincel: de 2,5 a 60 metros. Com 2,5 m, ele pinta um só quadrado.

## Giro aleatório <!-- #random-turn -->

Dá a cada quadrado o seu próprio giro de um quarto de volta. Assim, um campo com uma só textura parece menos um padrão. Pintar de novo sobre os mesmos quadrados mantém os giros.

## Rotação <!-- #turn -->

Com **Giro aleatório** desligado: quantos quartos de volta cada quadrado pintado recebe, de 0 a 3 (“1 x 90” é um quarto de volta). Gire os quadrados de transição até que as bordas combinem com as dos vizinhos.

## Inverter x e Inverter z <!-- #flip-x-and-flip-z -->

Espelham os quadrados pintados da esquerda para a direita (**Inverter x**) ou de cima para baixo (**Inverter z**). Junto com os giros, permitem todas as posições possíveis de um quadrado de transição.

## O solo decide quem pode passar <!-- #the-ground-decides-who-can-walk-there -->

Cada grupo de texturas pertence a um tipo de terreno, e o tipo de terreno decide quem pode ficar nele. As unidades terrestres não podem ficar em solo dos tipos **Coastline** (costa), **Desert Mountain** (montanha desértica), **Desert Rock** (rocha desértica), **Grass 'n' Water** (grama e água), **Mountains** (montanhas), **River Bed** (leito de rio) ou **Water** (água). Pintar, portanto, também é projetar o nível:

- uma faixa de solo de montanha é uma barreira que nenhum exército atravessa;
- uma abertura nela é uma passagem, por onde um exército tem que ir.

Depois de pintar, use [Verificar](saving.md#check): ele avisa se não dá para chegar por terra a algum jogador.

O solo também importa para as fazendas: uma fazenda é fértil, comum ou árida conforme o solo em que é construída ([recursos](../../mechanics/resources.md#farms-and-the-ground)).

> wkbai: o editor pinta o que você escolhe. Ele não confere se os quadrados vizinhos combinam, então olhe as divisas de perto.
