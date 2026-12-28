#!/usr/bin/env python3
"""Symbolic check of the family P(M), M integer:
   jobs (machine1, machine2): (3M+6,4M+1) (4M+1,4M+5) (3M-2,3M+7) (2M+3,3M+1) (2M+3,3M)
Every quantity is a linear form a*M+b stored as (a,b). Two forms with different a differ by at
least M-|b1-b2| in the right direction once M > |b1-b2|; the script records the largest |b1-b2|
met in such a comparison (BOUND). For every integer M > BOUND all comparisons made here are
valid, so the output (OPT, SPE makespan of each of the 120 orders, no tie) holds for all such M."""
import itertools
JOBS = [((3,6),(4,1)), ((4,1),(4,5)), ((3,-2),(3,7)), ((2,3),(3,1)), ((2,3),(3,0))]
n = len(JOBS); BOUND = 0; TIES = 0
def add(x, y): return (x[0]+y[0], x[1]+y[1])
def less(x, y, node=False):
    """x < y for all M > BOUND ; an equality at a game-tree node is counted as a tie"""
    global BOUND, TIES
    if x == y:
        if node: TIES += 1
        return False
    if x[0] != y[0]:
        BOUND = max(BOUND, abs(x[1]-y[1])); return x[0] < y[0]
    return x[1] < y[1]
def mx(x, y): return y if less(x, y) else x
def loads(assign):
    l = [(0,0), (0,0)]
    for j, m in enumerate(assign): l[m] = add(l[m], JOBS[j][m])
    return l
def makespan(assign):
    l = loads(assign); return l[0] if l[0] == l[1] else mx(l[0], l[1])
opt = None
for a in itertools.product((0,1), repeat=n):
    v = makespan(a)
    if opt is None or less(v, opt): opt = v
best = None; nopt = 0
for order in itertools.permutations(range(n)):
    def spe(pos, assign):
        if pos == n: return tuple(assign)
        j = order[pos]; outs = []
        for m in (0, 1):
            assign[j] = m; leaf = spe(pos+1, assign); outs.append((loads(leaf)[m], leaf))
        assign[j] = None
        return outs[0][1] if less(outs[0][0], outs[1][0], True) else outs[1][1]
    v = makespan(spe(0, [None]*n))
    if v == opt: nopt += 1
    if best is None or less(v, best): best = v
print(f"OPT = {opt[0]}M+{opt[1]} ; best SPE over 120 orders = {best[0]}M+{best[1]} ; "
      f"orders reaching OPT = {nopt} ; tie nodes in the 120 game trees = {TIES} ; valid for all integers M > {BOUND}")
