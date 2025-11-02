# 🚀 NetRunner - Quick Start Guide

## Getting Started (5 Minutes!)

### Step 1: Install SFML
```bash
sudo apt update
sudo apt install libsfml-dev
```

### Step 2: Build
```bash
cd netrunner
make
```

### Step 3: Play!
```bash
./netrunner
```

That's it! 🎮

---

## 🎮 First Time Playing?

### Controls
- **WASD** or **Arrow Keys** - Move
- **SPACE** - Attack
- **H** - Hack enemy (3s cooldown)
- **N** - Skip to next level (cheat)
- **ESC** - Quit

### Your Goal
- You're the **@** symbol (cyan with glow)
- Enemies are **E**, **F**, **T** (red, different types)
- Collect **$** symbols (yellow) for data/points
- Don't die - it's permadeath!

### Pro Tips
1. **Hack enemies** - They'll fight for you!
2. **Fast enemies (F)** are weak - kill them first
3. **Tank enemies (T)** are slow - kite them
4. **Collect everything** - Data = Score
5. **Watch the colors** - Different zones = different difficulty

---

## 🎨 What Makes This Cool?

### Visual Effects (You'll See)
- **CRT Screen Effect** - Like an old monitor
- **Scanlines** - Horizontal lines across screen
- **Screen Curvature** - Bent edges
- **Neon Glow** - Characters glow!
- **Glitch Effect** - Screen freaks out when you get hit
- **Color-Coded Zones**:
  - 🟢 Green = Normal
  - 🔴 Red = Corrupted (harder)
  - 🔵 Blue = Frozen
  - 🟣 Purple = Admin (boss level)

---

## ⚙️ Troubleshooting

**"SFML not found"**
```bash
make install-deps
```

**"No font found"**
- The game uses DejaVu Sans Mono (usually pre-installed on Linux)
- If missing: `sudo apt install fonts-dejavu`

**"Shader not loading"**
- Game still works without shaders!
- Shaders need OpenGL 2.0+ support

**Game runs slow?**
- It's set to 60 FPS cap
- If still slow, your GPU might not support shaders well

---

## 🎯 Quick Gameplay Loop

1. Spawn in green/cyan dungeon
2. Move with WASD
3. Avoid or fight enemies
4. Collect $ symbols
5. Hack enemies to help you
6. Clear the level
7. Press N for next level (or wait for all enemies dead)
8. Repeat until you die!

---

## 🏆 Scoring

- Kill Enemy: +50
- Data Fragment: +100
- Level Complete: +500
- Try to beat your high score!

---

## 📁 Project Structure

```
netrunner/
├── src/          # C++ source files
├── include/      # Headers
├── assets/       # Shaders
├── Makefile      # Build system
└── README.md     # Full documentation
```

---

## 🚀 Upload to GitHub

```bash
cd netrunner
git init
git add .
git commit -m "Initial commit: NetRunner ASCII cyberpunk roguelike"
git remote add origin https://github.com/YOUR_USERNAME/netrunner.git
git branch -M main
git push -u origin main
```

---

## 🎨 Want to Customize?

### Change Colors
Edit `game.cpp` → `Level::getTileColor()`

### More Enemies
Edit `game.cpp` → `Level::generate()`

### New Enemy Type
1. Add to `EntityType` enum in `game.h`
2. Handle in `Enemy` constructor in `game.cpp`

---

## 💡 Cool Things to Try

1. **Hack an enemy** then watch it fight for you
2. **Glitch effect** - get hit and watch the screen freak out
3. **Different zones** - press N to cycle through color schemes
4. **Survival challenge** - How long can you last?
5. **High score** - Try to beat 10,000 points!

---

## 🎓 What This Teaches

- **C++ Game Dev** - Complete game loop
- **Shaders** - GLSL post-processing
- **Procedural Generation** - Random dungeons
- **Entity Systems** - OOP game architecture
- **Collision Detection** - Grid-based
- **State Management** - Game states
- **ASCII Rendering** - Retro graphics

---

**Now go hack some servers! 💻🎮**

Press SPACE to start your journey...
