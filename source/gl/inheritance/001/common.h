#pragma once

class A_lb {
public:
  A_lb(int value_);
  virtual void print();
protected:
  int _value;
};


class B_lb : public A_lb {
public:
  B_lb(int value_);
  void print() override;
};
