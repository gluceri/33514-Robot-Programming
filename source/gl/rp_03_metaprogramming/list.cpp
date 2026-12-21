#include <iostream>
#include <list>
using namespace std;
using IntList=list<int>; // list of integers;

void print(IntList _l) {
    cout << "Printing list ..." << endl;
    for (auto it=_l.begin(); it!=_l.end(); ++it)
        cout << *it << endl;
    cout << endl;
}

int main() {
    IntList l;
    l.push_back(1);
    l.push_back(2);
    l.push_back(3);
    l.push_front(5);

    // use of keyword auto to determine the type of a value from the
    // return type of an expression
    print(l);

    auto l2=l; // deep copy, l1 and l are different objects
    cout << "size=" << l2.size() << endl;
    int count=0;
    for (auto it=l2.begin(); it!=l2.end(); it++){
        cout << "count=" << count << endl;
        if ((count % 2) == 1) {
            auto it_copy=it;
            it--;
            l2.erase(it_copy);
            cout << "removed" << endl;
        }
        count++;
    }
    print(l2);
}
