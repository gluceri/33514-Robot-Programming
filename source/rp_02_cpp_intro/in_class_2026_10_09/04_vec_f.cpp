#include <iostream>
#include "vec_f.h"
using namespace std;

int main() {
  VecF v_one(2);
  v_one[0]=0.1;
  v_one[1]=0.2;
  VecF v_two(v_one); //(copy ctor)
  VecF v_three=v_one;  //(copy ctor)

  v_two[1]=-0.2;
  cout << v_one << endl;
  cout << v_two << endl;
  cout << v_one+v_two << endl;
  cout << v_one.dot(v_two) << endl;
  cout << v_one*10.f << endl;
  
}
