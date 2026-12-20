#include <iostream>  // discover this later
using namespace std; // discover this later

struct A {
  int my_value;
  A(int v) {
    cerr << "A[" << this << "]" << "ctor" << endl;
    my_value = v;
  }
  ~A() {
    cerr << "A[" << this << "]" << "dtor" << endl;
  }
  void print(){
    cerr << "A::print() [" << this << "]: my_value = " << my_value << endl << endl;
  }
};

struct B : public A {
  int my_other_value;
  // use the initializer list before {
  // it would not be possible to initialize
  // objects whose default ctor has been deleted
  B()
      : A(0), // base class initialization
        my_other_value(-1) {
    cerr << "B [ " << this << "] ctor " << endl;
  }
  ~B() { cerr << "B [" << this << "]" << " dtor" << endl; }
  void print() {
    // call method of the base class using scoping <classname>::<method_or_variable>A::print();
    cerr << "B::print() [" << this << "]: my_other_value = " << my_other_value << endl << endl;
  }
};


int main(int argc, char** argv) {
  cerr << "create A " << endl;
  A a(3);
  a.print();

  cerr << "create B " << endl;
  B b;
  b.print();

  cerr << "copy " << endl;
  A a1=b;
  a1.print();
}
