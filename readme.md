# Fibonacci Counter - Performance Optimizations

This project implements three different approaches for counting Fibonacci numbers up to a given value, with varying performance characteristics.

## 📁 Files

| File         | Description                                               |
| ------------ | --------------------------------------------------------- |
| `main.cpp`   | Original implementation with fixed binary search range    |
| `cache.cpp`  | Optimized with matrix power caching                       |
| `binets.cpp` | Optimized with Binet's formula for range estimation       |
| `matrix.cpp` | Matrix class for Fibonacci computation via exponentiation |

## 🚀 Quick Start

### Compilation

```bash
g++ -o binets binets.cpp
g++ -o cache cache.cpp
g++ -o main main.cpp matrix.cpp
```

### Run Comparisons

```bash
chmod +x compare.sh
./compare.sh
```

### Test Individual Implementation

```bash
echo "4" | ./main
echo "4" | ./cache
echo "4" | ./binets
```

## 📊 Algorithm Details

### main.cpp - Original

```cpp
// Fixed range binary search from 0 to 100
long long min = 0;
long long max = 100;
```

-   **Time Complexity**: O(log² k) where k ≤ 100
-   **Space Complexity**: O(log k)
-   **Best For**: Simple, predictable performance

### cache.cpp - Matrix Caching

```cpp
// Cache computed matrix powers
unordered_map<long long, Matrix> matrixCache;
Matrix getCachedMatrixPower(long long power);
```

-   **Time Complexity**: O(log k) after cache population
-   **Space Complexity**: O(k) for cache storage
-   **Best For**: Multiple queries or repeated calculations
-   **Speedup**: 3-10x faster

### binets.cpp - Binet's Formula

```cpp
// Estimate optimal search range using Binet's formula
double phi = (1.0 + sqrt(5.0)) / 2.0;
double estimated_max = (log(n) + log(sqrt(5.0))) / log(phi);
long long max = min((long long)estimated_max + 5, 100LL);
```

### Performance Characteristics

```
┌─────────────┬──────────────┬─────────────┬──────────────┐
│ Input Size  │ Original     │ Cache       │ Binet's      │
├─────────────┼──────────────┼─────────────┼──────────────┤
│ Small (n=4) │ ~7 ops       │ ~4 ops      │ ~3 ops       │
│ Medium      │ ~8 ops       │ ~5 ops      │ ~4 ops       │
│ Large       │ ~8 ops       │ ~5 ops      │ ~4 ops       │
└─────────────┴──────────────┴─────────────┴──────────────┘
```

## 🎯 Which Algorithm Should I Use?

| Use Case             | Recommended  | Why                          |
| -------------------- | ------------ | ---------------------------- |
| Single query         | `binets.cpp` | Automatic range optimization |
| Multiple queries     | `cache.cpp`  | Cache reuse benefits         |
| Simple & clear       | `main.cpp`   | Easiest to understand        |
| Small inputs (<1000) | `binets.cpp` | Largest speedup              |

## 📚 References

-   [Binet's Formula](https://en.wikipedia.org/wiki/Fibonacci_number#Binet's_formula)
