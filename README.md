# Snake++

Snake++ es una reinterpretacion retro del Snake clasico hecha en C++20 con SDL3.
Todo el look & feel se genera por codigo: HUD, grid, tipografia bitmap, efectos CRT,
particulas y audio sintetico.

## Caracteristicas

- Arquitectura simple separando `snakepp_core` (logica y persistencia) de la capa SDL.
- Ventana 2D con estilo retro CRT: glow, scanlines, flashes y screen shake suave.
- Menus, pausa, pantalla de game over y ajustes persistentes.
- Sin assets externos: no hay imagenes, audio, fuentes ni shaders fuera del codigo.
- Persistencia multiplataforma:
  - Windows: `%APPDATA%/snake++/config.txt`
  - Linux: `$XDG_CONFIG_HOME/snake++/config.txt` o `~/.config/snake++/config.txt`

## Dependencias

- CMake 3.24 o superior
- Un compilador con soporte C++20:
  - Windows: Visual Studio 2022 Build Tools o LLVM/Clang
  - Linux: GCC 12+ o Clang 15+
- SDL3 development package
  - o dejar que CMake lo descargue automaticamente con `FetchContent`

## Configuracion

### Windows

1. Instala Visual Studio Build Tools o Visual Studio con el workload de C++.
2. Instala SDL3:
   - con vcpkg: `vcpkg install sdl3`
   - o usando una instalacion manual que exporte `SDL3Config.cmake`
3. Configura:

```powershell
cmake --preset debug -DCMAKE_TOOLCHAIN_FILE=C:/ruta/a/vcpkg/scripts/buildsystems/vcpkg.cmake
cmake --build --preset build-debug
ctest --preset test-debug
```

### Linux

1. Instala el compilador y SDL3.
2. Ejemplo en Ubuntu/Debian modernos:

```bash
sudo apt install build-essential clang cmake libsdl3-dev
cmake --preset debug
cmake --build --preset build-debug
ctest --preset test-debug
```

## Ejecutar

```bash
cmake --build --preset build-debug
./build/debug/snakepp
```

En Windows el ejecutable queda en `build/debug/Debug/snakepp.exe` con generadores multi-config.

## Controles

- Flechas o WASD: mover
- Enter o Espacio: confirmar
- Esc o P: pausar / volver
- Q: salir desde los menus

## Estructura

- `include/snakepp`: interfaces y tipos publicos
- `src`: implementacion del juego y la capa SDL
- `tests`: pruebas de logica pura y persistencia
