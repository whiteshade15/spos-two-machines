#!/usr/bin/env python3
"""Exact check of the ratio r(M)=(8M+6)/(7M+12): identity r = 8/7 - 54/(7(7M+12)), monotone, < 8/7."""
from fractions import Fraction as F
prev = None; ok = True
for M in list(range(1, 2001)) + [10**6, 10**9, 10**12]:
    r = F(8*M+6, 7*M+12)
    ok &= (r == F(8,7) - F(54, 7*(7*M+12))) and r < F(8,7) and (prev is None or r > prev)
    prev = r
print("identity, r<8/7, strictly increasing on tested M:", ok)
for M in (7, 9, 17, 100, 2000, 10**6, 10**12):
    r = F(8*M+6, 7*M+12); print(M, r, float(r), "gap to 8/7 =", F(8,7)-r)
