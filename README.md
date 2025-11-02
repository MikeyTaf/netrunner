# NetRunner 🎮

**A Cyberpunk ASCII Roguelike with Modern VFX**

Enter corrupted servers as a hacker navigating through ASCII dungeons with retro CRT effects, glitch aesthetics, and neon glow. Fight through procedurally generated levels, hack enemies, collect data fragments, and survive the digital wasteland.

![C++](https://img.shields.io/badge/C++-17-blue.svg)
![SFML](https://img.shields.io/badge/SFML-2.5-green.svg)
![License](https://img.shields.io/badge/license-MIT-green.svg)

## ✨ Features

### 🎨 Visual Effects
- **CRT Monitor Simulation** - Screen curvature, scanlines, phosphor glow
- **Chromatic Aberration** - RGB color split for retro feel
- **Glitch Effects** - When taking damage, screen glitches out
- **Neon Glow** - Characters have cyberpunk-style glow
- **Dynamic Color Zones** - Different levels have different color schemes
- **Screen Flicker** - Authentic old monitor feeling

### 🎮 Gameplay
- **Procedural Generation** - Every run is different
- **Permadeath** - True roguelike experience
- **Multiple Enemy Types**:
  - `E` - Basic Enemy (moderate speed, moderate health)
  - `F` - Fast Enemy (quick but fragile)
  - `T` - Tank Enemy (slow but tough)
- **Hack System** - Turn enemies to your side (cooldown-based)
- **Combat System** - Attack enemies with cooldowns
- **Data Collection** - Collect `$` symbols for fragments and score
- **Progressive Difficulty** - Levels get harder as you advance
- **Zone Types**:
  - 🟢 Normal (Green/Cyan) - Standard difficulty
  - 🔴 Corrupted (Red) - Increased enemy aggression
  - 🔵 Frozen (Blue) - Slower enemies
  - 🟣 Admin (Purple) - Boss levels

## 🚀 Quick Start

### Prerequisites
- Linux/Unix system or WSL
- C++ compiler with C++17 support
- SFML 2.5+

### Installation

```bash
# Clone the repository
git clone https://github.com/yourusername/netrunner.git
cd netrunner

# Install dependencies (Ubuntu/Debian)
make install-deps

# Or manually:
sudo apt-get install libsfml-dev

# Build the game
make

# Run it!
./netrunner
```

### For Windows Users
Use WSL (Windows Subsystem for Linux):
```powershell
wsl --install
# Restart, then open Ubuntu and follow Linux instructions
```

## 🎮 Controls

| Key | Action |
|-----|--------|
| `W` or `↑` | Move Up |
| `S` or `↓` | Move Down |
| `A` or `←` | Move Left |
| `D` or `→` | Move Right |
| `SPACE` | Attack |
| `H` | Hack (converts nearby enemy) |
| `N` | Next Level (debug) |
| `ESC` | Quit |

## 🎯 How to Play

1. **Navigate** the ASCII dungeon using WASD or arrow keys
2. **Avoid or fight** enemies (E, F, T symbols)
3. **Collect** data fragments ($) for score and upgrades
4. **Hack** enemies to turn them friendly (H key, 3-second cooldown)
5. **Survive** - One life, permadeath!
6. **Progress** through increasingly difficult procedural levels

### Strategy Tips
- 🎯 **Fast Enemies** (F) - Quick but weak, kill them first
- 🛡️ **Tank Enemies** (T) - Slow but tanky, kite them
- 🔄 **Hacking** - Hacked enemies fight for you!
- 💎 **Data Fragments** - Don't just rush, collect everything
- 🌈 **Zone Colors** - Pay attention to zone type for strategy

## 🏗️ Technical Details

### Architecture
- **Entity-Component System** - Clean OOP design
- **Procedural Generation** - BSP-based dungeon algorithm
- **Shader Pipeline** - Post-processing effects with SFML shaders
- **State Management** - Game state, level progression
- **Collision Detection** - Grid-based with entity management

### Code Structure
```
netrunner/
├── src/
│   ├── game.cpp      # Main game logic
│   └── main.cpp      # Entry point
├── include/
│   └── game.h        # Header declarations
├── assets/
│   └── shaders/
│       └── crt.frag  # CRT screen shader
└── Makefile
```

### Shader Effects Explained
The CRT shader simulates an old cathode ray tube monitor:
- **Curvature**: Bends the screen edges
- **Scanlines**: Horizontal lines across screen
- **RGB Shift**: Color separation for chromatic aberration
- **Vignette**: Darkened edges
- **Phosphor Glow**: Screen persistence effect
- **Flicker**: Random brightness variation
- **Glitch Mode**: Triggered on damage

## 🎨 Customization

### Modify Colors
Edit zone colors in `game.cpp` → `Level::getTileColor()`

### Adjust Difficulty
Change enemy spawn rates in `Level::generate()`

### Add Enemy Types
Create new `EntityType` in `game.h` and handle in `Enemy` constructor

### Create New Effects
Add shaders to `assets/shaders/` and load in `Game::loadShaders()`

## 🐛 Known Issues / Future Features

### To-Do
- [ ] Sound effects and music
- [ ] Weapon/ability pickups
- [ ] Boss enemies
- [ ] Save/load system
- [ ] Leaderboard
- [ ] More enemy varieties
- [ ] Room templates
- [ ] Special items (keys, potions, etc.)
- [ ] Mini-map
- [ ] Particle effects for attacks

### Known Bugs
- Enemies can stack on same tile
- No pathfinding around obstacles
- Shader may not work on older graphics cards

## 📊 Stats & Scoring

- **Kill Enemy**: +50 points
- **Collect Data**: +100 points
- **Complete Level**: +500 points
- **Survival Time**: Bonus points

## 🎓 Learning Objectives

This project demonstrates:
- C++ game development
- Shader programming (GLSL)
- Procedural generation algorithms
- Entity-component systems
- State machines
- Collision detection
- ASCII art rendering
- Post-processing effects

## 🤝 Contributing

Want to add features? Fork and submit a PR!

Ideas:
- New enemy types
- More shader effects
- Sound system
- Weapon system
- Perks/upgrades
- Different tilesets

## 📝 License

MIT License - See LICENSE file

## 🙏 Acknowledgments

- Inspired by classic roguelikes (NetHack, Rogue)
- CRT shader techniques from retro gaming community
- SFML library for graphics
- Cyberpunk aesthetic from various sources

## 📧 Contact

Your Name - [@yourhandle](https://twitter.com/yourhandle)

Project Link: [https://github.com/yourusername/netrunner](https://github.com/yourusername/netrunner)

---

**Hack the planet! 🌐💻**

*"In a world of ASCII, be the @ symbol that changes everything."*
