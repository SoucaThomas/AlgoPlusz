#include <iostream>

using namespace std;

class Matrix {
 private:
  long long a, b, c, d;

 public:
  Matrix() {
    this->a = 1;
    this->b = 0;
    this->c = 0;
    this->d = 1;
  }
  Matrix(long long a, long long b, long long c, long long d) {
    this->a = a;
    this->b = b;
    this->c = c;
    this->d = d;
  }

  Matrix multiply(const Matrix& other) {
    Matrix result;
    result.a = this->a * other.a + this->b * other.c;
    result.b = this->a * other.b + this->b * other.d;
    result.c = this->c * other.a + this->d * other.c;
    result.d = this->c * other.b + this->d * other.d;
    return result;
  }

  Matrix raiseToPower(long long power) {
    if (power == 0) return Matrix();
    if (power == 1) return *this;

    Matrix half = (*this).raiseToPower(power / 2);
    if (power % 2 == 0) return half.multiply(half);
    return half.multiply(half).multiply(*this);
  }

  void print() {
    cout << this->a << " " << this->b << endl;
    cout << this->c << " " << this->d << endl;
  }

  long long getFib() { return this->a; }
};
