#pragma once

template <typename T>
class VecT {
public:
  VecT();
  VecT(int size_);
  VecT(const VecT& other);
  ~VecT();

  int length();
  T get(int pos);
  void set(int i,T f);

  T& operator[](int pos);
  VecT& operator =(const VecT& other);
  VecT operator +(const VecT& other);
  VecT operator -(const VecT& other);
  VecT operator *(const float& scalar);
  VecT operator *(const VecT& second);

protected:
  int size;
  T* p = nullptr;
};
