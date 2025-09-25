#include "Player.h"

void Player::DrawPlayer(QPainter *painter) {
  painter->setPen(QPen(Qt::black, 8, Qt::DotLine, Qt::RoundCap));
  painter->setBrush(QBrush(QColor(126, 242, 91, 128), Qt::SolidPattern));
  SetPlayerSpeed();
  int CircleDiameter = int(Diameter / MeterPerPixel);
  PlayerX += this->PlayerXSpeed;
  PlayerY += this->PlayerYSpeed;

  PlayerX = std::max(PlayerX, 0);
  PlayerY = std::max(PlayerY, 0);

  if (PlayerX + CircleDiameter > WidthInPixels) PlayerX = WidthInPixels - CircleDiameter;
  if (PlayerY + CircleDiameter > HeightInPixels) PlayerY = HeightInPixels - CircleDiameter;
  painter->drawEllipse(PlayerX, PlayerY, CircleDiameter, CircleDiameter);
  PlayerPos = {PlayerX + int(CircleDiameter / 2), PlayerY + int(CircleDiameter / 2)};
  // Position Of Arrow
  Theta += ThetaRotation;
  PlayerTheta = Theta;
  double ArrowLength = int(Diameter + 0.2 / MeterPerPixel);

  float ArrowLengthX = int(std::cos(Theta * (PI / 180.0)) * ArrowLength);
  float ArrowLengthY = int(std::sin(Theta * (PI / 180.0)) * ArrowLength);

  int StartPositionX = PlayerX + int(CircleDiameter / 2);
  int StartPositionY = PlayerY + int(CircleDiameter / 2);

  int EndPositionX = StartPositionX + ArrowLengthX;
  int EndPositionY = StartPositionY + ArrowLengthY;
  painter->drawLine(StartPositionX, StartPositionY, EndPositionX, EndPositionY);
};
float Player::GetTheta() { return Theta; }

void Player::SetTheta(float Theta) { this->Theta = Theta; }

void Player::SetPlayerSpeed() {
  if (Keys.contains(Qt::Key_W)) {
    PlayerYSpeed = -(PlayerSpeedMeters / MeterPerPixel);
  } else if (Keys.contains(Qt::Key_S)) {
    PlayerYSpeed = PlayerSpeedMeters / MeterPerPixel;
  } else if (Keys.contains(Qt::Key_A)) {
    PlayerXSpeed = -PlayerSpeedMeters / MeterPerPixel;

  } else if (Keys.contains(Qt::Key_D)) {
    PlayerXSpeed = PlayerSpeedMeters / MeterPerPixel;
  } else {
    PlayerXSpeed *= 0.8;
    PlayerYSpeed *= 0.8;
  }
  if (Keys.contains(Qt::Key_Left)) {
    ThetaRotation = 1;
  } else if (Keys.contains(Qt::Key_Right)) {
    ThetaRotation = -1;
  } else {
    ThetaRotation = 0;
  }
};
void Player::HandleInsertKey(int Key) { this->Keys.insert(Key); }
void Player::HandleRemoveKey(int Key) { this->Keys.remove(Key); }
void Player::SetPosition(std::pair<int, int> Pos) {
  PlayerX = Pos.first;
  PlayerY = Pos.second;

}

// void Player::SetMeter(double Meter) { Met/erPerPixel = Meter; }
void Player::SetDiameter(double Diameter) { this->Diameter = Diameter; }
std::pair<int, int> Player::GetPlayerCords() { return {PlayerX, PlayerY}; }