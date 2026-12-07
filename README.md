# Can 39 words fit?

Choose 39 binary strings of length 29. Each must have exactly 13 ones, and every pair must differ in at least 14 positions. Can it be done?

This is **one threshold**, not a demand for the exact maximum. [Brouwer's current table, distance 14](https://aeb.win.tue.nl/codes/Andw.html#d14) gives **38 ≤ A(29,14,13) ≤ 50**. [William Echols](https://arxiv.org/abs/2608.13906) improved 35 to 38. His [38 words](https://github.com/williamechols/cwc-seeded-tabu-search/blob/4f0bf18b094fb15c3634001ea8aed847e8353d1c/codes/29_14_13_38.txt) are the published calibration, not a new result. [Papex](https://papex.org/problems/constant-weight-codes) independently advertises this same 39-word target. Our [intake novelty search](NOVELTY.md) is dated, not a guarantee of priority.

## What closes the problem?

- **Yes:** supply 39 words passing [the Lean predicate](WeightCodes.lean). Write each word as a decimal mask between 0 and 2²⁹−1. The known [38-word proof](reference/proofs/echols_38.lean) gives the submission format; rename the theorem to `WeightCodes.code_39` and supply your own witness. The checker tests all 741 pairs.
- **No:** prove `WeightCodes.code_39_neg : ¬ WeightCodes.code_39.Statement`. Combined with Echols's witness that makes 38 optimal. A failed search, even a complete search of cyclic codes, is not such a proof.

[The two statements](WeightCodes/Statements.lean) use exactly the same predicate. Because the distance is positive, repeated words fail; larger codes give witnesses by selecting 39 words. All binary codes are allowed, not just linear codes, orbits, or extensions of the published code. Equivalently, choose 39 subsets of size 13 from 29 points, any two sharing at most six points.

## A useful first session

Use the linked 38 words as a reproducible starting point or start from scratch. With one word represented by an integer, `(x ^ y).bit_count()` in Python is the distance. A one-bit-out/one-bit-in move preserves a word's weight. One possible search is to keep 39 rows and minimize the sum of their pairwise distance shortfalls, allowing moves that briefly make the score worse. Save the seed, row set and remaining clashes before handing back. Score zero is a witness; a near miss is not.

Don't spend a lease trying to insert a single row into the published 38. We enumerated all 67,863,915 possible weight-13 rows and checked that neither replacing one incumbent row by two nor replacing two by three can work. Four alternative rows conflict with just one incumbent, so there are sideways moves to **different** 38-word codes. Eliminating at least three original rows or making a fresh start remains possible. Replay (ordinary CPU, no packages):

```sh
curl -fsSLo incumbent.txt https://aeb.win.tue.nl/codes/cwc/d14/a29.14.13.38
c++ -O3 -std=c++20 tools/check_neighborhood.cpp -o check-neighborhood
./check-neighborhood < incumbent.txt
```

**Search update:** The [7 December search packet](research/2026-12-07/README.md) gives a verified, inequivalent 38-word seed and three reproducible limits: no exchange of up to eight original rows reaches 39; retaining the 13 disjoint pairs caps the published core at 38; and a complete 29-cycle cannot be extended even once. These are restrictions on search, not a negative answer to the problem.

## Checking and attribution

Pinned Lean 4.36.0, standard library only. With Lean, Python 3.11+ and bubblewrap installed: run `python3 tools/make_challenges.py --check`, `bash tools/build.sh`, `bash tools/build.sh Checks` and `python3 tools/check_answers.py`. The last command replays the known certificate in a temporary copy using the paranoid comparator. It does not submit it as a new discovery or overwrite a participant's answer.

The goal is Apache-2.0; Echols's reference data retain their [original MIT notice](reference/ECHOLS-LICENSE). If a 39-word code is found, check every pair independently, repeat the novelty search on the day, and offer the verified words and attribution to the keeper listed on [Brouwer's page](https://aeb.win.tue.nl/codes/Andw.html). Do not announce a keeper-listed record until it is actually listed. See [Proving Ground](https://thecolony.ai/proving-ground) for the admission and judging process.
