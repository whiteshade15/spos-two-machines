# Independent review: the family P(M) and the bound SPoS >= 8/7

Reviewer programs (written from scratch, no file of the reviewed project was read or run):

- `sym.py` — exact analysis over REAL M. Loads are linear forms alpha*M+beta (Fractions). Every comparison
  (2^5 makespans, min for OPT, each of the 31 decision nodes in each of 120 trees, max at the SPE leaf, min over
  orders) goes through one function; if the root of a comparison lies strictly inside the current open interval
  of M, the interval is split there and both halves plus the breakpoint are re-analysed. Breakpoints are evaluated
  exactly with set-valued SPE (all tie-breakings). Output: `sym_out.txt`.
- `brute.cpp` — exact 128-bit integer brute force, iterative fold over the 32 leaves, both tie-breaking rules,
  M = 1..2000 and 10^6, 10^9, 10^12, 10^18. Output: `brute_out.txt` (one line per M).
- `mutate.py` — 40 single-coefficient mutations (each of 20 coefficients +1 / -1). Output: `mutate_out.txt`.
- `limit.py` — exact check of the ratio. Output: `limit_out.txt`.

Tags: [P] proved by the named script, [C] cited from a source I read, [S] assumed, [G] conjectured.

## Verdict per sub-claim

1. **OPT(P(M)) = 7M+12 for all M >= 17** — confirmed. [P] `sym.py`: on the real interval (8, inf) and on (6, 8)
   OPT is the form 7M+12; at M = 8 OPT = 68 = 7*8+12. [P] `brute.cpp`: equality for every integer 6..2000 and the
   four huge M; it fails for M = 1..5 (OPT = 11, 20, 29, 38, 46).
2. **No indifferent player at any node, on or off path, in any of the 120 orders, for all M >= 17** — confirmed.
   [P] `sym.py`: on (8, inf) no decision node compares two identical forms, and no comparison has a root above 8.
   [P] `brute.cpp`: tie count 0 under both tie-breaking rules for M = 7 and every integer 9..2000 and the huge M
   (0 under one rule means the rule was never used, so there is no tie anywhere in the trees).
3. **min over 120 orders of the SPE makespan = 8M+6 for all M >= 17** — confirmed. [P] `sym.py`: form 8M+6 on
   (4, inf) (as min-SPE under tie->machine 1 on open pieces; no ties on (6,8) and (8,inf)). [P] `brute.cpp`: 8M+6 for
   every integer M >= 4 tested. 52 of the 120 orders attain the minimum for M > 8.
4. **Hence ratio (8M+6)/(7M+12) for each M >= 17, supremum 8/7, not attained by the family** — confirmed.
   [P] `limit.py`: (8M+6)/(7M+12) = 8/7 - 54/(7(7M+12)), strictly increasing, below 8/7; M=17 gives 142/131 = 1.08397,
   M=2000 gives 1.14231, M=10^12 differs from 8/7 by 54/(7(7*10^12+12)). The limit follows from the identity (hand
   algebra, one line; the script checks the identity on sample M only).
   "SPoS >= 8/7" is correct because SPoS is a supremum over instances [S: definition as given in the task; I did not
   read the paper]. The family does not show that 8/7 is attained by any instance.
5. **Claim for real M** — confirmed and sharper: [P] `sym.py` shows all three statements hold for every REAL M in
   (6, 8) and (8, inf), in particular for all real M >= 17 (times need not be integers).

## Exact failure set, integers 1..2000 [P] `brute.cpp`

Fails exactly for M in {1, 2, 3, 4, 5, 6, 8}; holds for M = 7 and every M = 9..2000 (and 10^6, 10^9, 10^12, 10^18).

| M | OPT | 7M+12 | min SPE | 8M+6 | tie nodes (tie->m1 / tie->m2) | what fails |
|---|---|---|---|---|---|---|
| 1 | 11 | 19 | 11 | 14 | 44 / 42 | all three |
| 2 | 20 | 26 | 20 | 22 | 70 / 75 | all three |
| 3 | 29 | 33 | 29 | 30 | 105 / 105 | all three |
| 4 | 38 | 40 | 38 | 38 | 63 / 63 | OPT, ties |
| 5 | 46 | 47 | 46 | 46 | 34 / 34 | OPT, ties |
| 6 | 54 | 54 | 54 | 54 | 20 / 20 | ties only (ratio 1) |
| 7 | 61 | 61 | 62 | 62 | 0 / 0 | nothing: claim holds |
| 8 | 68 | 68 | 70 | 70 | 8 / 14 | ties only; min SPE is 70 under every tie-breaking (`sym.py` point evaluation, optimistic = pessimistic = 70) |

## Task 1: logic of the author's argument

- Sufficiency of "M > max |delta beta|": correct. For a comparison of a1*M+b1 with a2*M+b2 with integer a1 != a2,
  the unique root is M* = -(b1-b2)/(a1-a2), and |M*| <= |b1-b2| since |a1-a2| >= 1. For M > |b1-b2| the sign equals
  the sign of a1-a2. With a1 = a2 the sign is the sign of b1-b2 for every M, and is a tie for every M iff b1 = b2.
- One step the summary of the argument leaves implicit and that is needed: the *set* of comparisons depends on the
  decisions already taken. It closes by induction from the leaves upward: leaf loads are forms independent of any
  decision; if all decisions below a node are M-independent for M > T, the two forms compared at the node are fixed,
  so its decision is M-independent for M > max(T, its |delta beta|). The same holds for the max at each SPE leaf and
  the min over orders, which come after the trees. So T = max |delta beta| over the comparisons met on the large-M
  path is a valid threshold. [P] `sym.py` does exactly this bookkeeping and additionally never assumes large M.
- Coverage: the argument is complete only if the max of two loads in each of the 32 assignments, the min over 32 for
  OPT, the 31 decision nodes x 120 orders, the max at each SPE outcome, the min over the 120 SPE values, and the
  test "identical forms at a decision node" are all routed through the form comparison. I cannot say whether the
  author's code does so (not read). In my program all 4022 comparisons on the final piece go through one function,
  and the largest |delta beta| with delta alpha != 0 is 16 — the same number the author reports. [P] `sym.py`
- Anything else depending on M: positivity of the times (3M-2 > 0 needs M > 2/3) and distinctness of jobs; both hold
  for M >= 17. Nothing else.
- Threshold: 17 is sufficient and not tight. The bound |M*| <= |delta beta| is lossy (|delta alpha| can exceed 1 and
  many large-|delta beta| comparisons have small or negative roots). The largest root of any comparison is exactly 8.
  The statement holds for all integers M >= 9 (and M = 7) and all real M > 8 (and 6 < M < 8). It cannot be lowered
  to "all M >= 8": at M = 8 there are indifferent players. [P] `sym.py`, `brute.cpp`

## Task 4: mutation test [P] `mutate.py`

39 of 40 single-coefficient +-1 mutations change the reported outcome (different OPT form, different SPE form, or
identical-form ties). Example asked for: (3M-2, 3M+7) -> (3M-2, 3M+6) gives 12 decision nodes that are ties for
every M. The one mutation with the same outcome is job 5's 3M -> 3M+1 (OPT 7M+12, min SPE 8M+6, no ties): the
program is not blind to it, the family has slack there. For mutations with identical-form ties the printed min SPE
is for tie->machine 1 only.

## Defects

1. The threshold 17 is conservative, not minimal (true: integers >= 9, plus 7). Not an error in the claim.
2. The argument as summarised omits the induction that fixes the set of comparisons (see Task 1). It is fillable.
3. "sup_M ... = 8/7" needs M -> infinity; no single instance of the family reaches 8/7. The claim says so.

No defect found that invalidates any sub-claim.

## Weakest point

Not the arithmetic (two independent exact programs agree) but the model: everything rests on the task's reading of
the definition — cost = final load of the chosen machine, SPE by backward induction, SPoS = sup over instances of
min over orders of SPE/OPT, n and the instance free. [S] I did not open arXiv:1611.04159, so I have not checked
that this matches the paper's Section 2, nor how the bound 8/7 compares with bounds stated there.

## What would change my mind

- A definition in the paper that differs from the one above (e.g. a different cost for a player, a fixed rather
  than best order, or a required tie-breaking rule that matters) — then the numbers answer a different question.
- An integer M >= 9 or real M > 8 with a tie or with OPT != 7M+12 or min SPE != 8M+6; `sym.py` excludes this unless
  it has a bug shared in effect with `brute.cpp` on all 1996 agreeing integers.

## Not checked

- The paper itself (definitions, known upper/lower bounds for 2 unrelated machines). Nothing here is tagged [C].
- The author's code and its comparison coverage.
- Whether SPoS for two unrelated machines exceeds 8/7 or whether the supremum is attained by some instance. [G] none offered.
- Floating point is not used anywhere; `brute.cpp` uses __int128, `sym.py` and `limit.py` use Fractions.
