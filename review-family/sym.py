#!/usr/bin/env python3
"""Exact piecewise-in-M analysis of the family P(M) over REAL M, by interval splitting.
Loads are linear forms (alpha,beta) = alpha*M+beta with Fraction coefficients.
Every comparison (decision nodes, max of two loads, min for OPT, min over orders) goes
through cmp_forms; if the comparison's root lies strictly inside the current open interval,
the interval is split there.  Breakpoints are then evaluated exactly with set-valued SPE."""
import sys, itertools
from fractions import Fraction as F
INF = None
BASE = [((3,6),(4,1)), ((4,1),(4,5)), ((3,-2),(3,7)), ((2,3),(3,1)), ((2,3),(3,0))]

class Split(Exception):
    def __init__(s, r): s.r = r

class Ctx:
    def __init__(s, lo, hi):
        s.lo, s.hi = lo, hi
        s.t = lo + 1 if hi is INF else (lo + hi) / 2
        s.ncmp = 0; s.maxdb = 0; s.maxroot = None; s.ident = 0
    def cmp(s, x, y):
        """sign of x-y on the whole open interval (lo,hi); 0 only if identical forms"""
        s.ncmp += 1
        da, db = x[0]-y[0], x[1]-y[1]
        if da == 0:
            return (db > 0) - (db < 0)
        r = -db / da
        if r > s.lo and (s.hi is INF or r < s.hi):
            raise Split(r)
        s.maxdb = max(s.maxdb, abs(db))
        if s.maxroot is None or r > s.maxroot: s.maxroot = r
        v = da * s.t + db
        return (v > 0) - (v < 0)

def add(x, y): return (x[0]+y[0], x[1]+y[1])

def analyse(jobs, lo, hi):
    c = Ctx(lo, hi)
    n = len(jobs)
    def mx(x, y): return x if c.cmp(x, y) >= 0 else y
    # OPT
    opt = None
    for mask in range(1 << n):
        l1 = (F(0), F(0)); l2 = (F(0), F(0))
        for j in range(n):
            if mask >> j & 1: l2 = add(l2, jobs[j][1])
            else: l1 = add(l1, jobs[j][0])
        m = mx(l1, l2)
        if opt is None or c.cmp(m, opt) < 0: opt = m
    ties = 0
    best = None; nbest = 0; allspe = {}
    for perm in itertools.permutations(range(n)):
        tie_here = [0]
        def node(k, l1, l2):
            if k == n: return (l1, l2)
            j = perm[k]
            r1 = node(k+1, add(l1, jobs[j][0]), l2)
            r2 = node(k+1, l1, add(l2, jobs[j][1]))
            s = c.cmp(r1[0], r2[1])
            if s == 0: tie_here[0] += 1
            return r1 if s <= 0 else r2
        r = node(0, (F(0),F(0)), (F(0),F(0)))
        ties += tie_here[0]
        m = mx(r[0], r[1])
        allspe[perm] = m
        if best is None: best, nbest = m, 1
        else:
            s = c.cmp(m, best)
            if s < 0: best, nbest = m, 1
            elif s == 0: nbest += 1
    return dict(opt=opt, spe=best, nbest=nbest, ties=ties, ncmp=c.ncmp, maxdb=c.maxdb, maxroot=c.maxroot,
                argmin=[p for p in allspe if allspe[p] == best])

def pieces(jobs, lo, hi, out):
    try:
        out.append((lo, hi, analyse(jobs, lo, hi)))
    except Split as e:
        pieces(jobs, lo, e.r, out)
        out.append((e.r, e.r, point(jobs, e.r)))
        pieces(jobs, e.r, hi, out)

def point(jobs, M):
    """exact evaluation at one M, set-valued SPE (all tie-breakings)"""
    n = len(jobs)
    t = [(a[0]*M+a[1], b[0]*M+b[1]) for a, b in jobs]
    opt = min(max(sum(t[j][0] for j in range(n) if not mask>>j&1), sum(t[j][1] for j in range(n) if mask>>j&1)) for mask in range(1<<n))
    ties = 0; lo_ = None; hi_ = None
    for perm in itertools.permutations(range(n)):
        cnt = [0]
        def node(k, l1, l2):
            if k == n: return {(l1, l2)}
            j = perm[k]
            S1 = node(k+1, l1+t[j][0], l2); S2 = node(k+1, l1, l2+t[j][1])
            res = set(); tie = False
            for o1 in S1:
                for o2 in S2:
                    if o1[0] < o2[1]: res.add(o1)
                    elif o1[0] > o2[1]: res.add(o2)
                    else: res.add(o1); res.add(o2); tie = True
            if tie: cnt[0] += 1
            return res
        S = node(0, F(0), F(0))
        ties += cnt[0]
        ms = [max(o) for o in S]
        a, b = min(ms), max(ms)       # optimistic / pessimistic tie-breaking for this order
        lo_ = a if lo_ is None else min(lo_, a)
        hi_ = b if hi_ is None else min(hi_, b)
    return dict(opt=opt, spe_optimistic=lo_, spe_pessimistic=hi_, ties=ties, point=True)

def fm(x):
    def q(v): return str(v.numerator) if v.denominator == 1 else f"{v.numerator}/{v.denominator}"
    return f"{q(x[0])}*M{'+' if x[1]>=0 else ''}{q(x[1])}"

def run(jobs, lo=F(2,3), verbose=True, label=""):
    jobs = [((F(a[0]),F(a[1])),(F(b[0]),F(b[1]))) for a,b in jobs]
    out = []; pieces(jobs, lo, INF, out)
    if verbose:
        print(f"== {label} jobs={[(fm(a),fm(b)) for a,b in jobs]}  domain M>{lo}")
        prev = None
        for lo_, hi_, d in out:
            if d.get('point'):
                ok = d['opt'] == 7*lo_+12 and d['spe_optimistic'] == 8*lo_+6 == d['spe_pessimistic'] and d['ties'] == 0
                print(f"  M={lo_} (~{float(lo_):.4f}): OPT={d['opt']} SPEmin(opt/pess tie-break)={d['spe_optimistic']}/{d['spe_pessimistic']} tie_nodes={d['ties']} claim_holds={ok}")
            else:
                ok = d['opt'] == (7,12) and d['spe'] == (8,6) and d['ties'] == 0
                print(f"  ({lo_}, {'inf' if hi_ is INF else hi_}): OPT={fm(d['opt'])} minSPE={fm(d['spe'])} identical-tie nodes={d['ties']} #orders at min={d['nbest']} cmps={d['ncmp']} max|dbeta|(dalpha!=0)={d['maxdb']} largest root={d['maxroot']} claim_holds={ok}")
    return out

if __name__ == "__main__":
    out = run(BASE, label="BASE FAMILY")
    last = out[-1]
    print("LAST PIECE:", last[0], "to inf:", {k:(fm(v) if k in('opt','spe') else v) for k,v in last[2].items() if k!='argmin'})
    print("orders achieving min on last piece (0-based job indices):", last[2]['argmin'])
    # smallest real threshold T such that claim holds for all real M>T
    T = None
    for lo_, hi_, d in reversed(out):
        if d.get('point'):
            ok = d['opt'] == 7*lo_+12 and d['spe_optimistic'] == 8*lo_+6 == d['spe_pessimistic'] and d['ties'] == 0
        else:
            ok = d['opt'] == (7,12) and d['spe'] == (8,6) and d['ties'] == 0
        if not ok: T = (lo_, hi_); break
    print("last piece where claim FAILS (real M):", T)
