#include <iostream>
#include <math.h>
using namespace std;

struct Printable {
  virtual void print() = 0;
};

struct Drawable {
  virtual void draw() = 0;
};

struct Point {
  float x, y;
  Point(float x_ = 0, float y_ = 0) : x(x_), y(y_) {}
};

struct PrintableDrawablePoint : public Point,
                                public Printable,
                                public Drawable {
  PrintableDrawablePoint(float x_ = 0, float y_ = 0) : Point(x_, y_) {}
  void print() override {
    cout << "PRINT(" << x << "," << y << ")" << endl;
  }
  void draw() override {
    cout << "DRAW(" << x << "," << y << ")" << endl;
  };
};

void rotate(Point &dest, const Point &src, float alpha) {
  float s = sin(alpha), c = cos(alpha);
  dest.x = c * src.x - s * src.y;
  dest.y = s * src.x + c * src.y;
}

void drawAll(Drawable** dv, int size) {
  for (int i=0; i<size; ++i)
    dv[i]->draw();
}

void printAll(Printable** dv, int size) {
  for (int i=0; i<size; ++i)
    dv[i]->print();
}


int main(int argc, char** argv) {
  PrintableDrawablePoint p1(1,1);
  PrintableDrawablePoint p2(0,0);
  rotate(p2, p1, M_PI/4);

  const int SIZE = 2;
  PrintableDrawablePoint* pdpArr[] = {&p1, &p2};

  Drawable* dArr[] = {dynamic_cast<Drawable*>(&p1), dynamic_cast<Drawable*>(&p2)};
  drawAll(dArr, SIZE);

  Printable* pArr[] = {dynamic_cast<Printable*>(&p1), dynamic_cast<Printable*>(&p2)};
  printAll(pArr, SIZE);

  cout << endl << "THE FOLLOWING IS WRONG because DRAW is NOT invoked!" << endl;
  drawAll((Drawable**) pdpArr, SIZE);
  printAll((Printable**) pdpArr, SIZE);

  cout << endl << "THE FOLLOWINGS ARE LEGAL" << endl;
  Drawable* d=pdpArr[1];
  drawAll(&d, 1);
  Printable* p=dynamic_cast<Printable*>(pdpArr[1]);
  printAll(&p, 1);

  d=dynamic_cast<Drawable*>(p);
  drawAll(&d, 1);

};
