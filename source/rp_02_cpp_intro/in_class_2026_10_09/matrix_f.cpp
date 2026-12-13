#include "vec_f.h"
#include <assert.h>
#include <string.h>

struct MatrixF {
  int rows;
  int cols;
  float* values;

  MatrixF(int r=0, int c=0) {
    assert ( r>=0 && c>=0  && "out of bounds");
    rows=r;
    cols=c;
    _size=r*c;
    values=nullptr;
    if (_size) {
      values=new float[_size];
    }
  }

  ~MatrixF() {
    if (values)
      delete [] values;
  }

  MatrixF(const MatrixF& other):
    MatrixF(other.rows, other.cols){
    memcpy(values, other.values, _size*sizeof(float));
  }

  MatrixF& operator=(const MatrixF& other) {
    if (_size!=other._size){
      if (values)
	delete [] values;
      values=nullptr;
      if (other._size)
	values = new float[other._size];
    }
    rows=other.rows;
    cols=other.cols;
    _size=other._size;
    memcpy(values, other.values, _size*sizeof(float));
    return *this;
  }

  
  float& operator()(int r, int c) {
    assert ( r>=0 && r<rows && c>=0 && c<cols && "out of bounds");
    return values[r*cols+c];
  }

  const float& operator()(int r, int c) const {
    assert ( r>=0 && r<rows && c>=0 && c<cols && "out of bounds");
    return values[r*cols+c];
  }

  MatrixF operator+(const MatrixF& other)  const {
    auto ret=*this;
    for (int r=0; r<rows; ++r) 
      for (int c=0; c<cols; ++c)
	ret(r,c)+=other(r,c);
    return ret;
  }

  MatrixF operator-(const MatrixF& other)  const {
    auto ret=*this;
    for (int r=0; r<rows; ++r) 
      for (int c=0; c<cols; ++c)
	ret(r,c)-=other(r,c);
    return ret;
  }
  

  MatrixF operator*(const float& v)  const {
    auto ret=*this;
    for (int r=0; r<rows; ++r) 
      for (int c=0; c<cols; ++c)
	ret(r,c)*=v;
    return ret;
  }

  VecF operator*(const VecF& v) const {
    assert ( v.dim==cols && "dim mismatch");
    VecF ret(rows);
    for (int r=0; r<rows; ++r){
      ret[r]=0;
      for (int c=0; c<cols; ++c)
	ret[r]+=(*this)(r,c)*v[c];
    }
    return ret;
  }
  
protected:
  int _size;
};

MatrixF operator*(const float& v, const MatrixF& m) {
  return m*v;
}


std::ostream& operator << (std::ostream&  os, const MatrixF& v) {
  os << "Matrixf (" << &v << ") "
     << " rows:" << v.rows
     << " cols:" << v.cols << endl;
  for (int r=0; r<v.rows; ++r) {
    for (int c=0; c<v.cols; ++c)
      os << v(r,c) <<  " ";
    os << endl;
  }
  return os;
}

int main() {
  VecF vettore(4);
  MatrixF aho(3,4);
  for (int r=0; r<aho.rows; ++r) {
    vettore[r]=r;
    for (int c=0; c<aho.cols; ++c) {
      aho(r,c)=r*c;
    }
  }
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
