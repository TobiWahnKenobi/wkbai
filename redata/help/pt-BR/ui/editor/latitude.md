---
title: Sol e latitude
order: 85
translation-of: a8c1599f2a59
---

# Sol e latitude <!-- #sun-and-latitude -->

A seção **Sol e latitude** define a que distância do equador, ao norte ou ao sul, fica o seu mapa. Ela aparece em todos os modos do [editor de mapas](index.md), acima do nome do mapa.

A latitude determina o caminho do sol e a duração do dia conforme a estação, nas partidas com [dia e noite](../../mechanics/day-night.md) ou com [as estações](../../mechanics/seasons-weather.md). Quanto mais longe do equador, mais baixo o sol e mais longos os dias de verão e as noites de inverno. Ela também define a altura do polo no céu noturno e o [clima](climate.md) calculado para o mapa.

## A latitude <!-- #the-latitude -->

- **Latitude:** o controle deslizante, de 75° S a 75° N.
- **Grã-Bretanha:** define 53° N. Um mapa sem latitude própria abre com a da Grã-Bretanha; um mapa original abre com a latitude dele na tabela do wkbai ([os mapas originais](../../mechanics/climate.md#the-original-maps)).
- **Como…:** uma lista de lugares para servir de ponto de partida: o Equador, o Saara, Roma, a Europa Central, Londres, Edimburgo, Oslo e o Círculo Polar Ártico.

Ao sul do equador, o verão do jogo continua sendo a estação dos dias longos; nesse caso, o sol do meio-dia fica ao norte.

## Os três dias <!-- #the-three-days -->

Uma imagem mostra a altura do sol ao longo de 24 horas no auge do verão, no equinócio e no auge do inverno, em relação ao horizonte. Abaixo dela, para cada um desses dias:

- **a duração do dia,** ou **sol da meia-noite** quando o sol não se põe, ou **noite polar** quando ele não nasce;
- **a altura do sol ao meio-dia.**

A última linha converte as horas para o relógio do jogo: quantos minutos de luz um dia de jogo tem no auge do verão e no auge do inverno.

| Latitude | Dia no auge do verão | Dia no auge do inverno | Sol ao meio-dia no auge do verão |
|---|---|---|---|
| 0° (o equador) | 12 h | 12 h | 67° |
| 47° N (Europa Central) | 15,7 h | 8,3 h | 66° |
| 53° N (Grã-Bretanha) | 16,7 h | 7,3 h | 60° |
| 70° N | sol da meia-noite | noite polar | 43° |

Com um dia de jogo de 20 minutos a 53° N, isso dá cerca de 14 minutos de luz no auge do verão e 6 no auge do inverno.

## Ver o dia aqui <!-- #preview-the-day-here -->

**Ver o dia aqui** liga o dia e a noite e as estações, com tempo limpo, para que você veja o sol no seu mapa. Com a opção vêm dois controles:

- **Estação:** primavera, verão (auge do verão), outono ou inverno (auge do inverno).
- **Hora:** a hora do dia, de 0 a 24 h.

O relógio continua a partir da hora que você definiu. Desmarque a caixa e as configurações anteriores voltam; o mapa é salvo sem a prévia.

## Como salvar <!-- #saving -->

[Salvar](saving.md#save-map) grava a latitude no `map.json` do mapa, como `environment.latitude` ([o formato de mapa do wkbai](map-format.md)). Ela vale em toda partida iniciada nesse mapa.

> wkbai: o sol do jogo original sempre se move como a 47° N. O wkbai dá latitudes próprias aos mapas originais (de 35° a 62° N); os seus mapas sem latitude ficam com 47° N. A opção [Latitude](../frontend/skirmish/weather.md#latitude) da sala pode definir outra para uma partida.
