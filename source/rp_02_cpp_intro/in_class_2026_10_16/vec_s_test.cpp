#include <iostream>
#include <stdlib.h>

#include "vec_s.h"
using namespace std;

int main() {
  VecS_<float, 2> v_one;
  v_one[0]=0.1;
  v_one[1]=0.2;
  auto v_two = v_one; //(copy ctor)
  auto v_three=v_one;  //(copy ctor)

  
  v_two[1]=-0.2;
  cout << v_one << endl;
  cout << v_two << endl;
  cout << v_one+v_two << endl;

  cout << v_one.dot(v_two) << endl;
  cout << v_one*10.f << endl;

  VecS_<double, 10> v_twenty;
  v_twenty.fill(drand48);

  
  cout << v_twenty << endl;

  v_twenty.fill(
		[](){
		  return 0;
		}
  );
  
  cout << v_twenty << endl;

  return 0;
  
}
