#include "Squash.h"
int main(int argc, char *argv[]) {
  QApplication app(argc, argv);
  Squash Windows;
  Windows.show();
  return app.exec();
}
