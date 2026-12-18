# ChronoCrat

## Requisitos

- CMake 3.24 o superior.
- Un compilador de C++17 (por ejemplo, MinGW en Windows o GCC/Clang en Linux).
- Git y conexión a Internet durante la primera configuración para descargar SFML
  y DESIGNAR.
- En Linux, las bibliotecas de desarrollo de X11 y OpenGL que requiere SFML.

## Compilar y ejecutar

Desde la raíz del proyecto, compila y ejecuta con GNU Make:

```sh
make run
```

En la primera ejecución, CMake descarga SFML y DESIGNAR automáticamente a la
carpeta `build`; no es necesario instalar ni copiar esas bibliotecas al repositorio.

El ejecutable se genera como `build/bin/ChronoCrat.exe` en Windows y
`build/bin/ChronoCrat` en Linux y macOS. CMake copia las carpetas `assets` y
`data` junto al ejecutable.

Los parámetros ajustables del juego (tamaños, colisiones, armas, enemigos,
oleadas y HUD) están organizados en [`include/GameConfig/`](include/GameConfig/),
con archivos compartidos y archivos por nivel. Por ejemplo, la configuración
del Nivel 1 del pasado está en `PastLevel1.hpp` dentro de esa carpeta y conserva
el namespace `GameConfig::Level1`. [`include/GameConfig.hpp`](include/GameConfig.hpp)
se mantiene como encabezado agregador para los includes existentes. Los datos
presentes en los archivos JSON siguen teniendo prioridad para las entidades que
los cargan.

## Controles de inventario

- Al completar un nivel se abre la tienda de mejoras antes de continuar.
- Usa `1`–`3` para cambiar entre armas, salud y habilidades; `W`/`S` o las
  flechas para seleccionar una opción; `Enter` para comprar o abrir las mejoras
  del arma seleccionada.
- Las mejoras de daño, cadencia, cargador y alcance/duración del proyectil se
  guardan por separado para cada arma; el panel muestra el valor actual y el
  resultado de la siguiente mejora.
- Pulsa `Backspace` para volver a la lista de armas; `C`, `Escape` o el botón
  **CONTINUAR NIVEL** para avanzar.
- El saldo y los niveles de mejora se conservan durante la partida. Los costes
  y límites de cada mejora están definidos en
  `Game::initializeShopUpgradeCatalog` (`src/ADMINISTRADORES/Game.cpp`).
- La tienda muestra pistola, rifle, escopeta y ametralladora, junto con sus
  imágenes y precios; salud y habilidades también usan sus iconos de `assets`.
- Cada opción muestra su precio en la lista y en el panel de compra. El diseño
  adapta tamaños y espacios a la resolución de la ventana.
- Usa las teclas `1`–`4` (también el teclado numérico) para
  seleccionar un espacio del inventario mostrado en el HUD.
- En el nivel 1 del presente, usa `G` para activar la poción disponible:
  naranja tiene prioridad; si no hay, se usa la gris.
- Si el espacio seleccionado está vacío, el jugador no sostiene ningún objeto.
- Si contiene un arma, esta se equipa y se muestra en la mano del jugador.
- Usa `Y` o `Space` para atacar cuerpo a cuerpo con el arma melee seleccionada.
- `LevelState` dibuja el HUD del inventario automáticamente en los niveles
  actuales y futuros que implementen el acceso a su jugador.