#!/bin/bash

echo "=== Fibonacci Counter Performance Comparison ==="
echo ""

# Test with different inputs
inputs=(4 100 1000 100000 300000 1000000)

for n in "${inputs[@]}"; do
    echo "Testing with n = $n:"
    echo "  Original: $(echo $n | ./main | tail -n 1)"
    echo "  Cached:   $(echo $n | ./cache | tail -n 1)"
    echo "  Binet's:  $(echo $n | ./binets | tail -n 1)"
    echo ""
done