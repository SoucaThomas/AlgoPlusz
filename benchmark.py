#!/usr/bin/env python3
import subprocess
import time
import statistics

def time_program(program, n, iterations=100):
    """Time a program by running it multiple times."""
    times = []
    for _ in range(iterations):
        start = time.perf_counter()
        subprocess.run(['./' + program], input=str(n), text=True, 
                      capture_output=True, timeout=5)
        end = time.perf_counter()
        times.append((end - start) * 1000)  # Convert to milliseconds
    
    return statistics.mean(times), statistics.stdev(times)

# Test inputs from small to extremely large
# Using powers of 10 for clear scaling
inputs = [
    4,           # Very small
    10,          # Small
    100,         # Small-medium
    1000,        # Medium
    10000,       # Medium-large
    100000,      # Large
    1000000,     # Very large
    10000000,    # Extra large
    100000000,   # Huge
    1000000000,  # Extreme
    10000000000, # Massive
]

print("=" * 80)
print("  Fibonacci Counter - Performance Benchmark")
print("=" * 80)
print()

# Header
print(f"{'Input (n)':<12} | {'main.cpp (ms)':<15} | {'cache.cpp (ms)':<15} | {'binets.cpp (ms)':<15} | Result")
print("-" * 80)

# Run first test to get output
result_output = subprocess.run(['./binets'], input=str(4), text=True, 
                              capture_output=True)
print(f"Warming up... Results: {result_output.stdout.strip()}")

print("\nRunning benchmarks (this may take a moment)...\n")

for n in inputs:
    try:
        print(f"Testing n = {n}...", flush=True)
        
        # Adjust iterations based on input size for faster testing
        # Smaller numbers get more iterations for precision
        iterations = 100 if n < 1000000 else 50 if n < 100000000 else 20
        
        # Time each implementation
        main_mean, main_std = time_program('main', n, iterations)
        cache_mean, cache_std = time_program('cache', n, iterations)
        binets_mean, binets_std = time_program('binets', n, iterations)
        
        # Get result
        result = subprocess.run(['./binets'], input=str(n), text=True, 
                              capture_output=True)
        output = result.stdout.strip().split('\n')[-1]
        
        print(f"{n:<12} | {main_mean:>8.3f}±{main_std:<5.3f} | "
              f"{cache_mean:>8.3f}±{cache_std:<5.3f} | "
              f"{binets_mean:>8.3f}±{binets_std:<5.3f} | {output}")
    except Exception as e:
        print(f"{n:<12} | Error: {e}")
        break

print("\n" + "=" * 80)
print("Summary: Times are in milliseconds (ms)")
print("Iterations: 100 for n < 1M, 50 for n < 100M, 20 for larger inputs")
print("Lower is better!")
print("=" * 80)

