#!/usr/bin/env python3
"""Mutation test: change each of the 20 coefficients by +1 / -1 and rerun the exact real-M analysis
(sym.py).  Reports the outcome on the final unbounded piece and whether it differs from the base."""
import sym
from fractions import Fraction as F
names = ["a.alpha","a.beta","b.alpha","b.beta"]
base = sym.run(sym.BASE, verbose=False)[-1]
print("BASE last piece: M >", base[0], "OPT", sym.fm(base[2]['opt']), "minSPE", sym.fm(base[2]['spe']), "ties", base[2]['ties'])
changed = same = 0
for j in range(5):
    for f in range(4):
        for d in (+1, -1):
            jobs = [[list(a), list(b)] for a, b in sym.BASE]
            jobs[j][f // 2][f % 2] += d
            jobs = [(tuple(a), tuple(b)) for a, b in jobs]
            out = sym.run(jobs, lo=F(100), verbose=False)   # domain M>100 keeps all times positive
            last = out[-1][2]
            diff = not (last['opt'] == (7,12) and last['spe'] == (8,6) and last['ties'] == 0)
            a, b = last['spe'], last['opt']
            lim = F(a[0], b[0]) if b[0] else None
            print(f"job{j+1} {names[f]} {d:+d}: last piece M>{out[-1][0]}: OPT={sym.fm(b)} minSPE={sym.fm(a)} identical-ties={last['ties']} limit ratio={lim} {'DIFFERENT' if diff else 'SAME AS BASE'}")
            changed += diff; same += (not diff)
print(f"# mutations: {changed+same}, outcome different: {changed}, same: {same}")
