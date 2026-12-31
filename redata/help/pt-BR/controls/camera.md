---
title: Câmera
order: 20
translation-of: 4ba5dce521a4
---

# Câmera <!-- #camera -->

## Rolagem <!-- #scrolling -->

- **Setas** ou **W A S D:** movem a câmera para a frente, para trás, para a esquerda e para a direita, rente ao solo, conforme a direção em que ela olha.
- **Shift** pressionado: três vezes mais rápido (opção [Mais rápido com Shift](help:option/shiftScrollFactor)).
- **A borda da janela:** com [Mover a câmera na borda da janela](help:option/edgeScroll) ligado, levar o mouse até a borda também move a câmera.
- A **Velocidade de movimento** ([opção](help:option/scrollSpeed)) define a velocidade das duas formas.

## Girar <!-- #turning -->

Segure o **botão do meio do mouse** (ou **0 (teclado numérico)**) e mova o mouse:

- para a esquerda e para a direita, a câmera gira;
- para cima e para baixo, ela se inclina, de totalmente para baixo a totalmente para cima (não com a câmera fixa).

A velocidade é a **Velocidade de rotação da câmera** ([opção](help:option/cameraRotationSpeed)).

## Altura e zoom <!-- #height-and-zoom -->

- **Roda do mouse:** sobe e desce, 2 metros por passo.
- **Shift** pressionado ao girar a roda: três vezes mais por passo (o mesmo [Mais rápido com Shift](help:option/shiftScrollFactor) da rolagem).
- A **Velocidade do zoom (roda do mouse)** ([opção](help:option/wheelSpeed)) define quanto vale um passo, com ou sem Shift.
- **Botão lateral pressionado** e o mouse movido para cima ou para baixo: a câmera sobe e desce suavemente.

## A câmera fixa <!-- #the-fixed-camera -->

Com a **Câmera fixa** ligada ([opção](help:option/fixedCamera), desligada no início), a câmera se comporta como a vista padrão do original:

- a roda controla o **zoom** (em passos maiores com Shift e com a opção de velocidade dela) entre perto (12 m acima do solo, olhando 35° para baixo) e longe (110 m, 62° para baixo);
- ela mantém a altura sobre colinas e vales ao se mover, ajustando-se suavemente;
- o botão do meio só a gira, nunca a inclina.

Sem ela, a câmera é livre: qualquer altura, qualquer ângulo.

## Saltos <!-- #jumping -->

| Tecla ou clique | A câmera vai até |
|---|---|
| **Espaço** | A seleção. Pressione de novo para ir à próxima unidade selecionada (uma formação conta como uma parada, no centro dela). |
| **Clique no minimapa** | Esse ponto (deslizando, ou na hora com [Encaixe da câmera](help:option/cameraSnapping)) |
| Uma **tecla de grupo duas vezes** (1 ... 0 em até 0,4 s) | O meio desse grupo |
| Uma [tecla de seleção](selection.md#selection-keys) (V, I, B, ...) | A unidade ou construção escolhida |
| **Home** | O lugar do último aviso; de novo, o anterior (até quatro) |
| Um item da **linha do tempo** (F7), do **registro da gravação** ou da barra da gravação | O lugar desse evento |

Cada salto mantém a altura e o ângulo da câmera e a move para que o lugar fique no meio da vista.

## Limites <!-- #limits -->

- A câmera fica sempre sobre o mapa jogável.
- Ela nunca desce a menos de **3 m** do solo sob ela ([Altura mínima acima do solo](help:option/minHeight)) nem sobe a mais de **1000 m** ([Altura máxima da câmera](help:option/maxHeight)).
- Até onde você enxerga é definido nas opções gráficas (distância de visão).
