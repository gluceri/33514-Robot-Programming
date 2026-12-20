#include <iostream>
#include "common.h"
using namespace std;


int main(int argc, char **argv) {
  B_lb b(10);
  A_lb a(5);

  A_lb *a_ptr = &a;
  A_lb *b_ptr = &b;

  B_lb *p = dynamic_cast<B_lb *>(a_ptr);
  // p==0, cast failed
  cout << "Cast result=" << p << endl << endl;
  p = dynamic_cast<B_lb *>(b_ptr);
  // p==b_ptr, cast succeeds
  cout << "Cast result=" << p << endl << endl;
}
