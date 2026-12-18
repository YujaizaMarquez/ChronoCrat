# Instrucciones de compilacion de ChronoCrat

Esta guia explica como preparar las herramientas, configurar, compilar y
ejecutar ChronoCrat en Windows, GNU/Linux y macOS. Sigue solamente la seccion
del sistema operativo que vas a usar.

## Preparar los archivos de entrega

Para compilar desde `codigo_fuente.zip`, primero extrae `ChronoCrat.zip` en una
carpeta y luego extrae `codigo_fuente.zip` en esa misma carpeta. El ZIP de
codigo fuente omite `assets/` para evitar duplicar los recursos; `ChronoCrat.zip`
incluye esa carpeta junto al ejecutable. CMake necesita `assets/` y `data/` al
configurar el proyecto y los copia junto al ejecutable compilado.

No extraigas `codigo_fuente.zip` por separado si quieres compilar y ejecutar el
juego: sin `assets/`, faltaran recursos necesarios.

## 1. Antes de empezar

ChronoCrat esta escrito en C++17 y utiliza CMake. El proyecto obtiene y compila
automaticamente sus dependencias mediante FetchContent; no es necesario
descargar SFML ni DeSiGNAR por separado.

Versiones usadas por el proyecto:

- CMake 3.24 o superior.
- SFML 3.1.0, con Graphics y Audio.
- DeSiGNAR 4.0.1.
- Un compilador compatible con C++17.
- Git disponible desde la terminal.

### Conexion a Internet

La **primera configuracion** necesita Internet: CMake usa Git para descargar
SFML, DeSiGNAR y algunas dependencias de terceros de SFML. La primera
compilacion puede tardar varios minutos.

Una vez descargadas, las fuentes se guardan en `build/_deps` y normalmente se
reutilizan en compilaciones posteriores. Si eliminas `build/`, ejecutas `make
clean` o configuras el proyecto en una carpeta de build nueva, CMake tendra que
descargar las dependencias de nuevo.

No cierres la terminal ni interrumpas CMake mientras esta descargando o
compilando las dependencias.

## 2. Windows

Hay dos opciones. **MSYS2 UCRT64 con MinGW-w64** es la ruta recomendada para
usar el comando `make run`. Si ya trabajas con Visual Studio, puedes usar la
opcion B.

### Opcion A: MSYS2 UCRT64 (recomendada)

#### Instalar las herramientas

1. Instala MSYS2 desde [msys2.org](https://www.msys2.org/).
2. Desde el menu de inicio, abre **MSYS2 UCRT64**. Usa esa terminal para todos
   los comandos siguientes; no uses la terminal **MSYS**.
3. Actualiza los paquetes:

   ```bash
   pacman -Syu
   ```

   Si se te pide cerrar la terminal, cierrala, abre de nuevo **MSYS2 UCRT64** y
   vuelve a ejecutar `pacman -Syu` si hace falta.

4. Instala el compilador, CMake, Git y las herramientas de Make:

   ```bash
   pacman -S --needed base-devel mingw-w64-ucrt-x86_64-toolchain \
     mingw-w64-ucrt-x86_64-cmake git
   ```

   Si `pacman` pregunta que elementos del grupo de herramientas instalar,
   acepta la seleccion predeterminada.

5. Comprueba que las herramientas esten disponibles:

   ```bash
   g++ --version
   cmake --version
   git --version
   ```

   CMake debe mostrar la version 3.24 o superior.

#### Compilar y ejecutar

6. Ve a la carpeta del proyecto. En MSYS2, la unidad `C:` se escribe `/c/`:

   ```bash
   cd /c/ChronoCrat
   ```

   Cambia la ruta si guardaste el proyecto en otra carpeta.

7. Configura, compila y ejecuta:

   ```bash
   make run
   ```

El ejecutable de Windows se genera en `build/bin/ChronoCrat.exe`. Para
compilarlo sin iniciarlo, usa:

```bash
make build
```

Para iniciar despues el ejecutable desde la raiz del proyecto:

```bash
./build/bin/ChronoCrat.exe
```

### Opcion B: Visual Studio y CMake

#### Instalar las herramientas

1. Instala Visual Studio 2019 o superior con la carga de trabajo **Desarrollo
   para el escritorio con C++**.
2. Instala CMake 3.24 o superior y Git. Asegurate de que `cmake` y `git` se
   puedan ejecutar desde PowerShell.
3. Abre PowerShell en la carpeta raiz del proyecto.

#### Configurar, compilar y ejecutar

4. Configura el proyecto:

   ```powershell
   cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
   ```

5. Compila en modo Release:

   ```powershell
   cmake --build build --config Release --parallel 4
   ```

6. Ejecuta el juego desde la raiz del proyecto:

   ```powershell
   .\build\bin\ChronoCrat.exe
   ```

El ejecutable se genera en `build\bin\ChronoCrat.exe`. La primera
configuracion de CMake necesita Internet para obtener las dependencias.

## 3. GNU/Linux

Los siguientes paquetes se indican para Ubuntu o Debian. Otras distribuciones
requieren los paquetes equivalentes de sus propios gestores.

### Instalar herramientas y bibliotecas de desarrollo (Ubuntu/Debian)

1. Abre una terminal y actualiza la lista de paquetes:

   ```bash
   sudo apt update
   ```

2. Instala CMake, Git, el compilador, GNU Make y las dependencias de desarrollo
   que necesita SFML:

   ```bash
   sudo apt install -y build-essential cmake git \
     libx11-dev libxrandr-dev libxcursor-dev libxi-dev libudev-dev \
     libfreetype-dev libharfbuzz-dev libgl1-mesa-dev \
     libopenal-dev libflac-dev libvorbis-dev
   ```

3. Comprueba las herramientas:

   ```bash
   cmake --version
   g++ --version
   git --version
   make --version
   ```

   CMake debe ser 3.24 o superior. Si el repositorio de tu version de Ubuntu o
   Debian ofrece una version anterior, instala CMake reciente antes de seguir.

### Configurar, compilar y ejecutar

4. Ve a la raiz del proyecto:

   ```bash
   cd /ruta/a/ChronoCrat
   ```

   Sustituye `/ruta/a/ChronoCrat` por la ruta donde descomprimiste o clonaste
   el proyecto.

5. Configura, compila y ejecuta:

   ```bash
   make run
   ```

Para compilar sin ejecutar:

```bash
make build
```

Para ejecutar posteriormente el binario desde la raiz del proyecto:

```bash
./build/bin/ChronoCrat
```

El ejecutable se genera en `build/bin/ChronoCrat`. CMake copia `assets/` y
`data/` junto a el.

### Compilar sin GNU Make

Si no tienes GNU Make, ejecuta CMake directamente desde la raiz del proyecto:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel 4
```

Y para iniciar el juego:

```bash
./build/bin/ChronoCrat
```

Si compilas dentro de WSL, necesitas WSLg activo o un servidor grafico
compatible para abrir la ventana del juego.

## 4. macOS

### Instalar herramientas

1. Instala las herramientas de linea de comandos de Apple:

   ```bash
   xcode-select --install
   ```

   Sigue las instrucciones que aparezcan en pantalla.

2. Instala CMake 3.24 o superior. Si tienes Homebrew:

   ```bash
   brew install cmake
   ```

   Git y BSD Make se incluyen con las herramientas de linea de comandos de
   Apple. El Makefile del proyecto requiere GNU Make, asi que en macOS usa los
   comandos directos de CMake que aparecen abajo.

3. Comprueba que las herramientas esten disponibles:

   ```bash
   clang++ --version
   cmake --version
   git --version
   ```

   CMake debe ser 3.24 o superior.

### Compilar y ejecutar

4. Abre Terminal y ve a la carpeta raiz del proyecto:

   ```bash
   cd /ruta/a/ChronoCrat
   ```

   Sustituye la ruta de ejemplo por la ubicacion real del proyecto.

5. Configura y compila con CMake:

   ```bash
   cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
   cmake --build build --config Release --parallel 4
   ```

6. Ejecuta el juego desde la raiz del proyecto:

   ```bash
   ./build/bin/ChronoCrat
   ```

El ejecutable se genera en `build/bin/ChronoCrat`. La primera configuracion
necesita Internet para que FetchContent descargue las dependencias.

## 5. Comandos disponibles del Makefile

Ejecuta estos comandos desde la raiz del proyecto:

| Comando | Resultado |
| :--- | :--- |
| `make configure` | Configura el proyecto en `build/`. |
| `make build` | Configura y compila en modo Release. |
| `make run` | Configura, compila y ejecuta el juego. |
| `make clean` | Elimina `build/`, incluida la cache de dependencias descargadas. |

Para compilar con CMake sin Make, usa la secuencia de configuracion y
compilacion descrita en la seccion de tu sistema operativo.

Cada sistema operativo debe generar su propio ejecutable. El `.exe` de Windows
no funciona como ejecutable de GNU/Linux o macOS.

## 6. Archivos necesarios al ejecutar o distribuir

Junto al ejecutable deben estar las carpetas `assets/` y `data/`. CMake las
copia automaticamente a `build/bin/`. La forma mas sencilla de iniciar el juego
desde una compilacion local es usar `make run` desde la raiz del proyecto.

El ejecutable de Linux se puede consultar con:

```bash
file build/bin/ChronoCrat
```

Esto permite verificar la arquitectura del binario. Para abrirlo en otro
equipo, ese equipo debe tener disponibles las bibliotecas de runtime del
sistema que requiere el ejecutable; las bibliotecas de desarrollo instaladas
para compilar no se incluyen automaticamente.

## 7. Solucion de problemas

- **CMake no se encuentra:** comprueba `cmake --version` y que CMake este en el
  `PATH`. La version minima requerida es 3.24.
- **Git no se encuentra o falla la descarga:** comprueba `git --version`, la
  conexion a Internet y vuelve a ejecutar `make run`.
- **Falla la primera configuracion por falta de Internet:** conecta el equipo a
  Internet y ejecuta de nuevo `make run`. CMake conserva las dependencias
  descargadas en `build/_deps`.
- **Falla la compilacion en Linux por una dependencia del sistema:** instala
  los paquetes del apartado GNU/Linux y vuelve a ejecutar `make build`.
- **No aparecen imagenes u otros recursos al iniciar:** inicia desde la raiz
  con `make run`, o verifica que `assets/` y `data/` esten junto al ejecutable.
- **Quieres forzar una compilacion limpia:** ejecuta `make clean` y despues
  `make run`. Esto elimina tambien la cache de dependencias; se necesitara
  Internet para descargarlas de nuevo.
- **El ejecutable no se abre en una distribucion Linux diferente:** verifica
  que la arquitectura sea compatible, que exista un entorno grafico y que
  esten disponibles las bibliotecas de runtime requeridas por SFML y por esa
  distribucion.
