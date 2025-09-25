#include "GameConfig.h"

int WidthInPixels;
int HeightInPixels;
std::pair<int, int> FeildInPixels;
double MeterPerPixel;

double PI = 3.141592653589793;
std::pair<int, int> PlayerPos;
float PlayerTheta;
float PlayerDia = 0.8f;
float BallDeceleration = 1.0f;
int OffsetX;
float Gravity = 0.005;
float Bounce = 0;
bool PlayerHit = 0;
int GameMode = 1;
bool PlayerInBox = 0;
// 1 = Serve
// 2 = GamePlay

// float PlayerTheta;