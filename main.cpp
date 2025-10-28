#include <iostream>

#include "matrix.cpp"

using namespace std;

long long countFib(long long n) {
  long long min = 0;
  long long max =
      100;  // the 100th Fibonacci number is 354224848179261915075 > 2^64

  //* binary search for the largest Fibonacci number less than n
  long long res = 0;
  while (min <= max) {
    long long mid = (min + max) / 2;
    Matrix base(1, 1, 1, 0);
    Matrix m = base.raiseToPower(mid);
    long long fib = m.getFib();
    if (fib < n) {
      res = mid;
      min = mid + 1;
    } else {
      max = mid - 1;
    }
  }
  return res + 1;
}

int main() {
  int n;

  cout << "Add meg a szamot: ";
  cin >> n;

  cout << endl << n << "-ig " << countFib(n) << " Fibonacci szam van" << endl;
}