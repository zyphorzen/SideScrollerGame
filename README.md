# Side Scroller Game

Game 2D side-scrolling sederhana menggunakan C++20 dan SFML 3.

## Build (Linux)

```bash
mkdir -p build && cd build
cmake ..
cmake --build . -j
./bin/SideScrollerGame
```

## Struktur

- `src/core` — Game loop dan manajer utama
- `src/entities` — Player, Enemy
- `src/graphics` — Animation, Camera
- `src/world` — Level
- `assets/` — Sprite, background, audio, font (dapat diganti tanpa mengubah kode)
