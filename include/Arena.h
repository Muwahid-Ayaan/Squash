#ifndef ARENA_H
#define ARENA_H
#include <QPainter>
#include <QWidget>
#include <iostream>
#include "GameConfig.h"
class Arena {
 public:
  void CreateArena(QPainter *painter, int Width = 1914, int Height = 1047);
  bool PlayerInServeBox();

 private:
 int ServeBoxDimensions;
  std::pair<int, int> ServeBoxXPos;
  std::pair<int, int> ServeBoxYPos;
};

#endif