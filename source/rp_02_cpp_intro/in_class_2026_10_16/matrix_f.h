#pragma once
#include "vec_f.h"
#include <assert.h>
#include <string.h>

struct MatrixF {
  int rows;
  int cols;
  float* values;

  MatrixF(int r=0, int c=0);
  MatrixF(const MatrixF& other);
  MatrixF& operator=(const MatrixF& other);
  ~MatrixF();

  inline
  float& operator()(int r, int c) {
    assert ( r>=0 && r<rows && c>=0 && c<cols && "out of bounds");
    return values[r*cols+c];
  }

  inline
  const float& operator()(int r, int c) const {
    assert ( r>=0 && r<rows && c>=0 && c<cols && "out of bounds");
    return values[r*cols+c];
  }
  
  MatrixF operator+(const MatrixF& other)  const;
  MatrixF operator-(const MatrixF& other)  const ;  

  MatrixF operator*(const float& v)  const ;
  VecF operator*(const VecF& v) const ;
  MatrixF operator*(const MatrixF& other) const;
  MatrixF transposed()  const ;
protected:
  int _size;
};

MatrixF operator*(const float& v, const MatrixF& m);

std::ostream& operator << (std::ostream&  os, const MatrixF& v);
