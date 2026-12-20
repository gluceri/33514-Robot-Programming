#include <iostream>
#include "vecT.h"
using namespace std;

template <typename T>
void dump(VecT<T> vec) {
  for (int  i=0; i<vec.length(); i++) {
    cout << "vec[" << i << "]=" << vec.get(i) << endl;
  }
}

int main(int argc, char** argv) {
  const int SIZE = 3;
  VecT<int> vInt(SIZE);
  VecT<float> vFloat(SIZE);
  for (int  i=0; i<3; i++) {
    vInt.set(i, i*2);
    vFloat.set(i, (float)i*2/3);
  }
  cout << "Dumping vInt ..." << endl;
  dump(vInt);
  cout << "Dumping vFloat ..." << endl;
  dump(vFloat);
}
