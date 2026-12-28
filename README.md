# The sequential price of stability on two unrelated machines is at least 8/7

Cyrus White (whiteshade15)

**Result.** Conjecture 3 of Chen, Giessler, Mamageishvili, Mihalák and Penna, "Sequential Solutions in Machine Scheduling Games" (arXiv:1611.04159v4), says that for two unrelated machines the sequential price of stability (SPoS) is 1: for every instance some arrival order of the jobs leads, in the subgame perfect equilibrium, to a schedule of optimal makespan. This is false. There is an instance with 5 jobs in which none of the 120 arrival orders reaches the optimum, and a family of 5-job instances whose ratio tends to 8/7. So

    8/7 <= SPoS (two machines) <= n/2 + 1,

where the upper bound is Theorem 5 of the same paper.

## Model

There are n jobs and 2 machines; job j takes time a_j on machine 1 and b_j on machine 2. Jobs are players. They arrive in a fixed order sigma and each chooses a machine, knowing the earlier choices and all processing times. The cost of a player is the final load of the machine she chose. SPE(P, sigma) is the makespan of the subgame perfect equilibrium (backward induction), OPT(P) is the least makespan over the 2^n assignments, and

    SPoS = sup over P of  min over sigma of  SPE(P, sigma) / OPT(P).

This is Section 2 of the paper. The paper lets players use arbitrary public tie-breaking rules. In every instance below no player is ever indifferent, at any node of any of the 120 game trees, so the equilibrium is unique and no tie-breaking rule matters.

## The counterexamples

Jobs are written (a_j, b_j).

1. **Small instance.** (37,27) (54,51) (49,45) (48,33) (36,28). OPT = 102 (jobs 2, 4 on machine 1 with load 102; jobs 1, 3, 5 on machine 2 with load 100). The best equilibrium over the 120 orders has makespan 103. Ratio 103/102.

2. **Family.** For every integer M >= 17:

       (3M+6, 4M+1)  (4M+1, 4M+5)  (3M-2, 3M+7)  (2M+3, 3M+1)  (2M+3, 3M)

   OPT = 7M+12 and the best equilibrium over the 120 orders has makespan 8M+6. The ratio (8M+6)/(7M+12) increases with M and tends to 8/7 without reaching it. For example M = 17 gives 142/131 and M = 217 gives 1742/1531 = 1.1378.

The family is a perturbation of (3,4) (4,4) (3,3) (2,3) (2,3), which itself has ties and, with ties broken towards machine 1, an optimal order.

**Margins.** In the instances as written the smallest gap between the two options of a player is 1, so changing one entry by 1 can create a tie and restore an optimal order. Each comparison involves at most 10 entries, so any real perturbation of every entry by less than 1/10 keeps all decisions. To get a wider margin, multiply an instance by a constant: the counterexamples form an open set of instances.

## Checking

    sh run_checks.sh

needs only Python 3, uses exact integers and takes a few seconds. Expected output is in `run_checks.out`.

- `verify.py` takes an instance, runs backward induction for each of the n! orders, counts tie nodes, and compares the best equilibrium makespan with OPT.
- `family.py` does the same for the family with every load kept as a linear form aM+b. A comparison of two forms with different a is decided by a once M exceeds the difference of the b's; the script reports the largest such difference (16), so its output holds for all integers M > 16.
- `review/` holds two programs written separately by a reviewer who did not see the files above (`spe.cpp`: dynamic programming over the 2^n leaves; `cross.py`: exact fractions) and the review report. They confirm the numbers of instance 1 and of M = 217, reproduce the example of Theorem 2 of the paper, and check that the adaptive variant reaches OPT on these instances, as Theorem 6 of the paper says it must.
- `review-family/` holds a second separate review, of the family only (`sym.py`: exact symbolic proof over real M, splitting the M-axis at every comparison root; `brute.cpp`: every integer M from 1 to 2000 and a few huge values). It confirms the claim for all integers M >= 17. It also finds that the threshold is not tight: the statement holds for M = 7 and every integer M >= 9, and for all real M > 8; M = 8 has ties. The argument of `family.py` uses, implicitly, an induction from the leaves upward: the comparisons made at a node are the same for all M once the decisions below it are.
- `search/` holds the local searches that found the instances. They are not needed for the proof.

## What is not claimed

- Novelty is not established. On 28 December 2026 nothing was found in OpenAlex (phrase search and works citing the arXiv, conference and journal versions), the arXiv API and Zenodo. The journal version (Journal of Scheduling, 2024, doi:10.1007/s10951-024-00810-3) could not be read; the statement used here is that of arXiv v4, the authors' latest version.
- Nothing is proved for n <= 4. Random and local searches found no counterexample with 4 jobs or fewer.
- 8/7 is not claimed to be the value of SPoS, nor the best ratio for 5 jobs. Ten minutes of local search with 6 and 7 jobs did not exceed 8/7. Whether SPoS for two machines is bounded by a constant stays open.
- The result is computational: there is no short human argument here for why no order works.

## How it was found

Uniformly random instances almost always have an optimal order. A local search that minimises the number of arrival orders reaching the optimum gets to zero for 5 jobs within two minutes; a second local search maximising the ratio then exposed the pattern behind the family. The question is listed as open in the Boundless Research catalogue (CS-J-MECH-0090, 28 December 2026). This work was done with AI assistance (Claude).

## Licence

MIT, see `LICENSE`.
