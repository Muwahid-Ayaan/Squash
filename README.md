# 🏓 Squash Game (Qt5 + C++)

A squash-style game engine built with **Qt5** and **C++**, using `QWidget` and `QPainter` for real-time graphics.  

The project demonstrates:
- Rendering with Qt.
- Handling multiple simultaneous key inputs.
- Physics simulation (ball bounces, friction, collisions).
- Pixel-to-meter scaling for consistent physics across screens.

---

## 🚀 Features
- ✅ **Real-time rendering** with `QPainter`.
- ✅ **Game loop** via `QTimer` (~60 FPS).
- ✅ **Pixel ↔ Meter scaling** (independent of screen resolution).
- ✅ **Ball physics**: bounces, collisions, friction.
- ✅ **Multiple key support** using `QSet<int>`.
- ✅ **Arena + Player + Ball objects** managed from one `QWidget`.

---

## 🛠️ Architecture

### Class Overview
- **`Arena`**
  - Draws the court walls / background.
- **`Player`**
  - Renders the paddle.
  - Stores position `(x, y)`, paddle diameter, and facing angle `theta`.
- **`Ball`**
  - Manages ball position, speed, and collisions.
  - Handles:
    - Wall bounces.
    - Player collision → rebound at paddle’s angle.
    - Friction/deceleration.
- **`Squash`**
  - Main window (`QWidget`).
  - Owns Arena, Player, Ball.
  - Runs the update loop and delegates painting.
  - Handles keyboard input events.

---

### UML (Class Relations)

```mermaid
classDiagram
    class QWidget

    class Arena {
      +void CreateArena(QPainter*)
    }

    class Player {
      -int x, y
      -int diameter
      -float theta
      +void DrawPlayer(QPainter*)
    }

    class Ball {
      -int BallX, BallY
      -int BallXSpeed, BallYSpeed
      -double Diameter
      +void DrawBall(QPainter*)
      +void BallHit()
      +void BringBallToPlayer()
    }

    class Squash {
      +paintEvent(QPaintEvent*)
      +keyPressEvent(QKeyEvent*)
      +keyReleaseEvent(QKeyEvent*)
    }

    Squash --> Arena
    Squash --> Player
    Squash --> Ball
    Squash --|> QWidget
