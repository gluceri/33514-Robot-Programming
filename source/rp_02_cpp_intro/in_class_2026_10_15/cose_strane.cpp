#include <cassert>
#include <cstring>
#include <cstdlib>
#include <iostream>

using namespace std;

template <typename Scalar_, int Rows_, int Cols_>
struct Matrix_{
  static constexpr int Rows=Rows_;
  static constexpr int Cols=Cols_;
  using  Scalar = Scalar_;
  
  Scalar data[Rows][Cols];
  // it is in STACK it is a POD. A copy of the data is a copy of the object!

  Scalar& operator()(int r, int c) {
    return data[r][c];
  }

  const Scalar& operator()(int r, int c) const {
    return data[r][c];
  }

  Matrix_<Scalar, Rows, Cols> operator + (const Matrix_<Scalar, Rows, Cols>& other) const {
    auto ret = *this;
    for (int r=0; r<Rows; ++r)
      for (int c=0; c<Cols; ++c)
        ret(r,c)+=other(r,c);
    return ret;
  }

  // Transpose (funny)
  Matrix_<Scalar, Cols, Rows> transpose() const {
    Matrix_<Scalar, Cols, Rows> ret;
    for (int r=0; r<ret.Rows; ++r){
      for (int c=0; c<ret.Cols; ++c) {
        ret(r,c)=(*this)(c,r);
      }
    }
    return ret;
  }

  // Product (compile check time of matching dims
  template <int OtherCols>
  Matrix_<Scalar, Rows, OtherCols> operator * (const Matrix_<Scalar,Cols,OtherCols>& other) const   {
    Matrix_<Scalar, Rows, OtherCols> ret;
    for (int r=0; r<ret.Rows; ++r){
      for (int c=0; c<ret.Cols; ++c) {
        Scalar acc=0;
        for (int k=0; k<Cols; ++k)
          acc+=(*this)(r,k)*other(k,c);
        ret(r,c)=acc;
      }
    }
    return ret;
    
  }

  template<typename F>
  void fill(F f) {
    for (int r=0; r<Rows; ++r){
      for (int c=0; c<Cols; ++c) {
        data[r][c]=f();
      }
    }
  }

};

using Scalar=float;
struct Matrix{
  int rows;
  int cols;
  Scalar* data=nullptr;
  int _size; // rows*cols;

  
  Matrix(int r, int c):
    rows(r), cols(c) {
    assert(r>=0 && c>=0 && "illegal size");
    _size=r*c;
    if (_size) {
      data = new Scalar[_size];
    }
  }

  Matrix(const Matrix& other):
    Matrix(other.rows, other.cols) {
    memcpy(data, other.data, sizeof(Scalar)*_size);
  }

  Matrix& operator =(const Matrix& other) {
    if (_size!=other._size && data) {
      delete [] data;
      data=nullptr;
      _size=0;
      if (other._size) {
        data = new Scalar[other._size];
      }
    }
    rows=other.rows;
    cols=other.cols;
    _size=other._size;
    memcpy(data, other.data, sizeof(Scalar)*_size);
    return *this;
  }

  Scalar& operator()(int r, int c) {
    assert(r>=0 && r<rows && c>=0 && c<cols && "out of bounds");
    return data[r*cols+c];
  }

  const Scalar& operator()(int r, int c) const {
    assert(r>=0 && r<rows && c>=0 && c<cols && "out of bounds");
    return data[r*cols+c];
  }

  Matrix operator*(const Matrix& other) {
    assert(cols==other.rows && "mult dim mismatch");
    Matrix ret(rows, other.cols);
    for (int r=0; r<ret.rows; ++r){
      for (int c=0; c<ret.cols; ++c) {
        Scalar acc=0;
        for (int k=0; k<cols; ++k)
          acc+=(*this)(r,k)*other(k,c);
        ret(r,c)=acc;
      }
    }
    return ret;
  }

  Matrix operator+(const Matrix& other) {
    assert(rows==other.rows  && cols==other.cols && "mult dim mismatch");
    Matrix ret(*this);
    for (int i=0; i<_size; ++i)
      ret.data[i]+=other.data[i];
    return ret;
  }

  Matrix transpose() const {
    Matrix ret(cols,rows);
    for (int r=0; r<ret.rows; ++r){
      for (int c=0; c<ret.cols; ++c) {
        ret(r,c)=(*this)(c,r);
      }
    }
    return ret;
  }

  void fillRandom() {
    for (int r=0; r<rows; ++r){
      for (int c=0; c<cols; ++c) {
        (*this)(r,c)=drand48();
      }
    }
  }

  void setZero() {
    for (int r=0; r<rows; ++r){
      for (int c=0; c<cols; ++c) {
        (*this)(r,c)=Scalar(0);
      }
    }
  }

};

ostream& operator << (ostream& os, const Matrix& m) {
  os << "MatrixDyn| Rows: " << m.rows << " Cols: " << m.cols << endl;
  for (int r=0; r<m.rows; ++r) {
    for (int c=0; c<m.cols; ++c)
      os << m(r,c) << " ";
    os << endl;
  }
  return os;
}

template <typename Scalar_, int Rows_, int Cols_>
ostream& operator << (ostream& os, const Matrix_<Scalar_, Rows_, Cols_>& m) {
  os << "MatrixStat| Rows: " << m.Rows << " Cols: " << m.Cols << endl;
  for (int r=0; r<m.Rows; ++r) {
    for (int c=0; c<m.Cols; ++c)
      os << m(r,c) << " ";
    os << endl;
  }
  return os;
}

int main() {
  //dynamic block
  Matrix M0(3,6);
  M0.fillRandom();
  
  
  if (0) {
    Matrix M1(3,6);
    //M1.fillRandom();
    M1=M0;
    Matrix M2(3,3);
    M2.setZero();

    for (int i=0; i<10000000; ++i)
      M2=M2+M1*M1.transpose();
    //cerr << M2;
  }
  
  //static block
  if (1){
    
    Matrix_<float, 3,6> M1;
    for (int r=0; r<M1.Rows; ++r)
      for (int c=0; c<M1.Cols; ++c)
        M1(r,c)=M0(r,c);
    //M1.fill(drand48);
    Matrix_<float, 3,3> M2;
    M2.fill([]()->float{return 0.f;});

    for (int i=0; i<10000000; ++i)
      M2=M2+M1*M1.transpose();
    
  }

}
