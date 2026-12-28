# Independent adversarial review: "SPoS = 1 for two machines" (Conjecture 3 of arXiv:1611.04159) is claimed false

Reviewer programs (written from scratch for this review, nothing reused): `spe.cpp` (C++, iterative bottom-up DP over the 2^n leaves, exact 64-bit integers) and `cross.py` (Python, recursive, general number of machines, exact `Fraction`s, plus an adaptive-tree solver). Outputs: `inst1.txt`, `inst2.txt`, `perturb1.txt`, `perturb2.txt`, `perturb_scaled.txt`, `random.txt`, `cross.txt`. Literature query logs: `oa_search.txt`, `oa_fulltext.txt`, `arxiv_search.txt`, `zenodo_search.txt`.

Tags: [P] proved here by the named script; [C] cited from a source I read (passage given); [S] assumed / not read; [G] conjectured.

## 1. Verdict in one paragraph

Every number in the claim is confirmed by two independent exact implementations. Under the definitions printed in arXiv:1611.04159v4, the instance (657,869) (869,873) (649,658) (437,652) (437,651) has OPT = 1531, no tie at any of the 120 x 31 decision nodes, and the smallest SPE makespan over the 120 fixed orders is 1742; hence SPoS >= 1742/1531 > 1 for two machines and n = 5, which contradicts Conjecture 3 as printed. One sub-claim suggested in the review brief is REFUTED: the counterexample does not survive perturbing entries by +-1 at the given integer scale (see section 4); it does survive all real perturbations of sup-norm < 1/10, so it is still an open set, but a thin one.

## 2. Model check against the paper (arXiv:1611.04159v4, PDF dated 9 Sep 2020)

- [C] Player cost = final load of chosen machine: "Each job j is a player who attempts to minimize her own cost cost_j(s), that is, the load of the machine she chooses: cost_j(s) = l_{s_j}" (Sec. 2).
- [C] Social cost = makespan: "The social cost of a solution s is the makespan, that is, the maximum load among all machines" (Sec. 2). OPT: "The optimal social cost (makespan) is denoted by OPT(P)".
- [C] Sequential, full information, backward induction: "players play sequentially; they decide their strategies based on the choices of the previous players and knowing that the remaining players will play rationally. We consider a full information game." (Sec. 2).
- [C] Fixed (non-adaptive) order for SPoS: "For a fixed order sigma (a permutation) of the players, and costs P, we also write SPE(P, sigma) ..."; "SPoS = sup_{P in P_{n,m}} min_{sigma in S_n} SPE(P,sigma)/OPT(P), where sigma ranges over all permutations S_n of the n players." The adaptive variant is defined separately ("we can choose the whole structure of the tree").
- [C] Instances: "The set of all such nonnegative n x m matrices is denoted by P_{n,m}". Positive integer instances are included.
- [C] Conjecture 3 as printed: "For two machines, we conjecture that actually there is always an order which leads to the optimum: Conjecture 3. For two machines, the SPoS is 1."
- [C] Ties: "It is easy to see that a subgame-perfect equilibrium always exists and it is unique, for given tie-breaking rules"; "In the following, we do not specify the dependency on the ties"; Sec. 5: "Each player can choose any tie-breaking rule." So the paper leaves open whether Conjecture 3 is meant for worst-case, best-case or some tie-breaking. This ambiguity is irrelevant for the claimed instances because they have no tie at any node [P: spe.cpp `inst`, cross.py]; additionally my C++ computes the best SPE over ALL node-wise tie-breakings (set-valued DP) and it is also 1742 / 103 [P: spe.cpp, "best-case-tie minSPE"].
- Mismatches found: none. The claim's model (a_j on machine 1, b_j on machine 2, fixed order, backward induction, makespan) is the paper's model with m = 2.
- Possible rescues I considered and reject: (a) adaptive order - that is a different quantity, and the paper's Theorem 6 already gives 1 there; my adaptive solver gives exactly OPT (1531 and 102) for both instances, consistent with Theorem 6 [P: cross.py]. (b) Reading "SPoS is 1" as an asymptotic or approximate statement - the sentence before it says "there is always an order which leads to the optimum", which the instance contradicts exactly. (c) Journal version: [S] I could not read the Journal of Scheduling 2024 text (Springer returned HTTP 503; Crossref blocked by this session's network settings). If the journal version changed the model or dropped/modified Conjecture 3, the claim should cite the arXiv v4 wording. This is unverified.
- Consistency with the paper's theorems: Theorem 5 (SPoS <= n/2+1 = 3.5 for n = 5) is not violated (1.1378 and 1.0098) [P]. No worked example in the paper contradicts the numbers; the paper gives no two-machine instance with a computed min-over-orders value.

## 3. Recomputed numbers

Instance 1: (657,869) (869,873) (649,658) (437,652) (437,651)
- OPT = 1531 - CONFIRMED [P: spe.cpp, two methods: enumeration of 32 subsets and a load-DP; cross.py enumeration]. Optimal schedule: jobs 1,4,5 on M1 (657+437+437 = 1531), jobs 2,3 on M2 (873+658 = 1531) (hand-checkable).
- Tie nodes over all 120 trees (31 internal nodes each, on and off path): 0 - CONFIRMED [P: spe.cpp, cross.py]. Smallest cost gap at any decision node: 1.
- min over orders of SPE makespan = 1742 - CONFIRMED [P: both]. Histogram of SPE makespans over the 120 orders: 1742 x52, 1743 x20, 1955 x38, 1961 x6, 1963 x4. All 52 best orders end in the same schedule M1:{3,4,5} (1523), M2:{1,2} (1742). Example best order: 1,2,4,3,5.
- Ratio 1742/1531 = 1.13782 > 1 - CONFIRMED.

Instance 2: (37,27) (54,51) (49,45) (48,33) (36,28)
- OPT = 102 - CONFIRMED [P]. Optimal schedule: jobs 2,4 on M1 (102), jobs 1,3,5 on M2 (100).
- Tie nodes: 0 - CONFIRMED [P]. Smallest gap at any node: 1.
- min over orders = 103 - CONFIRMED [P]. Histogram: 103 x50, 105 x6, 106 x16, 111 x19, 112 x19, 121 x4, 122 x4, 123 x1, 124 x1. Best schedule: M1:{2,3} (103), M2:{1,4,5} (88).
- Ratio 103/102 = 1.0098.

## 4. Validation of my implementation

- [P: cross.py] Reproduced the paper's Theorem 2 example (eq. (10), order J1..J5, ties to M1) for eps = 1/100, 1/1000, 1/20: SPE makespan = 4 - 13 eps exactly, OPT = 1, J1's cost = 3 - 10 eps, exactly the values printed in the paper ("the optimum has cost 1, while the subgame perfect equilibrium costs 4 - 13 eps"; "the cost for J1 ... 3 - 10 eps").
- [P: cross.py] Paper's Theorem 7 example (3 machines): OPT = 4 as printed; best adaptive-tree SPE makespan = 6 - eps when ties are broken toward the higher-index machine (the paper's proof text has the last player go to M3). Side finding, not about Conjecture 3: with ties broken the other way (or optimistically) my solver reaches makespan 4 on this example, because the last job is indifferent between M1 and M3 at cost 6 - eps. So that example as printed depends on tie-breaking. I did not investigate further.
- [P: cross.py] Theorem 6 consistency: best adaptive-tree SPE equals OPT on both claimed instances (under 'any', 'low' and 'high' tie rules).
- [P: spe.cpp `random`, random.txt] For n = 1..6, 20000 random instances each with entries in [1,10^6]: best order always achieves OPT (ratio 1), Theorem 5 bound never violated, SPE < OPT never occurs. Also 2,000,000 random instances each for n = 3 (entries <= 30) and n = 4 (entries <= 40) and 300,000 for n = 5 (entries <= 60): ratio 1 every time (counting best-case tie-breaking). So the checker does not report ratio > 1 spuriously, and counterexamples are rare under uniform sampling. This is not an exhaustive statement for n <= 4.
- The C++ and Python programs agree on OPT, min-over-orders, histograms and tie counts for both instances.

## 5. Robustness attack

- REFUTED sub-claim (if anyone asserts it): "perturbing each entry by +-1 keeps the ratio > 1". [P: spe.cpp `perturb`, perturb1.txt] For instance 1, of the 20 single-entry +-1 perturbations only 5 keep min-over-orders > OPT under best-case tie-breaking; e.g. a_1 = 656 gives min SPE = OPT = 1531 even with the fixed ties-to-M1 rule. Over the full cube {-1,0,1}^10, 57849 of 59049 instances have ratio 1 (best-case ties). For instance 2: 14 of 20 singles survive; 54184 of 59049 cube points have ratio 1. All 15 failing single-entry perturbations of instance 1 have tie nodes; in 6 of them OPT is reached already under the fixed ties-to-M1 rule, in the other 9 it is reached under some other tie-breaking (my set-valued DP) but not under ties-to-M1. So at this scale the failures all involve ties, which the paper's wording does not exclude.
- What does hold: [P: argument + spe.cpp] since every decision node has gap >= 1 and a cost difference involves at most 10 entries, any real perturbation with sup-norm < 1/10 leaves every decision in every tree unchanged; the SPE schedules are then the same, min-over-orders moves by at most 5*delta and OPT by at most 5*delta, so the ratio stays > 1. Hence the set of counterexamples contains an open ball; the counterexample is not an artifact of integrality or tie-breaking. Empirical confirmation: scaling instance 1 by 11 or 100 and perturbing by {-1,0,1}^10 gives 0 instances with a tie and 0 with ratio <= 1 (min ratio 1.13750 and 1.13778); same for instance 2 scaled by 11 (min ratio 1.00801) [perturb_scaled.txt]. At scales 2, 3, 5 some cube points still reach ratio 1.
- Subset-sum coincidences exist (3 pairs for instance 1, 6 for instance 2 of an M1-subset load equal to an M2-subset load) but none occurs as a comparison at a decision node of a fixed-order tree [P: spe.cpp].

## 6. Literature search (what, where, result)

Searched on 2026-12-28:
- OpenAlex `works?search=`: exact title; "sequential price of stability scheduling"; "... unrelated machines"; "subgame perfect equilibrium machine scheduling order of players optimal"; "sequential price of anarchy unrelated machines two machines"; "sequential price of stability conjecture counterexample" (first 15 hits each). OpenAlex `filter=cites:` for the journal version (3 citing works), the 2020 conference version (1) and Chen-Xu "The Curse of Rationality" (1). OpenAlex `fulltext.search:"sequential price of stability"` (13 hits, all listed in oa_fulltext.txt).
- arXiv API: all:"sequential price of stability"; all:"sequential price of anarchy" AND scheduling; all:"subgame perfect" AND "unrelated machines".
- Zenodo API: "sequential price of stability" (0 hits); exact paper title (0 hits).
- Full texts actually read/grepped: arXiv:2009.03634 (Chen, Xu, "The curse of rationality in sequential scheduling games") - cites 1611.04159, no occurrence of "price of stability"/"SPoS"/"conjecture" [C: grep of full text]; arXiv:2512.00733 (Chen, Huang, multi-stage scheduling games) - no mention of SPoS; arXiv:2007.08726 (sequential transportation games) - defines an SPoS for a different game; arXiv:2612.01141 (Senge, "LAIF", Dec 2026) - its "sequential price of stability" item concerns the multicast network design game on a ring (arXiv:1507.04222), and the text contains no occurrence of "1611.04159", "machine scheduling games", "unrelated machines" or "subgame".
- Result: I found no prior refutation or proof of Conjecture 3. This is not proof of novelty. Not searched: Google Scholar, Semantic Scholar (rate-limited, HTTP 429 twice), Crossref (blocked), DBLP, MathSciNet/zbMATH, theses, the public repository mentioned by arXiv:2612.01141, general web search, and the other citing papers' full texts (titles only: "Coordination mechanisms for scheduling selfish jobs with favorite machines", "Equilibrium Analysis of Customer Attraction Games", "Noncooperative Supply Chain Scheduling") [S].

## 7. Weakest points of the claim

1. Fragility at the stated scale: in instance 1, 98 of the 120 trees contain a decision node whose cost gap is exactly 1; +-1 on a single entry usually destroys the counterexample. A reader who retypes one digit wrong will see ratio 1. Publishing a scaled or re-optimised instance with larger margins (or stating the open ball radius 1/10 explicitly) would help.
2. Purely computational: there is no human-readable argument why no order reaches OPT. 120 trees x 31 nodes is small enough to print as a certificate, but nobody has explained the mechanism.
3. Dependence on the arXiv v4 wording; the journal version was not read by me [S].
4. Instance 2's ratio is only 103/102; instance 1 is the stronger exhibit. Neither says anything about how large SPoS can be (the gap to the n/2+1 upper bound stays open).

## 8. What would change my mind

- A passage in the journal version (or an erratum) defining SPoS or the players' costs differently from Sec. 2 of arXiv v4 (e.g. completion-time costs, or the authority also choosing among multiple equilibria in a way that matters without ties).
- An explicit order and node-by-node backward induction for instance 1 that ends in a schedule of makespan 1531 with a strict-preference check at each node. My two programs say none exists.
- A bug common to both of my implementations; they share the author but not the code structure (bottom-up bitmask DP in C++ vs. recursive dict-based Python), and both reproduce the paper's Theorem 2 numbers exactly.

## 9. Not checked

- The Journal of Scheduling 2024 text and the 2020 conference (WINE/COCOA) text.
- Whether n = 5 is the minimum number of jobs for a counterexample (random sampling for n = 3, 4 found none; no exhaustive or LP-based search was done) [G: a counterexample needs n >= 5 - unproved].
- The largest achievable ratio for n = 5 or in general.
- No formal (Lean/Coq) verification; no hand verification of all 120 trees. Only OPT and the best SPE schedule loads were checked by hand arithmetic.
- The claimant's own code was not read or run.
