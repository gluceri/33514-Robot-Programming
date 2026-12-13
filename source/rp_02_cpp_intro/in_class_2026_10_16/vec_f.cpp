#include "vec_f.h"
#include <stdexcept>
using namespace std;

const float& VecF::operator[](int pos) const {
  if (pos<0 || pos>=dim) {
    throw std::runtime_error("male male male");
  }
  return v[pos];
}

  
float& VecF::operator[](int pos) {
  if (pos<0 || pos>=dim) {
    throw std::runtime_error("male male male");
  }
  return v[pos];
}

  VecF::VecF(int dim_){
    dim=dim_;
    v=nullptr;
    if (dim) {
      v=new float[dim];
    }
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

  VecF VecF::operator+(const VecF& other) const {
    if (other.dim!=dim) {
      throw std::runtime_error("maleee");
    }
    auto ret=*this;
    for (int i=0; i<dim; ++i){
      ret[i]+=other[i];
    }
    return ret;
  }

  VecF VecF::operator-(const VecF& other) const {
    if (other.dim!=dim) {
      throw std::runtime_error("maleee");
    }
    auto ret=*this;
    for (int i=0; i<dim; ++i){
      ret[i]-=other[i];
    }
    return ret;
  }

  
  float VecF::dot(const VecF& other) const {
    if (other.dim!=dim) {
      throw std::runtime_error("maleee");
    }
    float acc=0;
    for (int i=0; i<dim; ++i){
      acc += v[i]*other[i];
    }
    return acc;
  }

  VecF VecF::operator*(float d) const {
    auto ret=*this;
    for (int i=0; i<dim; ++i){
      ret[i]*=d;
    }
    return ret;
  }


  

VecF operator*(float d, const VecF& other) {
  return other*d;
}

std::ostream& operator << (std::ostream&  os, const VecF& v) {
  os << "Vecf (" << &v << ") dim:" << v.dim << " [";
  for (int i=0; i<v.dim; ++i)
    os << v[i] << " ";
  os << "]";
  return os;
}
