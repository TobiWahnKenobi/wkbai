---
title: Antisserrilhado
order: 80
translation-of: 1a9266bccc36
---

# Antisserrilhado <!-- #anti-aliasing -->

Bordas suaves, renderização em resolução menor com ampliação para ganhar velocidade, nitidez e a definição das texturas vistas de um ângulo baixo.

![Gráficos > Antisserrilhado](shot:options-quality)

## Antisserrilhado <!-- #anti-aliasing -->

Como as bordas serrilhadas são suavizadas:

- **Desligado:** nenhuma suavização; as bordas e as linhas finas cintilam quando a câmera se move.
- **FXAA** (o padrão): uma passada rápida que suaviza as bordas na imagem pronta.
- **TAA:** a câmera se desloca uma fração de pixel a cada quadro, e os quadros são misturados; bordas mais suaves e sem cintilação, com um pouco menos de definição (a Nitidez compensa).
- **AMD FSR 3.1:** o antisserrilhado temporal da AMD em resolução total, que também acompanha o movimento das coisas: as bordas mais limpas e o menor rastro.

Fica cinza enquanto o Upscaling está ligado com o upscaler FSR 3.1 ou FSR 4, que já suaviza as bordas. **Custo:** FXAA e TAA, quase nada; FSR 3.1 em resolução total, cerca de 0,5 ms.

## Upscaling (AMD FSR) <!-- #upscaling-amd-fsr -->

Desenha a cena 3D em uma resolução menor e a amplia até o tamanho da janela, o que deixa cada quadro mais rápido. A interface continua nítida, na resolução da própria janela.

- **Desligado** (o padrão): a resolução da janela.
- **Ultraqualidade:** 77% da largura e da altura.
- **Qualidade:** 67%.
- **Equilibrado:** 59%.
- **Desempenho:** 50%.

**Custo:** ao contrário, ele poupa tempo. Em uma medição, o FSR 3.1 em Qualidade levou 2,2 ms por quadro, contra 2,6 ms com TAA em resolução total; em Desempenho, 2,1 ms. O ganho é maior em uma placa de vídeo lenta ou em uma janela grande.

## Upscaler <!-- #upscaler -->

Com o Upscaling ligado: qual AMD FSR faz a ampliação.

- **FSR 1:** amplia a imagem pronta, já com antisserrilhado; rápido, com um pouco menos de definição.
- **FSR 3.1** (o padrão): suaviza as bordas e amplia ao mesmo tempo, aproveitando os quadros anteriores; mais nítido e estável. Toma o lugar da configuração Antisserrilhado.
- **FSR 4.1** (aparece com a versão, como *FSR 4.1.2*): o upscaler da AMD que aprendeu com imagens; os detalhes mais finos e as bordas mais estáveis, também em movimento. Só aparece na lista depois que você [adiciona os arquivos do FSR 4 da AMD](#amd-fsr-4) e se a sua placa de vídeo for compatível. Como o FSR 3.1, toma o lugar da configuração Antisserrilhado.

**Custo** do upscaler em si, medido em uma Radeon RX 6900 XT ampliando de 1280 × 720 para 1920 × 1080 (Qualidade): FSR 3.1, cerca de 0,5 ms por quadro; FSR 4.1, cerca de 1,9 ms com o Direct3D 12 e cerca de 5 ms com o Vulkan.

## AMD FSR 4 <!-- #amd-fsr-4 -->

O FSR 4 só funciona com os arquivos assinados pela própria AMD, que os licencia de forma diferente do wkbai; por isso, o wkbai não pode incluí-los. Você mesmo os adiciona:

1. Baixe o FSR SDK da AMD, versão 2.4.0 ou posterior, na [página de versões dele](https://github.com/GPUOpen-LibrariesAndSDKs/FidelityFX-SDK/releases).
2. Da pasta `Kits\FidelityFX\signedbin` dele, copie estes quatro arquivos para `plugins\fsr4` na pasta do wkbai, ao lado de `wkbai_fsr4.dll`:
   - `amd_fidelityfx_loader_dx12.dll` e `amd_fidelityfx_upscaler_dx12.dll` (para o Direct3D 12)
   - `amd_fidelityfx_loader_vk.dll` e `amd_fidelityfx_upscaler_vk.dll` (para o [Vulkan](../system.md#renderer))
3. Inicie o wkbai, escolha um nível de **Upscaling** e selecione **FSR 4.1** como **Upscaler**.

**O que ele exige:**

- **Radeon RX 9000** (RDNA 4): roda o modelo completo da AMD.
- **Radeon RX 7000** (RDNA 3): um modelo mais leve do mesmo upscaler.
- **Radeon RX 6000** (RDNA 2): o mesmo modelo mais leve, mas só com o **AMD Software: Adrenalin Edition 26.10.1** (outubro de 2026) ou posterior.
- O **Vulkan** e os processadores Ryzen com vídeo Radeon também precisam do Adrenalin 26.10.1 ou posterior.
- Windows 10 ou 11.

Em qualquer outra placa de vídeo, os arquivos da AMD só oferecem o FSR 3.1; nesse caso, o FSR 4.1 não aparece e continua valendo o FSR 3.1 do próprio wkbai.

**Se o FSR 4.1 não aparecer:** falta um arquivo ou ele não é assinado pela AMD, o driver é antigo demais ou a placa não é compatível. O wkbai então mantém o FSR 3.1 e, se o FSR 4 parar de funcionar durante uma partida, passa sozinho para o FSR 3.1. Para saber o motivo, inicie o `wkbai.exe` pelo prompt de comando: a saída dele diz o que o plugin do FSR 4 encontrou.

## Nitidez <!-- #sharpening -->

Com o Upscaling ligado, ou o Antisserrilhado em TAA ou FSR 3.1: quanta nitidez a imagem recebe no final, 0 (suave) a 1 (máxima). Padrão 0,8.

## Filtragem anisotrópica <!-- #anisotropic-filtering -->

Mantém nítidas as texturas do solo, da água e dos modelos vistas de um ângulo baixo, como no solo ao longe: **Desligado**, **2x**, **4x**, **8x** ou **16x** (o padrão). Vale depois de reiniciar (ou no próximo mapa). **Custo:** muito pequeno nas placas de vídeo atuais.

> wkbai: o original não tem antisserrilhado nem upscaling; estes são próprios do wkbai. O AMD FidelityFX Super Resolution (FSR) é uma técnica da AMD; o FSR 1 e o 3.1 são usados sob a licença de código aberto deles. O plugin do FSR 4 é código próprio do wkbai sob a licença MIT; os arquivos do FSR 4 são da AMD e não fazem parte do wkbai.
