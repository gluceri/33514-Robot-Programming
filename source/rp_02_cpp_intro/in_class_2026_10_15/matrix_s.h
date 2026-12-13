#include "vec_s.h"
#include <assert.h>
#include <string.h>

template <typename Scalar_, int Rows_, int Cols_>
struct MatrixS_ {
  using Scalar = Scalar_;
  static constexpr int Rows=Rows_;
  static constexpr int Cols=Cols_;
  Scalar values[Rows*Cols];

  
  Scalar& operator()(int r, int c) {
    assert ( r>=0 && r<Rows && c>=0 && c<Cols && "out of bounds");
    return values[r*Cols+c];
  }

  const Scalar& operator()(int r, int c) const {
    assert ( r>=0 && r<Rows && c>=0 && c<Cols && "out of bounds");
    return values[r*Cols+c];
  }

  MatrixS_<Scalar, Rows, Cols>  operator+(const MatrixS_<Scalar, Rows, Cols> & other)  const {
    auto ret=*this;
    for (int r=0; r<Rows; ++r) 
      for (int c=0; c<Cols; ++c)
	ret(r,c)+=other(r,c);
    return ret;
  }

  MatrixS_<Scalar, Rows, Cols>  operator-(const MatrixS_<Scalar, Rows, Cols> & other)  const {
    auto ret=*this;
    for (int r=0; r<Rows; ++r) 
      for (int c=0; c<Cols; ++c)
	ret(r,c)-=other(r,c);
    return ret;
  }
  

  MatrixS_<Scalar, Rows, Cols>  operator*(const Scalar& v)  const {
    auto ret=*this;
    for (int r=0; r<Rows; ++r) 
      for (int c=0; c<Cols; ++c)
	ret(r,c)*=v;
    return ret;
  }

  VecS_<Scalar, Rows> operator*(const VecS_<Scalar, Cols> & v) const {

    VecS_<Scalar, Rows> ret;
    for (int r=0; r<Rows; ++r){
      ret[r]=0;
      for (int c=0; c<Cols; ++c)
	ret[r]+=(*this)(r,c)*v[c];
    }
    return ret;
  }

  MatrixS_<Scalar, Cols, Rows>  transposed()  const {
    MatrixS_<Scalar, Cols, Rows> ret;
    for (int r=0; r<Rows; ++r) 
      for (int c=0; c<Cols; ++c)
	ret(c,r)=(*this)(r,c);
    return ret;
  }

  template <int OtherCols>

  MatrixS_<Scalar, Rows, OtherCols>
    operator*(const MatrixS_<Scalar, Cols, OtherCols>& other) const
  {
    MatrixS_<Scalar, Rows, OtherCols> ret;
    for (int r=0; r<ret.Rows; ++r){
      for (int c=0; c<ret.Cols; ++c) {
	float acc=0;
	for (int k=0; k<Cols; ++k)
	  acc+=(*this)(r,k)*other(k,c);
	ret (r,c)=acc;
      }
    }
    return ret;
  }

protected:
  int _size;
};

template <typename Scalar_, int Rows_, int Cols_>
MatrixS_<Scalar_, Rows_, Cols_> operator*(const Scalar_& v, const MatrixS_<Scalar_, Rows_, Cols_>& m) {
  return m*v;
}


template <typename Scalar_, int Rows_, int Cols_>
std::ostream& operator << (std::ostream&  os, const MatrixS_<Scalar_,  Rows_, Cols_>& v) {
  os << "Matrixf (" << &v << ") "
     << " Rows:" << v.Rows
     << " Cols:" << v.Cols << endl;
  for (int r=0; r<v.Rows; ++r) {
    for (int c=0; c<v.Cols; ++c)
      os << v(r,c) <<  " ";
    os << endl;
  }
  return os;
}
