#ifndef BALL_H
#define BALL_H
#include <QPainter>
#include <QWidget>
#include <iostream>
#include "GameConfig.h"
#include "Player.h"
class Ball {
 public:
  void DrawBall(QPainter *painter);
  void SetDiameter(double Diameter);

  void HandleInsertKey(int Key);
  void HandleRemoveKey(int Key);
  std::pair<int, int> GetBallCords();
  void BringBallToPlayer();

 protected:
  double BallSpeedMeters = 0.05;
  double Diameter = 0.2;
  double ShawdowDiameter = 0.3;
  QSet<int> Keys;

 private:
  bool LastBounce;
  void BallHit();
  void SetBallSpeed();
  float CurrentHeight = 1;
  float MaxHeight = 1;
  float Friction = BallDeceleration;
  int BallX = 0;
  int BallY = 0;  // Pixels
  int BallXSpeed = 0;
  int BallYSpeed = 0;
};

#endif