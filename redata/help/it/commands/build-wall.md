---
title: Costruire un muro
order: 10
translation-of: b79ccfaf240a
---

# Costruire un muro

<!-- gen:icon -->
![Costruire un muro](game:interface/icons/sic_build_civic.tga)
<!-- /gen:icon -->

## Ruolo <!-- #role -->

Mette contadini o zappatori al lavoro sulle tue mura incompiute. Con il pulsante cercano il pezzo di muro o la porta in costruzione più vicini e proseguono di pezzo in pezzo finché nei dintorni non ne resta nessuno. (Il tracciato del muro si disegna invece con il pulsante di costruzione del muro stesso, per esempio [Palizzata](../buildings/stockade.md).)

## Funzionamento <!-- #how-it-works -->

- **Bersaglio:** il pezzo di muro, l'angolo o la porta incompiuti più vicini entro 50 m con meno di due costruttori. Dopo ogni pezzo controllano di nuovo, quindi possono passare prima a un pezzo più vicino.
- **Velocità:** ogni costruttore aggiunge una quota fissa al secondo. Un costruttore finisce un pezzo di [palizzata](../buildings/stockade.md) o di [staccionata](../buildings/palings.md) in 5 s, di [mura fortificate](../buildings/unaligned-wall.md) o di [mura merlate](../buildings/technological-wall.md) in 10 s, di [bastioni](../buildings/celestial-wall.md) in 15 s, e qualsiasi porta in 20 s. In due ci mettono la metà.
- **Limiti:** al massimo due costruttori per pezzo; gli altri scelgono il pezzo successivo.
- **Costo:** nient'altro; il muro si paga quando lo collochi.
- **Fine:** quando entro 50 m non resta nessun pezzo incompiuto, l'ordine finisce e i lavoratori restano inattivi.

## Disponibile in <!-- #offered-by -->

<!-- gen:trained -->
- **Disponibile in:** [Contadino](../units/peasant.md), [Zappatore](../units/sapper.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- Niente: è disponibile ogni volta che lo è l'unità o l'edificio.
<!-- /gen:needs -->

