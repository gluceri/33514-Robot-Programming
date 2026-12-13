#pragma once

struct VecF {
  int dim; // guess what
  float* v; // elements to the data

  float& operator[](int pos);

  const float& operator[](int pos) const;
  
  VecF();
  VecF(int dim_);
  VecF(const VecF& other);
  ~VecF();
  VecF& operator =(const VecF& other);

  VecF operator +(const VecF& other) const;
  VecF operator -(const VecF& other) const;
  float dot(const VecF& other) const;
  VecF operator *(float s) const;
  
};

VecF operator *(float s, const VecF& v);

