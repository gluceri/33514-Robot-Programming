#include "matrix_f.h"

using namespace std;

int main() {
  VecF vettore(4);
  MatrixF aho(3,4);
  for (int r=0; r<aho.rows; ++r) {
    vettore[r]=r;
    for (int c=0; c<aho.cols; ++c) {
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
  MatrixF ciao(1,1);


  ciao=aho;
  cerr << "ciao" << endl;
  cerr << ciao;
  cerr << ciao*vettore << endl;
  return 0;
  
  cerr << "piu" << endl;
  cerr << ciao+ciao;
  
  cerr << "meno"  << endl;
  cerr << (ciao+ciao)*0.5-ciao;

  cerr << "vettore" << endl;
  cerr << vettore << endl;

  return 0;
}
