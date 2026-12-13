#include <iostream>
using namespace std;

struct VecF {
   
  int dim; // guess what
  float* v; // elements to the data

  float get(int pos) {
    return v[pos];
  }

  void set(int i,float f) {
    v[i]=f;
  }

  float& operator[](int pos) {
    if (pos<0 || pos>=dim) {
      throw std::runtime_error("male male male");
    }
    return v[pos];
  }

  VecF() {
    dim=0;
    v=nullptr;
  }

  VecF(int dim_){
    dim=dim_; 
    v=new float[dim];
  }
  
  VecF(const VecF& other) {
    dim=0; v=0;
    if (! other.dim)
      return;

    dim=other.dim;
    v=new float[dim];
    
    for (int i=0; i<dim; ++i)
      v[i]=other.v[i];
  }

  
  ~VecF() {
    if (dim)
      delete [] v;
  }

  VecF& operator =(const VecF& other) {
    if (dim)
      delete[] v;
    
    dim=0; v=0;
    if (! other.dim)
      return *this;

    dim=other.dim;
    v=new float[dim];

    for (int i=0; i<dim; ++i)
      v[i]=other.v[i];
    return *this;
  }
  
  // ADDITION
  VecF operator +(const VecF& other) {
    VecF result = VecF(*this);
    if (result.dim != other.dim) {
      cerr << "Sizes don't match" << endl;
      return result;
    }
    for (int i=0; i<dim; i++)
      result[i] += other.v[i];
    return result;
  }

  // SUBTRACTION
  VecF operator -(const VecF& other) {
    VecF result = VecF(*this);
    if (result.dim != other.dim) {
      cerr << "Sizes don't match" << endl;
      return result;
    }
    for (int i=0; i<dim; i++)
      result[i] -= other.v[i];
    return result;
  }

  // MULTIPLICATION SCALAR
  VecF operator *(const float& scalar) {
    VecF result = VecF(*this);
    for (int i=0; i<dim; i++)
      result[i] *= scalar;
    return result;
  }

  // // MULTIPLICATION VECTOR
  // VecF operator *(const VecF& other) {
  //   VecF result = VecF(*this);
  //   if (result.dim != other.dim) {
  //     cerr << "Sizes don't match" << endl;
  //     return result;
  //   }
  //   for (int i=0; i<dim; i++)
  //     result[i] *= other.v[i];
  //   return result;
  // }

  // MULTIPLICATION VECTOR
  VecF operator *(const VecF& second) {
    VecF result = VecF(1);
    result[0] = 0.0;

    VecF first = VecF(*this);
    float value = 0.0;
    if (first.dim != second.dim) {
      cerr << "Sizes don't match" << endl;
      return first;
    }
    for (int i=0; i<dim; i++)
      value += first.v[i] * second.v[i];
    result[0] = value;
    return result;
  }
};

int main() {
  VecF v5(5);
  v5.set(0,0.1);
  v5.set(1,0.2);
  VecF v7(v5); //(copy ctor)
  VecF v8=v5;  //(copy ctor)
  v8=v7;       // op=   

  VecF myVector(3);
  myVector[2]=0.3;

  cout << "helooo " << myVector[2] << endl;

  int DIM=3;
  VecF my1(DIM);
  VecF my2(DIM);
  for (int i=0; i<DIM; i++) {
    my1[i]=2*i;
    my2[i]=i;
  }
  VecF my3 = my1 + my2;
  VecF my4 = my1 - my2;
  VecF my5 = my1*6.5;
  for (int i=0; i<DIM; i++) {
    cout << "my1[" << i << "]" << "=" << my1[i] << endl;
    cout << "my2[" << i << "]" << "=" << my2[i] << endl;
    cout << "my3[" << i << "]" << "=" << my3[i] << endl;
    cout << "my4[" << i << "]" << "=" << my4[i] << endl;
    cout << "my5[" << i << "]" << "=" << my5[i] << endl;
    cout << endl;
  }

  VecF my6 = my1 * my5;
  cout << "my6.dim=" << my6.dim << endl;
  cout << "my6[" << 0 << "]" << "=" << my6[0] << endl;

}
