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

# UML Diagram – Qt Squash Game

```mermaid
classDiagram
    class Squash {
        - int Ticks
        - Arena Playground
        - Player PlayerOne
        - Ball GameBall
        + Squash()
        + void paintEvent(QPaintEvent *event)
        + void keyPressEvent(QKeyEvent *event)
        + void keyReleaseEvent(QKeyEvent *event)
        + void HandleInsertKey(int Key)
        + void HandleRemoveKey(int Key)
        + void HandleFoul(QPainter *painter)
    }

    class Player {
        - float Theta
        - int PlayerX
        - int PlayerY
        - int PlayerXSpeed
        - int PlayerYSpeed
        - void SetTheta(float Theta)
        - void SetPlayerSpeed()
        + double PlayerSpeedMeters
        + double Diameter
        + float ThetaRotation
        + QSet<int> Keys
        + void DrawPlayer(QPainter *painter)
        + void SetDiameter(double Diameter)
        + void HandleInsertKey(int Key)
        + void HandleRemoveKey(int Key)
        + std::pair<int,int> GetPlayerCords()
        + float GetTheta()
        + void SetPosition(std::pair<int,int> Pos)
    }

    class Ball {
        - bool LastBounce
        - float CurrentHeight
        - float MaxHeight
        - float Friction
        - int BallX
        - int BallY
        - int BallXSpeed
        - int BallYSpeed
        - void BallHit()
        - void SetBallSpeed()
        + double BallSpeedMeters
        + double Diameter
        + double ShawdowDiameter
        + QSet<int> Keys
        + void DrawBall(QPainter *painter)
        + void SetDiameter(double Diameter)
        + void HandleInsertKey(int Key)
        + void HandleRemoveKey(int Key)
        + std::pair<int,int> GetBallCords()
        + void BringBallToPlayer()
    }

    class Arena {
        - int ServeBoxDimensions
        - std::pair<int,int> ServeBoxXPos
        - std::pair<int,int> ServeBoxYPos
        + void CreateArena(QPainter *painter, int Width, int Height)
        + bool PlayerInServeBox()
    }

    Squash --> Arena : contains
    Squash --> Player : contains
    Squash --> Ball : contains
    Ball --> Player : references

