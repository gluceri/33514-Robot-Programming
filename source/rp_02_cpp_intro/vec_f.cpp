#include "vec_f.h"
#include <stdexcept>

float& VecF::operator[](int pos) {
  if (pos<0 || pos>=dim) {
    throw std::runtime_error("male male male");
  }
  return v[pos];
}

const float& VecF::operator[](int pos) const {
  if (pos<0 || pos>=dim) {
    throw std::runtime_error("male male male");
  }
  return v[pos];
}

VecF::VecF() {
  dim=0;
  v=nullptr;
}

VecF::VecF(int dim_){
  dim=dim_; 
  v=new float[dim];
}
  
VecF::VecF(const VecF& other) {
  dim=0; v=0;
  if (! other.dim)
    return;

  dim=other.dim;
  v=new float[dim];
    
  for (int i=0; i<dim; ++i)
    v[i]=other.v[i];
}

  
VecF::~VecF() {
  if (dim)
    delete [] v;
}

VecF& VecF::operator =(const VecF& other) {
  if (dim)
    delete[] v;
    
  dim=0; v=0;
  if (! other.dim)
    return *this;

  dim=other.dim;
  v=new float[dim];

  for (int i=0; i<dim; ++i)
    v[i]=other.v[i];
  return *this;
}
  
VecF VecF::operator +(const VecF& other) const {
  if (other.dim != dim)
    throw std::runtime_error("male dim");
  VecF ret(*this); // copy self
  for (int i=0; i<dim; ++i)
    ret[i]+=other[i];
  return ret;
}

VecF VecF::operator -(const VecF& other) const {
  if (other.dim != dim)
    throw std::runtime_error("male dim");
  VecF ret(*this); // copy self
  for (int i=0; i<dim; ++i)
    ret[i]-=other[i];
  return ret;
}

float VecF::dot(const VecF& other) const {
  if (other.dim != dim)
    throw std::runtime_error("male dim");
  float acc=0;
  for (int i =0; i<dim; ++i)
    acc+=(*this)[i]*other[i];
  return acc;
}

VecF VecF::operator *(float s) const {
  VecF ret(*this); // copy self
  for (int i=0; i<dim; ++i)
    ret[i]*=s;
  return ret;
}

VecF operator *(float s, const VecF& v) {
  VecF ret(v);
  return v*s;
}

