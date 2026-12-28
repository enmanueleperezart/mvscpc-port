# Cambios respecto a cps2recomp

Base: [cps2recomp](https://github.com/tmcleroy/cps2recomp), commit `99c83e0e88da1361a5b1d3e1e72e96bd45f5782d` (22 de
diciembre de 2026). Modificado del 22 al 25 de diciembre de 2026.

**Menús de consola** — nuevos: `port/console.*`, `runtime/console.h`, `runtime/console_letters.h`,
`games/mvsc/src/console.cpp`. Modificados: `port/main.cpp`, `port/port.h`, `port/frontend_sdl.cpp`, `port/controls.h`,
`port/hud.cpp`, `machine/machine.*`, `runtime/game.h`, `games/mvsc/src/game.cpp`, `games/mvsc/src/coins.cpp`, `port/i18n_*.h`.

**Survival** — el compañero del rival cambia en cada pelea y el menú sabe cuándo termina (`fight/battle.*`).

**Personajes ocultos** — en la cuadrícula ocupan el sitio del rótulo y del texto de abajo en vez de taparlos
(`games/mvsc/src/choosing.cpp`).

**Color Edit** — `fight/colour_editor.cpp`, `fight/marvel.cpp`, `model/model.cpp`.

**Transparencias** — nuevos: `video/see_through.h`, `games/mvsc/src/see_through.cpp`. Modificados: `video/video.*`,
`video/native_render.*`, `video/records.h`, `port/gpu_picture.cpp`.

**Sound Test** — añadido el tema de los personajes ocultos (`games/mvsc/src/music.cpp`).

**VSync** — a la vista en Screen Setup y en el menú técnico (`port/console.cpp`, `port/menu.cpp`).

**Sonido de la demo** — encendido de fábrica con los menús de consola (`games/mvsc/src/board.cpp`).

**Training** — con los menús de consola, la moneda no graba ni repite (`fight/training.cpp`).

**App sin lanzador** — nuevo: `port/standalone.*`. Modificados: `port/main.cpp`, `port/frontend_sdl.cpp`, `CMakeLists.txt`,
`build.mk` (también compila sin Ninja), `port/windows/`.

**Aviso de la primera vez** — `src/port/first_run.h`, `src/port/standalone.cpp`: dice los archivos exactos con su versión y, si no son los
correctos, qué les pasa.

**Icono de tu ROM** — `src/port/rom_icon.*`: al leer la ROM, el programa se hace el icono con los retratos del propio juego. En el
código solo está dónde leerlos (`rom_icon_recipe.h`). Al compilar con ROMs, los scripts lo ponen también en la app.

**Linux** — `linux/` (compilación, icono y acceso directo) y `.github/workflows/compilar.yml`.

**Icono** — `mac/icon.icns`, `pc/icon.ico`, `assets/icon/` (también el de la ventana y el menú técnico). Dibujo original en
pixel art hecho para estos ports, no sale de ningún juego; está a su tamaño real en `src/assets/icon/icon-128.png`.

**Quitado**: los demás juegos (solo quedan los datos que este necesita para compilar), el lanzador, la versión Android, el
servicio en línea, la documentación y las pruebas. Están en el proyecto original.

La versión es `2.7.0-mvscpc.1` para que el juego en línea de cps2recomp nunca la confunda con una oficial.

**25 de diciembre de 2026**

- **Color Edit** — cambiar de escenario no reinicia la música; el personaje cambia sin esperas ni deslizamientos: los
  siguientes se preparan por detrás (`fight/marvel.cpp`, `fight/alternative.*`, `model/model.*`, `runtime/spare.*` nuevo,
  `machine/machine.*`, `runtime/console.h`). Sin la fila RANDOM (`fight/colour_editor.cpp`).
- **EXIT** en el menú principal (`port/console.*`, `port/frontend_sdl.cpp`).
- **PRESS START BUTTON** en el título y la demo (`runtime/start_button.h` nuevo, `games/mvsc/src/console.cpp`).
- **Color Edit, sonidos** — solo la música y los del menú: los golpes de quien pelea sin verse ya no se oyen
  (`fight/marvel.cpp`, `runtime/console.h`, `src/console.cpp` del juego).
- **Ventana** — el título es solo el nombre del juego (`game.cfg`).

**25 de diciembre de 2026, noche** — GitHub publica las versiones en Releases (`.github/workflows/compilar.yml`, `.github/release.md`).

**26 de diciembre de 2026** — compila otra vez en Windows: dos nombres de `video/see_through.h` son palabras reservadas de sus cabeceras.

**27 de diciembre de 2026**

- **Color Edit, sin SIZE** — el personaje se ve siempre a su tamaño (`fight/colour_editor.cpp`, `port/menu.cpp`).
- **Color Edit** — sin la fila MOTION: el personaje se queda en su pose de espera. Las listas de animaciones del juego
  tienen muchas entradas rotas (`fight/colour_editor.cpp`, `port/menu.cpp`).
- **Color Edit, a la izquierda** — el panel pasa a la izquierda y el personaje se queda a la derecha, mirando hacia el panel
  (`fight/colour_editor.cpp`, `model/model.cpp`).
- **Escenario Airship** — los focos verdes ya no parpadean: son transparentes de verdad, con TRANSPARENCY en ON (solo en el escenario: no en la pantalla VS que viene después). Los demás
  destellos quedan como estaban (`games/mvsc/src/see_through.cpp`, `video/`).
- **Transparencias** — las mallas de puntos se cierran enteras: el borde de los destellos y golpes, el polvo y las grietas del
  piso, las barras de vida, y las cajas de texto de las frases y los finales. Donde el relleno se salía en bloques, ya no
  (`video/see_through.h`).
- **Magneto y Jin** — sus rayos, puntos y estelas se dejan como en el arcade: TRANSPARENCY ya no los toca.
