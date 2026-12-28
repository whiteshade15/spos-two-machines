# Second, independently written implementation (recursive, general m, exact Fractions).
# P[j] = tuple of processing times of job j on machines 0..m-1.
from fractions import Fraction as F
from itertools import permutations, product
from functools import lru_cache
import sys

def loads(P, assign):          # assign: dict job->machine
    m = len(P[0]); L = [F(0)]*m
    for j, i in assign.items(): L[i] += P[j][i]
    return L

def opt(P):
    n, m = len(P), len(P[0])
    return min(max(loads(P, dict(enumerate(s)))) for s in product(range(m), repeat=n))

def spe_fixed(P, order, tie='lowest'):
    """backward induction, fixed order; returns (final assignment tuple, number of tie nodes in whole tree)"""
    m = len(P[0]); ties = [0]
    def rec(k, assign):
        if k == len(order): return dict(assign)
        j = order[k]; outs = []
        for i in range(m):
            assign[j] = i; f = rec(k+1, assign); del assign[j]
            outs.append((loads(P, f)[i], i, f))
        best = min(o[0] for o in outs)
        if sum(1 for o in outs if o[0] == best) > 1: ties[0] += 1
        return [o for o in outs if o[0] == best][0][2]   # ties -> lowest machine index
    f = rec(0, {})
    return f, ties[0]

def adaptive_outcomes(P, tie='any'):
    """Set of final assignments reachable as SPE outcome of SOME adaptive tree, ties broken in any way
    (optimistic).  State = partial assignment (tuple, -1 = unassigned)."""
    n, m = len(P), len(P[0])
    @lru_cache(None)
    def A(state):
        if -1 not in state: return frozenset([state])
        res = set()
        for j in range(n):
            if state[j] != -1: continue
            kids = [A(state[:j]+(i,)+state[j+1:]) for i in range(m)]
            for combo in product(*kids):
                costs = [loads(P, dict(enumerate(combo[i])))[i] for i in range(m)]
                b = min(costs)
                idx = [i for i in range(m) if costs[i] == b]
                if tie == 'low': idx = idx[:1]
                if tie == 'high': idx = idx[-1:]
                for i in idx: res.add(combo[i])
        return frozenset(res)
    return A(tuple([-1]*n))

def mk(P, s): return max(loads(P, dict(enumerate(s))))

def report_fixed(name, P):
    n = len(P); o = opt(P); best = None; tt = 0; hist = {}
    for order in permutations(range(n)):
        f, t = spe_fixed(P, order); tt += t
        v = max(loads(P, f)); hist[v] = hist.get(v, 0)+1
        if best is None or v < best[0]: best = (v, order, f)
    print(f"{name}: OPT={o} min_order SPE={best[0]} at order {[x+1 for x in best[1]]} tie_nodes_total={tt} histogram={dict(sorted(hist.items()))} ratio={float(best[0]/o):.6f}  Thm5 bound n/2+1={n/2+1}")
    return o, best[0], tt

I1 = [(657,869),(869,873),(649,658),(437,652),(437,651)]
I2 = [(37,27),(54,51),(49,45),(48,33),(36,28)]
print("== claimed instances, fixed orders ==")
r1 = report_fixed("instance1", [tuple(map(F,p)) for p in I1]); assert r1 == (1531,1742,0)
r2 = report_fixed("instance2", [tuple(map(F,p)) for p in I2]); assert r2 == (102,103,0)

print("== paper example: proof of Theorem 2, eq. (10), order J1..J5, ties -> M1 ==")
for e in [F(1,100), F(1,1000), F(1,20)]:
    P = [(3-11*e, e), (e, 2-9*e), (e, 2-8*e), (1-2*e, 1-2*e), (2-8*e, 1-2*e)]
    f, t = spe_fixed(P, list(range(5)))
    L = loads(P, f)
    print(f" eps={e}: SPE assignment (job->machine) {[f[j]+1 for j in range(5)]} loads {L} makespan {max(L)} ; paper says 4-13eps = {4-13*e} ; OPT={opt(P)} (paper: 1); J1 cost {L[f[0]]} (paper: 3-10eps={3-10*e}); tie nodes {t}")
    if e <= F(1,100): assert max(L) == 4-13*e and opt(P) == 1

print("== paper example: Theorem 7 (3 machines, adaptive SPoS >= 3/2) ==")
for e in [F(1,100)]:
    P = [(4-e, 4, 6), (2, 3, 6-e), (2, 3, 6-e)]
    for tie in ('any', 'low', 'high'):
        outs = adaptive_outcomes(P, tie)
        b = min(mk(P, s) for s in outs)
        print(f" eps={e}: tie rule '{tie}': OPT={opt(P)} (paper: 4); best adaptive-tree SPE makespan={b} (paper: 6-eps={6-e}); ratio {float(b/opt(P)):.4f}")
    assert opt(P) == 4
    # also fixed orders
    print("  fixed orders:", sorted(set(max(loads(P, spe_fixed(P, o)[0])) for o in permutations(range(3)))))

print("== Theorem 6 check: adaptive SPoS on 2 machines should reach OPT on the claimed instances ==")
for name, I in (("instance1", I1), ("instance2", I2)):
    P = [tuple(map(F,p)) for p in I]
    outs = adaptive_outcomes(P); b = min(mk(P, s) for s in outs)
    print(f" {name}: OPT={opt(P)} best adaptive-tree SPE makespan={b}  (#reachable outcomes {len(outs)})")
    assert b == opt(P)
    for tie in ('low', 'high'):
        print(f"   tie rule '{tie}': best adaptive-tree SPE makespan={min(mk(P, s) for s in adaptive_outcomes(P, tie))}")
