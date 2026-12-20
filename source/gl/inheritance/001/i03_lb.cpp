#include <iostream>
using namespace std;

class A {
public:
  A(int value_) : _value(value_) {}
  void print() { cerr << "print A: [" << this << "], value:" << _value << endl << endl; }

protected:
  int _value;
};


class B : public A {
public:
  B(int value_) : A(value_) {}
  void print() { cerr << "print B: [" << this << "],value:" << _value << endl << endl; }
};


class A_lb {
public:
  A_lb(int value_) : _value(value_) {}
  virtual void print() {
    cerr << "print A_lb: [" << this << "],value:" << _value << endl << endl;
  }

protected:
  int _value;
};


class B_lb : public A_lb {
public:
  B_lb(int value_) : A_lb(value_) {}
  void print() override {
    cerr << "print B_lb: [" << this << "],value:" << _value << endl << endl;
  }
};



int main(int argc, char ** argv) {
  cerr << "no late binding" << endl << endl;
  {
    B b(10);
    A& a_ref=b;
    cout << "Expect 'print B'" << endl;
    b.print();
    cout << "Expect 'print A'" << endl;
    a_ref.print();
  }
  cerr << endl << endl << "late binding" << endl << endl;
  {
    B_lb b_lb(10);
    A_lb& a_ref_lb=b_lb;
    cout << "Expect 'print B_lb' for b_lb" << endl;
    b_lb.print();
    cout << "Expect 'print B_lb' for a_ref_lb" << endl;
    a_ref_lb.print();

    // a is a copy of b
    A_lb copy_of_blb_as_alb = b_lb;
    cout << "Expect 'print A_lb' for copy_of_blb_as_alb" << endl;
    copy_of_blb_as_alb.print();
  }
}
