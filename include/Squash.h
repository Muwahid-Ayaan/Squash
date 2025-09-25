#ifndef QPAINT_H
#define QPAINT_H
#include <QApplication>
#include <QWidget>
#include <QPainterPath>
#include <QPainter>
#include <QScreen>
#include <QTimer>
#include <QKeyEvent>
#include "Arena.h"
#include "Player.h"
#include "Ball.h"
#include "GameConfig.h"
class Squash : public QWidget {
 public:
  void paintEvent(QPaintEvent *event);
  void keyPressEvent(QKeyEvent *event) override;
  void keyReleaseEvent(QKeyEvent *event) override;
  Squash();
  void HandleInsertKey(int Key);
  void HandleRemoveKey(int Key);
  void HandleFoul(QPainter *painter);

 private:
  int Ticks = 0;
  Arena Playground;
  Player PlayerOne;
  Ball GameBall;
};
#endif