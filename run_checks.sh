#!/bin/sh
# One command: sh run_checks.sh   (Python 3 only, exact integers, about 5 s)
# Expected output: see run_checks.out
cd "$(dirname "$0")"
python3 verify.py 37,27 54,51 49,45 48,33 36,28
python3 verify.py 657,869 869,873 649,658 437,652 437,651
python3 verify.py 57,69 69,73 49,58 37,52 37,51
python3 family.py
