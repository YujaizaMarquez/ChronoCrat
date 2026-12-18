# ChronoCrat

ChronoCrat es un videojuego 2.5D de accion y aventura sobre viajes en el tiempo.
La historia sigue a un estudiante que, tras la ruptura de la Gema del Equilibrio,
es arrastrado por una grieta temporal. Para regresar a casa, debe viajar por el
pasado, el presente y el futuro, recuperar fragmentos de la gema y enfrentarse a
Zaifractur.

Cada era tiene enemigos, escenarios y encuentros propios. El jugador combate
oleadas y jefes, recoge armas, objetos y monedas, administra su inventario y
compra mejoras entre niveles. La historia culmina en un enfrentamiento final
con mas de un desenlace.

## Contenido

- [Instrucciones de compilacion](instrucciones_compilacion.md)
- [Controles](#controles)
- [Estructura y configuracion](#estructura-y-configuracion)

## Instrucciones de compilacion

La guia independiente [instrucciones_compilacion.md](instrucciones_compilacion.md)
explica los requisitos y el proceso paso a paso para Windows, GNU/Linux y macOS,
incluyendo la primera descarga de dependencias y la ejecucion del juego.
Para compilar desde la entrega, extrae primero `ChronoCrat.zip` y luego
`codigo_fuente.zip` en la misma carpeta: el ZIP de codigo fuente omite `assets/`,
que ya viene junto al ejecutable en `ChronoCrat.zip`.

## Controles

### Durante una partida

- `W`, `A`, `S`, `D`: mover al personaje.
- `Space`: disparar el arma equipada; con un arma cuerpo a cuerpo seleccionada,
  realiza el ataque cuerpo a cuerpo.
- `1`-`4` o las teclas `1`-`4` del teclado numerico: seleccionar un espacio del
  inventario.
- `E`: interactuar con puertas u objetos cercanos; la accion depende del nivel.
- `F`: usar un botiquin, si hay uno disponible.
- `G`: usar una pocion en los niveles que admiten esa accion.
- `Escape`: abrir las opciones durante un nivel.

### Tienda de mejoras

- `1`-`6`: seleccionar una categoria.
- `W`/`S` o flechas arriba/abajo: recorrer las opciones.
- `Enter` o `Space`: comprar la opcion seleccionada.
- `Backspace`: volver desde el inventario o la lista de mejoras del arma.
- `C` o `Escape`: continuar al siguiente nivel.
- En las pantallas compatibles, tambien se puede seleccionar con el raton.

Las opciones disponibles dependen del estado y del nivel. La tienda se abre
entre niveles y utiliza las monedas obtenidas durante la partida.

## Estructura y configuracion

- `src/`: implementacion del juego en C++.
- `include/`: encabezados y configuracion.
- `assets/`: imagenes, animaciones, audio y otros recursos.
- `data/`: datos JSON de entidades y otros elementos.
- `CMakeLists.txt`: configuracion de CMake y dependencias.
- `Makefile`: objetivos `configure`, `build`, `run` y `clean`.

Los parametros de niveles, enemigos, armas, colisiones y HUD se organizan en
[`include/GameConfig/`](include/GameConfig/). Los archivos JSON que cargan las
entidades tienen prioridad sobre la configuracion correspondiente en C++.

CMake copia `assets/` y `data/` junto al ejecutable. Si se inicia el binario
manualmente y no encuentra recursos, comprueba que esas dos carpetas esten al
lado del ejecutable. En Windows y GNU/Linux tambien se puede iniciar con
`make run`. En macOS, usa los comandos directos de CMake de
[`instrucciones_compilacion.md`](instrucciones_compilacion.md): el Makefile usa
sintaxis de GNU Make y el `make` incluido por Apple es BSD Make.
