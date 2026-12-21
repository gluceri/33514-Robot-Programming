#include <cstring>
#include <iostream>
#include <math.h>
#include "mergesort.h"
using namespace std;


template<>
float* randomValues<float>(const int& size, const float& max) {
    srand(time({}));
    float *res=new float[size];
    for (int i=0; i<size; i++)
        res[i] = max * static_cast <float> (rand()) / static_cast <float> (RAND_MAX);
    return res;
}


template<>
int* randomValues<int>(const int& size, const int& max) {
    float* tmp=randomValues<float>(size, max);
    int *res=new int[size];
    for (int i=0; i<size; i++)
        res[i] = round(tmp[i]);
    delete[] tmp;
    return res;
}


template<>
long* randomValues<long>(const int& size, const long& max) {
    float* tmp=randomValues<float>(size, max);
    long *res=new long[size];
    for (int i=0; i<size; i++)
        res[i] = round(tmp[i]);
    delete[] tmp;
    return res;
}

template <typename T>
int Comparator<T>::operator() (const T a, const T b) {
    if (a > b)
        return 1;
    else if (a < b)
        return -1;
    else
        return 0;
}


template <typename T>
void print(T *values, int size) {
  while (size>0) {
    cout << *values << (size == 1 ? "" : ", ");
    values++;
    size--;
  }
  cout << endl;
}


template <typename T>
void sort(T* values, const int& size){
    if (size == 1)
        return;
    const int sizeA = size/2;
    const int sizeB = size - sizeA;
    T *halfA = &values[0];
    sort(halfA, sizeA);
    T *halfB = &values[sizeA];
    sort(halfB, sizeB);
    T *res = merge(halfA, sizeA, halfB, sizeB);
    memcpy(values, res, sizeof(T) * size);
    delete[] res;
}


template <typename T>
T* merge(T *valuesA, const int& sizeA, T *valuesB, const int& sizeB) {
    Comparator<T> comparator;
    int size = sizeA+sizeB;
    T *res = new T[size];
    int idxA=0, idxB = 0, idx = 0;
    T v;
    while (idx < size) {
        if (idxA == sizeA) {
            v = valuesB[idxB++];
        } else if (idxB == sizeB) {
            v = valuesA[idxA++];
        } else {
            T vA = valuesA[idxA];
            T vB = valuesB[idxB];
            switch (comparator(vA, vB)) {
                case -1:
                case 0:
                    v = vA;
                    idxA++;
                    break;
                case 1:
                    v = vB;
                    idxB++;
                    break;
            }
        }
        res[idx++] = v;
    }
    return res;
}


template class Comparator<int>;
template void print<int>(int *values, int size);
template void sort<int>(int* values, const int& size);
template int* merge(int* valuesA, const int& sizeA, int* valuesB, const int& sizeB);

template class Comparator<float>;
template void print<float>(float *values, int size);
template void sort<float>(float* values, const int& size);
template float* merge(float* valuesA, const int& sizeA, float* valuesB, const int& sizeB);

template class Comparator<long>;
template void print<long>(long *values, int size);
template void sort<long>(long* values, const int& size);
template long* merge(long* valuesA, const int& sizeA, long* valuesB, const int& sizeB);







