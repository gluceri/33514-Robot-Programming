#include <iostream> // discover this later
using namespace std; // discover this later

class A {
    public:
        A(int value_):
        _value(value_) {
    }
    virtual void print() {
        cerr << "A:["<<this<<"], value:"<<_value<< endl << endl;
    }
    protected:
        int _value;
};

class B: public A {
    public:
        B(int value_):
        A(value_) {}
        void print() override {
            cerr << "B:["<<this<<"],value:"<<_value<<endl << endl;
        }
};

int main(int argc, char** argv) {
    cerr << "create A " << endl;
    A a(3);
    a.print();

    cerr << "create B " << endl;
    B b(123);
    b.print();

    cerr << "copy " << endl;
    A a1=b;
    a1.print();
}
