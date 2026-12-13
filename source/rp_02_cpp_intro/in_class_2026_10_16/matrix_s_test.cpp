#include <iostream>
#include "matrix_s.h"
using namespace std;

int main() {
  VecS_<float, 4> vettore;
  MatrixS_<float, 3,4> aho;
  for (int r=0; r<aho.Rows; ++r) {
    vettore[r]=r;
    for (int c=0; c<aho.Cols; ++c) {
      aho(r,c)=r*c;
    }
  }
  cerr << "aho" << aho << endl;
  cerr << "aho trasposta" << aho.transposed() << endl;

  cerr << "aho trasposta per aho" << aho.transposed()*aho << endl;

  cerr << "vettore" << vettore << endl;
  cerr << aho << endl;
  auto hii=aho;
  cerr << hii << endl;
  
  cerr << "piu" << endl;
  auto ciao = aho;
  cerr << ciao+ciao;
  
  cerr << "meno"  << endl;
  cerr << (ciao+ciao)*0.5-ciao;

  cerr << "vettore" << endl;
  cerr << vettore << endl;

  return 0;
}
