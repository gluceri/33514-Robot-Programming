#pragma once
#include <iostream>
#include <assert.h>
using namespace std;

template <typename ParamScalar_, int ParamDim_>
struct VecS_ {
  using Scalar=ParamScalar_;
  static constexpr int Dim=ParamDim_;
  Scalar values[Dim];
  
  const Scalar& operator[](int pos) const {
    assert(pos>=0 && pos<Dim && "stai fori");
    return values[pos];
  }

  Scalar& operator[](int pos) {
    assert(pos>=0 && pos<Dim && "stai fori");
    return values[pos];
  }

  VecS_<Scalar, Dim> operator+(const VecS_<Scalar, Dim>& other) const {
    VecS_<Scalar, Dim> ret;
    for (int i=0; i<Dim; ++i){
      ret[i] = (*this)[i]+other[i];
    }
    return ret;
  }

  VecS_<Scalar, Dim> operator-(const VecS_<Scalar, Dim>& other) const {
    VecS_<Scalar, Dim> ret;
    for (int i=0; i< Dim; ++i){
      ret[i] = (*this)[i]=other[i];
    }
    return ret;
  }

  Scalar dot(const VecS_<Scalar, Dim>& other) const {
    Scalar acc=Scalar(0); // contract with user;
    for (int i=0; i<Dim; ++i){
      acc += (*this)[i]*other[i];
    }
    return acc;
  }
  
  VecS_<Scalar, Dim> operator*(Scalar d) const {
    auto ret = *this;
    for (int i=0; i<Dim; ++i){
      ret[i]*=d;
    }
    return ret;
  }

  template <typename Fn>
  void fill(Fn fn) {
    for (int i=0; i<Dim; ++i){
      values[i]=fn();
    }
  }
  
};

template<typename Scalar, int Dim>
VecS_<Scalar, Dim> operator*(Scalar d, const VecS_<Scalar, Dim>& other) {
  return other*d;
}

template<typename Scalar, int Dim>
std::ostream& operator << (std::ostream&  os,
			   const VecS_<Scalar, Dim>& v) {
  os << "VecS (" << &v << ") dim:" << Dim << " [";
  for (int i=0; i<v.Dim; ++i) 
    os << v[i] << " ";
  os << "]";
  return os;
}
