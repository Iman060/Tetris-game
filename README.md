# 🎮 Tetris Game (OpenGL + FreeGLUT in C++)

A rewritten, modern **Tetris** arcade game implemented in **C++** using **OpenGL** and **FreeGLUT** graphics rendering, built for **Dev-C++** (Embarcadero Dev-C++ 6.3) and Windows.

---

## 🧩 Features

- **All 7 Standard Tetris Blocks**: Complete set of tetrominoes (O, I, T, S, Z, J, L) with distinct color highlights.
- **Ghost Piece Preview**: Dynamic outline projection showing the landing spot of your active block.
- **Interactive Menu & How to Play screens**: Clean menu navigation.
- **Scoring & Timer**: Real-time score tracking and line clear bonuses.
- **Pause & Resume**: Press `P` anytime during gameplay.
- **Game Over & Restart**: Restart with `R` or return to Menu with `M`.
- **Wall Kick Rotation**: Flexible rotation near walls.

---

## 🎮 Controls

| Key | Action |
| :--- | :--- |
| **`←` / `→` (Left / Right Arrows)** | Move piece Left / Right |
| **`↑` (Up Arrow)** | Rotate piece |
| **`↓` (Down Arrow)** | Soft Drop (fall faster) |
| **`Spacebar`** | Hard Drop (instant drop to bottom) |
| **`P`** | Pause / Resume game |
| **`R`** | Restart game |
| **`M`** | Return to Main Menu |
| **`1`** | Start New Game (from Menu / How to Play) |
| **`2`** | Open How to Play |
| **`ESC`** | Exit game |

---

## 🛠️ How to Run in Dev-C++

1. Open **Dev-C++** (Embarcadero Dev-C++ 6.3 or standard Dev-C++).
2. Click **File > Open Project or File...**
3. Select [`Tetris.dev`](./Tetris.dev).
4. Press **F11** (Compile & Run) or click the **Compile & Run** icon.

> **Project Linker Settings (already configured in `Tetris.dev`):**
> `-lopengl32 -lfreeglut -lglu32`

---

## 🚀 How to Add to Your GitHub

To upload this project to your GitHub:

```bash
# 1. Open Terminal/PowerShell in this TETRIS folder
cd c:\Users\Iman\Desktop\tetris\TETRIS

# 2. Initialize git repository
git init

# 3. Add files and commit
git add .
git commit -m "Initial commit: Tetris Arcade Game in C++ (OpenGL/FreeGLUT)"

# 4. Set branch and link remote
git branch -M main
git remote add origin https://github.com/YOUR_USERNAME/YOUR_REPOSITORY.git

# 5. Push to GitHub
git push -u origin main
```

---

## 📜 License
This project is open-source and free for educational and personal use.
