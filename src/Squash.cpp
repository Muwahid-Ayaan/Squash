#include "Squash.h"
#include <iostream>

void Squash::paintEvent(QPaintEvent *event) {
  QPainter painter(this);
  HandleFoul(&painter);
  double scaleX = 9.75 / width();
  double scaleY = 6.40 / height();
  MeterPerPixel = std::max(scaleX, scaleY);
  Playground.CreateArena(&painter);

  PlayerOne.DrawPlayer(&painter);

  GameBall.DrawBall(&painter);
  if (Ticks > 0) {
    painter.setPen(Qt::red);
    painter.setFont(QFont("Arial", 20, QFont::Bold));
    painter.drawText(width() / 2, 100, "POINT LOST!, BALL TOUCHED THE FLOOR MORE THEN 3 TIMES");
    Ticks--;
  }
};
void Squash::keyPressEvent(QKeyEvent *event) { HandleInsertKey(event->key()); }
void Squash::HandleInsertKey(int Key) {
  PlayerOne.HandleInsertKey(Key);
  GameBall.HandleInsertKey(Key);
}
void Squash::HandleRemoveKey(int Key) {
  PlayerOne.HandleRemoveKey(Key);
  GameBall.HandleRemoveKey(Key);
}
void Squash::keyReleaseEvent(QKeyEvent *event) { HandleRemoveKey(event->key()); }
Squash::Squash() {
  this->resize(QGuiApplication::primaryScreen()->geometry().size());

  QTimer *timer = new QTimer(this);

  timer->setTimerType(Qt::PreciseTimer);
  connect(timer, &QTimer::timeout, this, [this]() {
    update();  // schedules paintEvent()
  });
  timer->start(1);
};

void Squash::HandleFoul(QPainter *painter) {
  if (GameMode == 1) {
    GameBall.BringBallToPlayer();
    if (!Playground.PlayerInServeBox()) {
      painter->setPen(Qt::red);
      painter->setFont(QFont("Arial", 20, QFont::Bold));
      painter->drawText(width() / 2, 50, "Please step in the serve box!");
    } else if (PlayerHit) {
      Ticks = 0;
      GameMode = 2;
    }

  } else if (GameMode == 2) {
    if (Bounce > 2) {
      Bounce = 0;
      GameMode = 1;
      painter->setPen(Qt::red);
      painter->setFont(QFont("Arial", 20, QFont::Bold));
      painter->drawText(width() / 2, 50, "POINT LOST!, BALL TOUCHED THE FLOOR MORE THEN 3 TIMES");
      Ticks = 2000;
    }

    painter->setPen(Qt::black);
    painter->setFont(QFont("Arial", 20, QFont::Bold));
    painter->drawText(width() - 150, 50, QString("Bounce: %1").arg(Bounce, 0, 'f', 2));
  }
};