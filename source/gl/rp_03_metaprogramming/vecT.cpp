#include "vecT.h"
#include <iostream>
using namespace std;


template class VecT<int>;
template class VecT<float>;



template <typename T>
VecT<T>::VecT() {
    size=0;
    p=nullptr;
}

template <typename T>
VecT<T>::VecT(int size_) {
    size=size_;
    p=new T[size];
}

template <typename T>
VecT<T>::VecT(const VecT<T>& other) {
    size=0; p=0;
    if (! other.size)
        return;

    size=other.size;
    p=new T[size];

    for (int i=0; i<size; ++i)
        p[i]=other.p[i];
}

template <typename T>
VecT<T>::~VecT() {
if (size)
    delete [] p;
}



template <typename T>
int VecT<T>::length() {
    return size;
}

template <typename T>
T VecT<T>::get(int pos) {
    return p[pos];
}

template <typename T>
void VecT<T>::set(int i, T t) {
    p[i]=t;
}





template <typename T>
T& VecT<T>::operator[](int pos) {
    if (pos<0 || pos>=size) {
        throw std::runtime_error("Out of boundaries!");
    }
    return p[pos];
}

template <typename T>
VecT<T>& VecT<T>::operator=(const VecT<T>& other) {
    if (size)
        delete[] p;

    size=0; p=0;
    if (! other.size)
        return *this;

    size=other.size;
    p=new T[size];

    for (int i=0; i<size; ++i)
        p[i]=other.p[i];
    return *this;
}


// ADDITION
template <typename T>
VecT<T> VecT<T>::operator +(const VecT<T>& other) {
    VecT result = VecT(*this);
    if (result.size != other.size) {
        cerr << "Sizes don't match" << endl;
        return result;
    }
    for (int i=0; i<size; i++)
        result[i] += other.p[i];
    return result;
}


// SUBTRACTION
template <typename T>
VecT<T> VecT<T>::operator -(const VecT<T>& other) {
    VecT result = VecT(*this);
    if (result.size != other.size) {
        cerr << "Sizes don't match" << endl;
        return result;
    }
    for (int i=0; i<size; i++)
        result[i] -= other.p[i];
    return result;
}

// MULTIPLICATION SCALAR
template <typename T>
VecT<T> VecT<T>::operator *(const float& scalar) {
    VecT<T> result = VecT<T>(*this);
    for (int i=0; i<size; i++)
        result[i] *= scalar;
    return result;
}

// MULTIPLICATION VECTOR
template <typename T>
VecT<T> VecT<T>::operator *(const VecT<T>& second) {
    VecT<float> result = VecT(1);
    result[0] = 0.0;

    VecT first = VecT(*this);
    float value = 0.0;
    if (first.size != second.size) {
        cerr << "Sizes don't match" << endl;
        return first;
    }
    for (int i=0; i<size; i++)
        value += first.p[i] * second.p[i];
    result[0] = value;
    return result;
}
