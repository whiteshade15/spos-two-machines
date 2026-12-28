#!/usr/bin/env python3
"""Independent check of a 2-machine instance: for every arrival order, compute the subgame
perfect equilibrium by backward induction with exact integers, abort on any tie at any node,
and compare the best SPE makespan over all orders with the optimal makespan.
usage: verify.py a1,b1 a2,b2 ...   (a_j = time of job j on machine 1, b_j = on machine 2)"""
import sys, itertools
from fractions import Fraction
def check(jobs, verbose=False):
    n = len(jobs)
    def loads(assign):
        l = [0, 0]
        for j, m in enumerate(assign):
            l[m] += jobs[j][m]
        return l
    opt = min(max(loads(a)) for a in itertools.product((0, 1), repeat=n))
    ties = 0
    best = None
    rows = []
    for order in itertools.permutations(range(n)):
        def spe(pos, assign):
            nonlocal ties
            if pos == n:
                return tuple(assign)
            j = order[pos]
            outs = []
            for m in (0, 1):
                assign[j] = m
                leaf = spe(pos + 1, assign)
                outs.append((loads(leaf)[m], leaf))
            assign[j] = None
            if outs[0][0] == outs[1][0]:
                ties += 1
            return min(outs, key=lambda t: t[0])[1]
        leaf = spe(0, [None] * n)
        mk = max(loads(leaf))
        rows.append((order, leaf, mk))
        if best is None or mk < best:
            best = mk
    if verbose:
        for r in rows: print(r)
    return opt, best, ties, sum(1 for r in rows if r[2] == opt)
if __name__ == '__main__':
    jobs = [tuple(int(x) for x in a.split(',')) for a in sys.argv[1:]]
    opt, best, ties, nopt = check(jobs)
    print(f"jobs={jobs} OPT={opt} best_SPE_over_orders={best} ratio={Fraction(best,opt)}={best/opt:.6f} "
          f"tie_nodes={ties} orders_reaching_OPT={nopt}")
