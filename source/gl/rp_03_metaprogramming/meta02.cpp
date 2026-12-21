#include <iostream>
#include "mergesort.h"
using namespace std;

/*
 * MERGE SORT
 */
int main(int argc, char** argv) {
    cout << endl;

    const int SIZE=10;
    int* ri=randomValues<int>(SIZE, 1000);
    cout << "Unsorted int values" << endl;
    print<int>(ri, SIZE);
    ri = sort(ri, SIZE);
    cout << "Sorted int values" << endl;
    print<int>(ri, SIZE);

    cout << endl;

    cout << "Unsorted float values" << endl;
    float* rf=randomValues<float>(SIZE, 1000);
    print<float>(rf, SIZE);
    rf = sort(rf, SIZE);
    cout << "Sorted float values" << endl;
    print<float>(rf, SIZE);

    cout << endl;

    cout << "Unsorted long values" << endl;
    long* rl=randomValues<long>(SIZE, 1000);
    print<long>(rl, SIZE);
    rl = sort(rl, SIZE);
    cout << "Sorted long values" << endl;
    print<long>(rl, SIZE);

    cout << endl;
}
