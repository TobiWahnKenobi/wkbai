---
title: Acerca de wkbai
order: 950
translation-of: ae0a4af35fb5
---

# Acerca de wkbai <!-- #about-wkbai -->

wkbai es un motor nuevo para el juego de estrategia en tiempo real *Warrior Kings: Battles* (2003). Es un proyecto independiente de aficionados, hecho con ayuda de la IA y estudiando cómo funciona el juego original.

## Sin afiliación <!-- #not-affiliated -->

wkbai no está afiliado de ningún modo a Black Cactus Games, ni a los creadores, editores o propietarios de los derechos de *Warrior Kings* y *Warrior Kings: Battles*, ni cuenta con su respaldo ni tiene relación con ellos. Tampoco la tiene con wkbre2 ni con su autor, AdrienTD. *Warrior Kings* es una marca de sus propietarios.

wkbai no contiene ninguna parte del juego: ni código de programa, ni mapas, modelos, texturas, sonidos o textos. Necesitas tu propia copia de *Warrior Kings: Battles*, que wkbai lee ([instalar wkbai](install.md)). Las capturas de pantalla de la ayuda se toman en tu propio equipo a partir de tu copia, y nunca se distribuyen.

## La licencia <!-- #the-licence -->

wkbai es software libre bajo la **Licencia Pública General de GNU, versión 3** (GPL-3). El texto completo está en el archivo `LICENSE`, junto a `wkbai.exe`. En resumen:

- Puedes usar wkbai para cualquier fin y dar copias a quien quieras.
- Puedes modificarlo. Si distribuyes una versión modificada, debe estar bajo la misma licencia e ir con su código fuente.
- wkbai no ofrece ninguna garantía.

## El código fuente <!-- #the-source-code -->

El archivo `SOURCE.txt`, junto a `wkbai.exe`, indica la versión exacta del código fuente con la que se hizo tu copia y dónde conseguirlo sin coste.

wkbai es una versión modificada de **wkbre2**, el motor de código abierto de AdrienTD para *Warrior Kings* y *Warrior Kings: Battles*, también bajo la GPL-3. Todo el mérito de wkbre2 corresponde a AdrienTD y sus colaboradores.

## El trabajo de otros <!-- #other-peoples-work -->

wkbai se apoya en otros programas libres, cada uno con su propia licencia, todas compatibles con la GPL-3. `THIRD-PARTY-NOTICES.md` los enumera con sus versiones, y la carpeta `licenses` contiene los textos completos de sus licencias. Entre ellos:

| Componente | Qué hace en wkbai | Licencia |
|---|---|---|
| Diligent Engine | dibuja el juego con Direct3D 12 y Vulkan | Apache-2.0 |
| SDL | la ventana, el teclado y el ratón | Zlib |
| OpenAL Soft | el sonido 3D | LGPL-2.0 o posterior |
| mpg123 | reproduce la música | LGPL-2.1 |
| Lua | los scripts de los menús y la interfaz, las IA en Lua | MIT |
| Dear ImGui | dibuja las formas y los textos de los menús y las ventanas, y las herramientas de desarrollo | MIT |
| AMD FidelityFX | escalado FSR y suavizado de bordes | MIT |
| AMD FSR API headers | permiten que el complemento FSR 4 de wkbai se comunique con los archivos de AMD | MIT |
| ENet | el juego en red | MIT |
| MD4C, lunasvg | las páginas y los esquemas de esta ayuda | MIT |

Las dos bibliotecas LGPL son archivos DLL aparte, así que pueden sustituirse por otras compilaciones de la misma versión.

**No forman parte de wkbai:** los archivos FSR 4 firmados por AMD, que puedes añadir tú ([AMD FSR 4](options/graphics/anti-aliasing.md#amd-fsr-4)); el complemento de wkbai que los usa es código propio de wkbai bajo la licencia MIT. El servidor de juego Nakama, que puedes ejecutar para las partidas en línea, es un programa aparte de Heroic Labs bajo la licencia Apache-2.0 ([poner en marcha un servidor Nakama](multiplayer/nakama-server.md)).

## Créditos <!-- #credits -->

La pantalla [Créditos](ui/frontend/credits.md) del menú principal muestra a las personas que hicieron *Warrior Kings: Battles* y después a las de wkbai.
