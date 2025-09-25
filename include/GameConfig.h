#ifndef GAMECONFIG_H
#define GAMECONFIG_H
#include <utility>
#include <string>
extern int WidthInPixels;
extern int HeightInPixels;
extern double MeterPerPixel;
extern double PI;
extern std::pair<int, int> PlayerPos;
extern float PlayerTheta;
extern float PlayerDia;
extern float BallDeceleration;
extern int OffsetX;
extern std::pair<int, int> FeildInPixels;
extern float Gravity;
extern float Bounce;
extern bool PlayerHit;
extern int GameMode;
extern bool PlayerInBox;

#endif