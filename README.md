<div align="center">

# 🎮 so_long

**A small 2D top-down game built in C with the MiniLibX graphics library.**

![Language](https://img.shields.io/badge/language-C-00599C?style=for-the-badge&logo=c&logoColor=white)
![Graphics](https://img.shields.io/badge/graphics-MiniLibX-ff69b4?style=for-the-badge)
![School](https://img.shields.io/badge/school-1337%20%7C%2042-000000?style=for-the-badge&logo=42&logoColor=white)
![Bonus](https://img.shields.io/badge/bonus-enemy%20%2B%20animation-blueviolet?style=for-the-badge)

</div>

---

## 📖 About

Collect every coin in the maze, then reach the exit — in as few moves as possible. The map is loaded from a `.ber` file, validated, then rendered in a window with MiniLibX.

The project covers **window management, event handling, sprites, and map parsing** with path validation.

## 🕹️ Controls

| Key | Action |
|:---:|---|
| `W` / `↑` | Move up |
| `S` / `↓` | Move down |
| `A` / `←` | Move left |
| `D` / `→` | Move right |
| `ESC` / ❌ | Quit |

The move count is printed in the terminal after every step.

## 🗺️ Map format (`.ber`)

| Char | Meaning |
|:---:|---|
| `1` | Wall |
| `0` | Empty floor |
| `P` | Player start (exactly one) |
| `C` | Collectible (at least one) |
| `E` | Exit (exactly one) |
| `X` | Patrolling enemy *(bonus)* |

```
1111111111111
1P0010000C0E1
1000011111001
1C00100000001
1111111111111
```

### ✅ Map validation

- The file must have the `.ber` extension
- The map must be **rectangular** and **surrounded by walls**
- Exactly one `P` and one `E`, at least one `C`, no unknown characters
- **Flood fill** checks that every collectible and the exit can actually be reached
- The map must fit on the screen

Any invalid map exits cleanly with an `Error` message.

## ⭐ Bonus

- 🪙 **Animated coins** (9-frame sprite animation)
- 👾 **Enemy** that patrols back and forth — touching it means game over
- 🔢 **Move counter shown in the window** instead of the terminal

## 🛠️ Build & run

> Requires **MiniLibX** for macOS (linked with `-lmlx -framework OpenGL -framework AppKit`).

```bash
git clone https://github.com/mgarouj/so_long.git
cd so_long
make            # ./so_long
make bonus      # ./so_long_bonus
```

```bash
./so_long maps/map.ber
./so_long_bonus maps/map_bonus.ber
```

## 📂 Structure

```
so_long/
├── so_long.c          # entry point
├── parsing/           # map reading, checks, flood fill
├── mlx/               # rendering & keyboard input
├── bonus/             # enemy, animations, on-screen counter
├── maps/              # sample .ber maps
├── textures/          # .xpm sprites
├── get_next_line/     # line reader used to load maps
└── handle_error/      # clean error exits
```

---

<div align="center">Made with ☕ by <a href="https://github.com/mgarouj">mgarouj</a> at 1337 / 42 Network</div>
