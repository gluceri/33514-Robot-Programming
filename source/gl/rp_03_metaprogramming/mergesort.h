#pragma once

template <typename T>
class Comparator {
public:
    int operator() (const T a, const T b);
};

template <typename T>
T* randomValues(const int& size, const T& max);

template <typename T>
void print(T *values, int size);

template <typename T>
void sort(T *values, const int& size);

template <typename T>
T* merge(T *valuesA, const int& sizeA, T *valuesB, const int& sizeB);

