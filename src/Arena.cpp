#include "Arena.h"
void Arena::CreateArena(QPainter *painter, int Width, int Height) {
  double scaleX = 9.75 / Width;   // Meter per pixel
  double scaleY = 6.40 / Height;  // Meter per Pixel;
  WidthInPixels = Width;
  HeightInPixels = Height;

  // Pixels = Meters / MeterPerPixel;
  int ActualFeildHeight = 6.40 / MeterPerPixel;
  int ActualFeildWidth = 9.75 / MeterPerPixel;
  OffsetX = (Width - ActualFeildWidth) / 2;
  ServeBoxDimensions = 1.6 / MeterPerPixel;
  FeildInPixels = {OffsetX + ActualFeildWidth, ActualFeildHeight};
  // Set Feild
  QRect rectangle(OffsetX, 0, ActualFeildWidth, ActualFeildHeight);
  painter->setPen(QPen(Qt::red, 10, Qt::SolidLine));
  painter->setBrush(QBrush(Qt::NoBrush));
  int Shortline = int(Width * 0.4);
  painter->drawLine(Shortline, 0, Shortline, Height);
  painter->drawRect(rectangle);

  // HALF LINE MARKINGS
  int HalfPoint = int(ActualFeildHeight / 2);
  painter->drawLine(OffsetX, HalfPoint, Shortline, HalfPoint);

  ServeBoxXPos = {Shortline - ServeBoxDimensions, Shortline};
  ServeBoxYPos = {0, Height - ServeBoxDimensions};
  // Serve Boxes
  QRect ServeBox(Shortline - ServeBoxDimensions, 0, ServeBoxDimensions, ServeBoxDimensions);
  painter->drawRect(ServeBox);
  QRect ServeBoxY(Shortline - ServeBoxDimensions, Height - ServeBoxDimensions, ServeBoxDimensions,
                  ServeBoxDimensions);
  painter->drawRect(ServeBoxY);
}

bool Arena::PlayerInServeBox() {
  if (PlayerPos.first < ServeBoxXPos.second and PlayerPos.first > ServeBoxXPos.first)
    if ((PlayerPos.second > ServeBoxYPos.first and PlayerPos.second < ServeBoxDimensions) or
        (PlayerPos.second > ServeBoxYPos.second and
         PlayerPos.second < ServeBoxYPos.second + ServeBoxDimensions)) {
      PlayerInBox = true;
      return true;
    }
  PlayerInBox = false;
  return false;
}
