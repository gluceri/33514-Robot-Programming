#pragma once
#include <iostream>
using namespace std;

struct VecF {
   
  int dim; // guess what
  float* v; // elements to the data

  const float& operator[](int pos) const;
  
  float& operator[](int pos);
  VecF(int dim_=0);  
  VecF(const VecF& other);
  
  ~VecF();
  VecF& operator =(const VecF& other);
  VecF operator+(const VecF& other) const;
  VecF operator-(const VecF& other) const;
  float dot(const VecF& other) const;
  VecF operator*(float d) const;

  
};

VecF operator*(float d, const VecF& other);

std::ostream& operator << (std::ostream&  os, const VecF& v);
