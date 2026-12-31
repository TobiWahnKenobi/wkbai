---
title: Correnteza dos rios e natação
order: 105
translation-of: 2836684c9c3f
---

# Correnteza dos rios e natação <!-- #river-currents-and-swimming -->

> **wkbai.** A correnteza dos rios é do próprio wkbai; no original, a água só detém as unidades ou as deixa atravessar a pé. Ela vem com as estações: o botão **Correnteza dos rios** da [aba Estações e tempo](../ui/frontend/skirmish/weather.md#river-currents) da sala (ligado no início) aparece quando Estações e tempo está ligado. Quem decide é o anfitrião, e o jogo calcula a correnteza igual para todos os jogadores, sejam quais forem as configurações gráficas deles.

A água em movimento empurra as unidades que estão nela. Onde é funda ou rápida, ela as fere, e elas nadam até a margem. A correnteza é a que você vê: os rios correm pelo leito, mais rápido na chuva e nas enchentes. Água congelada não tem correnteza.

## A profundidade da água <!-- #how-deep-the-water-is -->

- **Rasa:** até 0,75 m. As unidades seguem andando por ela; só água rápida as empurra.
- **Normal:** 0,75 a 1,5 m, o máximo em que as unidades terrestres podem entrar.
- **Enchente:** toda a água, e também a terra alagada, enquanto os rios estão 0,3 m ou mais acima do normal ([enchentes](seasons-weather.md#floods)).

## A velocidade da água <!-- #how-fast-the-water-flows -->

- **Lenta:** a maior parte da água atravessável com tempo bom.
- **Normal:** a mesma água com chuva e chuva forte, que a aceleram, mais quanto mais ela sobe.
- **Rápida:** os trechos mais rápidos de um rio na chuva e nas enchentes.

O autor de um mapa também pode definir a velocidade de um rio (veja [a velocidade dos cursos de água](../ui/editor/water.md#waterway-speeds)); o tempo a aumenta da mesma forma.

## Efeito <!-- #what-it-does -->

Uma vez por segundo, cada unidade em água corrente é empurrada na direção da correnteza e pode perder parte dos pontos de vida:

| Água | Lenta | Normal | Rápida |
|---|---|---|---|
| Rasa | nada | nada | empurrada 0,4 m por segundo |
| Normal | empurrada 0,5 m/s | empurrada 1 m/s, 0,5% por segundo | empurrada 1,8 m/s, 1,5% por segundo |
| Enchente | empurrada 0,6 m/s, 3% por segundo | empurrada 1,2 m/s, 3% por segundo | empurrada 2 m/s, 3% por segundo |

- 0,5% por segundo mata uma unidade em cerca de 3 minutos; 1,5%, em cerca de um minuto; 3%, em cerca de 30 segundos. Os mortos-vivos perdem o dobro.
- Terra alagada funda o bastante para afogar unidades continua a afogá-las como antes ([enchentes](seasons-weather.md#floods)); a correnteza não acrescenta nada a isso.

## Natação <!-- #swimming -->

- **As unidades saem a nado.** Uma unidade levada pela água nada com metade da velocidade, somada à correnteza: segue na direção em que ia ou, se não tinha ordem, vai para a margem mais próxima. Em terra firme, retoma o que fazia.
- **Em água rasa,** as unidades não são derrubadas; seguem andando.
- **Formações, barcos e construções** não são arrastados. Mesmo assim, os membros de uma formação se ferem.
- **Quem nada aparece na superfície da água** com movimentos de natação: o corpo inclinado para a frente com a cabeça erguida, as pernas batendo e os braços puxando. Unidades de túnica se inclinam menos; as montadas nadam na horizontal, com as pernas do cavalo remando; a horda balbuciante afunda até as cabeças. O wkbai cria esses movimentos a partir do andar de cada unidade (o batedor tem os seus nos arquivos do jogo, e os de um mod ou modelo HD são usados quando existem).

## Quem se comporta de outro modo <!-- #who-fares-differently -->

- **Máquinas de guerra** (aríetes, bombardas, trabucos, manganelas, torres de cerco, carroças, a Serpe da Morte e semelhantes) não sabem nadar. Onde a água é funda ou alta o bastante para arrastá-las, elas afundam, perdem 15% por segundo e, enquanto submergem, são levadas a um terço da correnteza. Em água rasa, só são arrastadas um pouco.
- **Criaturas enormes** (o beemote, os elementais grandes, o demônio-aranha) são levadas pela correnteza, mas não conseguem sair a nado e se ferem como qualquer um.
- **O Arcanjo e Abadom** andam ilesos pelo leito do rio: a água não os arrasta nem os fere. Eles também não se afogam mais em enchentes nem caem pelo gelo que derrete, com a correnteza ligada ou não.

## Os caminhos e a IA <!-- #paths-and-the-ai -->

- **Os caminhos** contornam a água perigosa quando podem: a rota de uma unidade terrestre evita a água que a arrastaria ou feriria, mais quanto mais perigosa ela é. Um rio congelado não tem correnteza, por isso os caminhos passam direto sobre o gelo.
- **Os generais da IA** tiram suas unidades da água que as fere, e as máquinas de guerra da água que as arrastaria, e as levam para a terra seca mais próxima.

## Configurações <!-- #settings -->

- **Correnteza dos rios** (sala): se ela estiver desligada, ou sem as estações, nada disso acontece.
- **Movimentos de natação:** com `"madeSwimAnimations": false` em `wkconfig.json` ([configurações sem menu](../options/config-file.md#madeswimanimations)), o wkbai não cria os movimentos; quem nada usa então a animação de andar, mais lenta.
