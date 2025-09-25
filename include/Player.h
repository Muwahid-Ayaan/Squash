#ifndef PLAYER_H
#define PLAYER_H
#include <QPainter>
#include <QSet>
#include <QWidget>
#include <iostream>
#include <cmath>
#include "GameConfig.h"
class Player {
 public:
  void DrawPlayer(QPainter *painter);
  void SetDiameter(double Diameter);

  void HandleInsertKey(int Key);
  void HandleRemoveKey(int Key);
  std::pair<int, int> GetPlayerCords();
  float GetTheta();
  void SetPosition(std::pair<int, int> Pos);

 protected:
  double PlayerSpeedMeters = 0.03;
  double Diameter = PlayerDia;
  float ThetaRotation = 1;
  QSet<int> Keys;

 private:
  void SetTheta(float Theta);
  void SetPlayerSpeed();

  float Theta = 90;
  int PlayerX = 0;
  int PlayerY = 0;  // Pixels
  int PlayerXSpeed = 0;
  int PlayerYSpeed = 0;
};

#endif