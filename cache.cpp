#include <iostream>
#include <unordered_map>

#include "matrix.cpp"

using namespace std;

//! This version caches computed matrix powers for reuse

// Global cache for matrix powers
unordered_map<long long, Matrix> matrixCache;

// Function to get a matrix power with caching
Matrix getCachedMatrixPower(long long power) {
  auto it = matrixCache.find(power);
  if (it != matrixCache.end()) {
    return it->second;
  }

  Matrix base(1, 1, 1, 0);
  Matrix result = base.raiseToPower(power);

  matrixCache[power] = result;

  return result;
}

long long countFib(long long n) {
  long long min = 0;
  long long max =
      100;  // the 100th Fibonacci number is 354224848179261915075 > 2^64

  //* binary search for the largest Fibonacci number less than or equal to n
  long long res = 0;
  while (min <= max) {
    long long mid = (min + max) / 2;

    // Use cached matrix power instead of computing from scratch each time
    Matrix m = getCachedMatrixPower(mid);
    long long fib = m.getFib();

    if (fib <= n) {
      res = mid;
      min = mid + 1;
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
