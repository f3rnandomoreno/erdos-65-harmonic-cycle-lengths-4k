#!/bin/sh
# Reproduce the finite computation of Section 8 (about half a minute in total).
set -e
c++ -O2 -o verify_range verify_range.cpp
c++ -O2 -o range_check range_check.cpp
./verify_range 3 320 1 > out_verify_range.txt
./range_check 3 320 1 > out_range_check.txt
tail -1 out_verify_range.txt
tail -1 out_range_check.txt
# Optional, slower (a few minutes): the Python version with exact fractions for B_k, k <= 60.
# python3 verify_range.py 3 60 1
