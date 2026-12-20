#include "common.h"
#include <iostream>
using namespace std;

A_lb::A_lb(int value_) { _value = value_; }
void A_lb::print() {
  cerr << "print A_lb: [" << this << "],value:" << _value << endl << endl;
}

B_lb::B_lb(int value_) : A_lb(value_) { }
void B_lb::print() {
  cerr << "print B_lb: [" << this << "],value:" << _value << endl << endl;
}
