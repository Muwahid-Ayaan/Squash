#include "Ball.h"

void Ball::DrawBall(QPainter *painter) {
  SetBallSpeed();
  int CircleDiameter = int(Diameter / MeterPerPixel);
  int ShawdowDiameterPix = int(ShawdowDiameter / MeterPerPixel) * (1 - CurrentHeight / MaxHeight);
  BallX += this->BallXSpeed;
  BallY += this->BallYSpeed;

  if (BallX + CircleDiameter > FeildInPixels.first) {
    BallX = FeildInPixels.first - CircleDiameter;
    BallXSpeed *= -1;
    PlayerHit = 0;
  } else if (BallX < OffsetX) {
    BallX = OffsetX;
    BallXSpeed *= -1;
    PlayerHit = 0;
  };
  if (BallY + CircleDiameter > FeildInPixels.second) {
    BallY = FeildInPixels.second - CircleDiameter;
    BallYSpeed *= -1;
    PlayerHit = 0;
  } else if (BallY < 0) {
    BallY = 0;
    BallYSpeed *= -1;
    PlayerHit = 0;
  };

  float ShawdowX = BallX + (CircleDiameter / 2) - ShawdowDiameterPix / 2;
  float ShawdowY = BallY + (CircleDiameter / 2) - ShawdowDiameterPix / 2;

  painter->setBrush(QBrush(QColor(0, 0, 0, 126), Qt::SolidPattern));
  painter->setPen(Qt::NoPen);
  painter->drawEllipse(ShawdowX, ShawdowY, ShawdowDiameterPix, ShawdowDiameterPix);
  painter->setPen(QPen(QColor(0, 0, 0), 4, Qt::SolidLine, Qt::RoundCap));
  painter->setBrush(QBrush(QColor(126, 242, 91), Qt::SolidPattern));
  painter->drawEllipse(BallX, BallY, CircleDiameter, CircleDiameter);
};

void Ball::BallHit() {
  float BallMiddleX = BallX + ((Diameter / MeterPerPixel) / 2);
  float BallMiddleY = BallY + ((Diameter / MeterPerPixel) / 2);
  float distance = std::sqrt(std::pow(BallMiddleX - PlayerPos.first, 2) +
                             std::pow(BallMiddleY - PlayerPos.second, 2)) *
                   MeterPerPixel;
  //   std::cout << distance << std::endl;
  if (distance > Diameter / 2 + PlayerDia / 2) return;
  //   std::cout << distance << std::endl;
  float Radiants = PlayerTheta * (PI / 180);
  int SpeedX = (std::cos(Radiants) * BallSpeedMeters) / MeterPerPixel;
  int SpeedY = (std::sin(Radiants) * BallSpeedMeters) / MeterPerPixel;
  BallXSpeed = SpeedX;
  BallYSpeed = SpeedY;
  CurrentHeight = MaxHeight;
  Bounce = 0;
  //   std::cout << SpeedX << " " << SpeedY << std::endl;
}
void Ball::BringBallToPlayer() {
  BallXSpeed = 0;
  BallYSpeed = 0;
  BallX = PlayerPos.first;
  BallY = PlayerPos.second;
  Bounce = 0;
  GameMode = 1;
}

void Ball::SetBallSpeed() {
  if (Keys.contains(Qt::Key_C)) {
    if (GameMode == 1 and PlayerInBox == 1) {
      PlayerHit = 1;
    } else
      BallHit();
  }
  if (Keys.contains(Qt::Key_R)) {
    BringBallToPlayer();
  }
  CurrentHeight = std::max(0.0f, CurrentHeight - Gravity);
  if (CurrentHeight > 0) {
    LastBounce = 1;
  }
  if (CurrentHeight <= 0 and LastBounce == 1) {
    Bounce++;
    CurrentHeight += MaxHeight * 0.5;
    LastBounce = 0;
  }
  if (GameMode == 1) {
    BallXSpeed = 0;
    BallYSpeed = 0;
  }

  //   CurrentHeight
};
void Ball::HandleInsertKey(int Key) { this->Keys.insert(Key); }
void Ball::HandleRemoveKey(int Key) { this->Keys.remove(Key); }

// void Ball::SetMeter(double Meter) { Met/erPerPixel = Meter; }
void Ball::SetDiameter(double Diameter) { this->Diameter = Diameter; }
std::pair<int, int> Ball::GetBallCords() { return {BallX, BallY}; }