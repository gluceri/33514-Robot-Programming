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

  cout << "We will create and dump an array of float and an array of integers" << endl;
  cout << "Others operations are available" << endl;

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

  cout << "Dumping vFloat * 2..." << endl;
  VecT<float> vf1 = vFloat * 2.0f;
  dump(vf1);

  cout << "Dumping vFloat + vFloat + vFloat ..." << endl;
  dump(vFloat + vFloat + vFloat);

  cout << "Dumping vFloat * vFloat ..." << endl;
  dump(vFloat * vFloat);

  cout << "Dumping vInt * vInt ..." << endl;
  dump(vInt * vInt);
}
