#include <iostream>
using namespace std;

struct MatrixF {
   
  unsigned int rows, cols;
  unsigned long size;
  float* v; // elements to the data

  const float& get(const int row, const int col) const {
    return v[row * cols + col];
  }

  void set(unsigned int row, unsigned int col, float f) {
    unsigned long position = static_cast<unsigned long>(row) * static_cast<unsigned long>(cols) + static_cast<unsigned long>(col);
    // cout << "setting " << position << endl;
    v[position]=f;
  }

  const float& operator()(unsigned int row, unsigned int col) const {
    return v[row * cols + col];
  }

  MatrixF() {
    rows=0, cols=0;
    v=nullptr;
  }

  MatrixF(unsigned int rows, unsigned int cols){
    this->rows = rows;
    this->cols = cols;
    this->size = static_cast<unsigned long>(rows) * static_cast<unsigned long>(cols);
    // cout << "ctor: creating " << size << " elements" << endl;
    if (size)
      this->v=new float[size];
  }
  
  MatrixF(const MatrixF& other) {
    cout << "copy ctor" << endl;
    rows=0, cols=0;
    v=0;
    if (! other.rows)
      return;
    if (! other.cols)
      return;

    rows=other.rows;
    cols=other.cols;
    size=static_cast<unsigned long>(rows) * static_cast<unsigned long>(cols);
    v=new float[rows * cols];
    
    for (unsigned long i=0; i<size; ++i)
      v[i]=other.v[i];
  }

  
  ~MatrixF() {
    if (size)
      delete [] v;
  }

  MatrixF& operator =(const MatrixF& other) {
    cout << "operator=" << endl;
    if (size)
      delete[] v;
    
    rows=0; cols=0; size=0; v=0;
    if (! other.size)
      return *this;

    rows=other.rows;
    cols=other.cols;
    size=other.size;
    v=new float[size];

    // memcpy(v, other.v, size * sizeof(float));
    for (unsigned long i=0; i<size; ++i)
      v[i]=other.v[i]; // replace with memcpy
    return *this;
  }
  
  // ADDITION
  MatrixF operator +(const MatrixF& other) {
    MatrixF result = MatrixF(*this);
    if ((result.rows != other.rows) || (result.cols != other.cols)) {
      cerr << "Sizes don't match" << endl;
      return result;
    }
    for (unsigned long i=0; i<size; i++)
      result.v[i] += other.v[i];
    return result;
  }

  // SUBTRACTION
  MatrixF operator -(const MatrixF& other) {
    MatrixF result = MatrixF(*this);
    if ((result.rows != other.rows) || (result.cols != other.cols)) {
      cerr << "Sizes don't match" << endl;
      return result;
    }
    for (unsigned long i=0; i<size; i++)
      result.v[i] -= other.v[i];
    return result;
  }

  // MULTIPLICATION SCALAR
  MatrixF operator *(const float& scalar) {
    MatrixF result = MatrixF(*this);
    for (unsigned long i=0; i<size; i++)
      result.v[i] *= scalar;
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
  MatrixF operator *(const MatrixF& other) {
    /*
     * MxN NxK => MxK
     * */
    MatrixF result = MatrixF(this->rows, other.cols);
    if (this->cols != other.rows) {
      cerr << "Sizes don't match" << endl;
      return result;
    }
    for (unsigned int m=0; m<result.rows; m++) {
      for (unsigned int k=0; k<other.cols; k++) {
        float value = 0;
        for (unsigned int n=0; n<result.cols; n++) {
          value += (this->get(m,n) * other.get(n,k));
        }
        result.set(m, k, value);
      }
    }
    return result;
  }
};

void dump(const MatrixF& matrix, string name) {
  for (unsigned int i=0; i<matrix.rows; i++) {
    for (unsigned int j=0; j<matrix.cols; j++) {
      cout << name << "["<< i << "," << j << "]=" << matrix(i,j) << endl;
    }
  }
}

int main() {

  int step=0;
  unsigned int M=3, N=2, K=3;
  cout << "Step " << step++ << endl;
  MatrixF my1(M, N);
  MatrixF my2(N, K);

  float val = 0;
  cout << "Step " << step++ << endl;
  for (unsigned int i=0; i<M; i++) {
    for (unsigned int j=0; j<N; j++) {
      my1.set(i, j, val++);
    }
  }
  dump(my1, "my1");

  cout << "Step " << step++ << endl;
  val = 1;
  for (unsigned int i=0; i<N; i++) {
    for (unsigned int j=0; j<K; j++) {
      my2.set(i, j, val++);
    }
  }
  dump(my2, "my2");

  cout << "Step SUM " << step++ << endl;
  MatrixF sum = my1+my1;
  dump(sum, "sum");

  cout << "Step DIFF " << step++ << endl;
  MatrixF diff = my1-my1;
  dump(diff, "diff");

  cout << "Step SCALAR " << step++ << endl;
  MatrixF scalar = my1 * 6;
  dump(scalar, "scalar");

  cout << "Step PRODUCT " << step++ << endl;
  MatrixF product = my1 * my2;
  dump(product, "product");

  cout << "Step " << step++ << endl;
  MatrixF m_1(my1); //(copy ctor)
  dump(m_1, "m_1");

  cout << "Step " << step++ << endl;
  MatrixF m_2=m_1;  //(copy ctor)
  dump(m_2, "m_2");

  cout << "Step " << step++ << endl;
  m_2=m_1;       // op=
  dump(m_2, "m_2");
}
