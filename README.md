# Side Scroller Game

Game 2D side-scrolling sederhana menggunakan C++20 dan SFML 3.

## Fitur

- Gerak kiri-kanan, lompat, dan gravitasi.
- Animasi idle, walk, dan jump dari spritesheet.
- Level dari file teks dengan platform satu arah, tembok, dan spike.
- Kamera yang mengikuti karakter, dengan background parallax 3 layer.
- Collectible yang menambah skor.
- Enemy yang berjalan bolak-balik dan berbalik di tembok, spike, dan ujung platform.
- HP, invulnerability sesaat setelah terkena damage, dan knockback.
- Menu utama, HUD, layar Game Over, dan audio.

## Kontrol

| Aksi                         | Tombol                    |
| ---------------------------- | ------------------------- |
| Jalan kiri                   | A / Panah kiri            |
| Jalan kanan                  | D / Panah kanan           |
| Lompat                       | Space / W / Panah atas    |
| Pilih menu                   | W/S atau Panah atas/bawah |
| Konfirmasi                   | Enter                     |
| Kembali ke menu saat bermain | Esc                       |

## Build (Linux)

Membutuhkan GCC atau Clang, CMake 3.16+, dan SFML 3.

```bash
mkdir -p build && cd build
cmake ..
cmake --build . -j
./bin/SideScrollerGame
```

Build default adalah Release. Untuk Debug:

```bash
cmake .. -DCMAKE_BUILD_TYPE=Debug
```

## Struktur Project

```
SideScrollerGame/
├── CMakeLists.txt
├── README.md
├── tools/
│   └── gen_audio.py         Membuat file WAV placeholder
├── assets/
│   ├── audio/               jump.wav, collect.wav, hurt.wav, bgm.wav
│   ├── backgrounds/         background_0.png, background_1.png, background_2.png
│   ├── fonts/               font.ttf
│   ├── levels/              level1.txt
│   └── sprites/
│       ├── enemies/         slime_sheet.png, animations.cfg
│       ├── environment/     tileset.png, example.png
│       └── player/          player_sheet.png, animations.cfg
└── src/
    ├── main.cpp
    ├── audio/               AudioManager
    ├── core/                Game, AssetManager
    ├── entities/            Player, Enemy
    ├── graphics/            Animation, AnimationLoader, Camera, Background
    ├── ui/                  Menu, Hud
    ├── utils/               Collision
    └── world/               Level, Collectible
```

## Mengganti Asset

Semua asset dipanggil lewat path di `Game::loadAssets()`. Ganti file dengan nama yang sama untuk mengganti asset tanpa mengubah kode.

- **Level:** edit `assets/levels/level1.txt`. Semua baris harus sama panjang. Simbol yang dikenal: `#`, `=`, `^`, `*`, `E`, `P`, `.`.
- **Background:** `assets/backgrounds/background_0.png` (paling jauh), `background_1.png`, dan `background_2.png` (paling dekat) adalah 3 layer parallax yang di-tile horizontal.
- **Tileset:** `assets/sprites/environment/tileset.png` dipakai untuk tanah, platform, dekorasi pohon/semak/batu, dan spike di `Level`. Skala piksel 3x (16 px tileset -> 48 px tile game); `example.png` adalah referensi komposisinya.
- **Animasi player:** edit `assets/sprites/player/animations.cfg`. Setiap section berisi `texture`, `frame_width`, `frame_height`, `row`, `frame_count`, `frame_duration`, dan `loop`.
- **Enemy:** `assets/sprites/enemies/slime_sheet.png` dengan konfigurasi animasi `assets/sprites/enemies/animations.cfg`.
- **Audio:** ganti file WAV di `assets/audio/`. Format yang didukung SFML: WAV, OGG, FLAC.
- **Font:** ganti `assets/fonts/font.ttf` dengan font TrueType atau OpenType lain.

Konstanta gameplay ada di header masing-masing:

- `Player::MAX_HEALTH`, `Player::MOVE_SPEED`, `Player::JUMP_SPEED`, `Player::GRAVITY`.
- `Enemy::SPEED`, `Enemy::DAMAGE`.
- `Collectible::POINTS`.
- `Level::TILE_SIZE`.

## Lisensi

Kode dan asset placeholder dibuat untuk pembelajaran. Ganti asset dengan milik Anda sebelum digunakan secara publik.
