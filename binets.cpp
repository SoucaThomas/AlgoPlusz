#include <cmath>
#include <iostream>

#include "matrix.cpp"

using namespace std;

//! Binet's formula: F(n) ≈ φⁿ / √5 where φ = (1 + √5) / 2
//! Solving for n: n ≈ (ln(F(n)) + ln(√5)) / ln(φ)
long long countFib(long long n) {
  if (n < 0) return 0;
  if (n == 0) return 1;  // F(0) = 0

  double phi = (1.0 + sqrt(5.0)) / 2.0;

  double estimated_max = (log(n) + log(sqrt(5.0))) / log(phi);

  long long max = min((long long)estimated_max + 5, 100LL);
  long long min_idx = 0;

  Matrix base(1, 1, 1, 0);

  long long res = 0;

  //* binary search for the largest Fibonacci number less than n
  while (min_idx <= max) {
    long long mid = (min_idx + max) / 2;
    Matrix m = base.raiseToPower(mid);
    long long fib = m.getFib();

    if (fib <= n) {
      res = mid;
      min_idx = mid + 1;
    } else {
      max = mid - 1;
    }
  }

  return res + 1;
}

int main() {
  long long n;

  cout << "Add meg a szamot: ";
  cin >> n;

  cout << endl << n << "-ig " << countFib(n) << " Fibonacci szam van" << endl;

  return 0;
}
