#include "matrix_f.h"
#include <assert.h>
#include <string.h>


MatrixF::MatrixF(int r, int c) {
  assert ( r>=0 && c>=0  && "out of bounds");
  rows=r;
  cols=c;
  _size=r*c;
  values=nullptr;
  if (_size) {
    values=new float[_size];
  }
}

MatrixF::~MatrixF() {
    if (values)
      delete [] values;
  }

MatrixF::MatrixF(const MatrixF& other):
    MatrixF(other.rows, other.cols){
    memcpy(values, other.values, _size*sizeof(float));
  }

MatrixF& MatrixF::operator=(const MatrixF& other) {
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

  

MatrixF MatrixF::operator+(const MatrixF& other)  const {
    auto ret=*this;
    for (int r=0; r<rows; ++r) 
      for (int c=0; c<cols; ++c)
	ret(r,c)+=other(r,c);
    return ret;
  }

  MatrixF MatrixF::operator-(const MatrixF& other)  const {
    auto ret=*this;
    for (int r=0; r<rows; ++r) 
      for (int c=0; c<cols; ++c)
	ret(r,c)-=other(r,c);
    return ret;
  }
  

  MatrixF MatrixF::operator*(const float& v)  const {
    auto ret=*this;
    for (int r=0; r<rows; ++r) 
      for (int c=0; c<cols; ++c)
	ret(r,c)*=v;
    return ret;
  }

  VecF MatrixF::operator*(const VecF& v) const {
    assert ( v.dim==cols && "dim mismatch");
    VecF ret(rows);
    for (int r=0; r<rows; ++r){
      ret[r]=0;
      for (int c=0; c<cols; ++c)
	ret[r]+=(*this)(r,c)*v[c];
    }
    return ret;
  }

  MatrixF MatrixF::operator*(const MatrixF& other) const {
    assert ( cols==other.rows && "no can multiply");
    MatrixF ret(rows, other.cols);
    for (int r=0; r<ret.rows; ++r){
      for (int c=0; c<ret.cols; ++c) {
	float acc=0;
	for (int k=0; k<cols; ++k)
	  acc+=(*this)(r,k)*other(k,c);
	ret (r,c)=acc;
      }
    }
    return ret;
  }

MatrixF MatrixF::transposed()  const {
  MatrixF ret(cols, rows);
  for (int r=0; r<rows; ++r) 
    for (int c=0; c<cols; ++c)
      ret(c,r)=(*this)(r,c);
  return ret;
}
 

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
