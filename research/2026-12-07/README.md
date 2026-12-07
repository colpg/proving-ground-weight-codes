# Searching for 39 words (7 December 2026)

**No 39-word witness and no unrestricted impossibility proof.** What we can give the next solver is an inequivalent 38-word seed, an exact local obstruction, and two families to avoid. These are computed restrictions, not claims of new best bounds or accepted subtheorems of the 39-word problem.

## Two seeds at 38

[William Echols](https://arxiv.org/abs/2608.13906) established the lower bound. [His binary list, pinned](https://github.com/williamechols/cwc-seeded-tabu-search/blob/4f0bf18b094fb15c3634001ea8aed847e8353d1c/codes/29_14_13_38.txt) and [our alternate](alternate-38.txt) share exactly 26 words. We kept the rows in the 13 disjoint pairs of the published code, enumerated possible extra rows, and selected a different 12 by clique search. The alternate uses decimal masks and retains attribution to Echols for the shared rows ([notice](../../reference/ECHOLS-LICENSE)). This does not improve his bound.

| Pair distance | 14 | 16 | 18 | 26 |
|---|---:|---:|---:|---:|
| Echols, 38 | 585 | 53 | 52 | 13 |
| Alternate, 38 | 606 | 24 | 60 | 13 |

Each row totals 703 pairs. A permutation of coordinates or words, or flipping the same coordinates in every word, preserves these counts. Thus the seeds are inequivalent. To verify them without dependencies, from this directory:

```sh
curl -fsSLo incumbent.txt https://raw.githubusercontent.com/williamechols/cwc-seeded-tabu-search/4f0bf18b094fb15c3634001ea8aed847e8353d1c/codes/29_14_13_38.txt
python3 verify.py --incumbent incumbent.txt
```

## How far from the published code?

Every weight-13 mask was enumerated (67,863,915). For each new word, save the set of original rows it conflicts with (intersection >6), if this set has size at most the deletion budget. For each deleted subset of size d, the writable candidates are precisely the buckets indexed by its submasks. A (d+1)-clique in that pool is equivalent to a 39-word code with those 38−d original rows retained. Original rows are excluded from the new-word pool; cancel retained rows first. This test found none for every d from zero through eight. At d=8 it visited 48,903,492 deletion subsets, with at most 384 candidate words in any one pool. A successful construction must therefore drop **at least nine** original rows (in the given labeling).

```sh
g++ -O3 -mpopcnt -std=c++20 exchanges.cpp -o exchanges
./exchanges 3 < incumbent.txt   # quick control: 8,436 three-row subsets
./exchanges 8 < incumbent.txt   # full run; minutes rather than seconds
```

## What if the 13 disjoint pairs are retained?

The 26 rows have bit 28 clear. Their 3,187 admissible additional words divide into 3,003 ordinary words and 184 exceptions. An ordinary word uses bit 28 and both coordinates of each of six of the fourteen pairs (i,14+i), zero-based. Two such words are compatible only when their six-subsets meet in at most two points. There can be at most **seven** ordinary words: for p such six-subsets with point degrees d_i, Cauchy gives (6p)²/14 ≤ Σd_i² ≤ 6p + 2p(p−1), hence p ≤ 7. Thus any putative 13-word completion needs 6–13 exceptions.

`mixed.cpp` branches on the exception clique and intersects its ordinary compatibility sets. A greedy proper coloring of each remaining compatibility graph gives an upper bound for pruning. Splitting the exception count into 6–8 and 9–13 covers all possible completions; both returned zero. The alternate and original prove the optimum containing these 26 rows is **exactly 38**. This also held on dropping the last core row in the source order (zero-based row 27); that single tested 25-row core is not every 25-row subset.

```sh
g++ -O3 -mpopcnt -std=c++20 core_pool.cpp -o core_pool
g++ -O3 -mpopcnt -std=c++20 mixed.cpp -o mixed
./core_pool < incumbent.txt > extras.txt
./mixed 6 8 13 low < extras.txt
./mixed 9 13 13 high < extras.txt
./mixed 12 12 12 alternate < extras.txt  # positive control, writes the 12 extras
```

## Full 29-cycles

Among the 2,340,135 weight-13 binary necklaces on 29 points, 4,088 representatives have mutually compatible translates. Multiplication of coordinates by a nonzero residue modulo 29 reduces these to 146 cases. Checking all candidate necklaces against each seed orbit found **no admissible additional word**, even if it need not bring its own orbit. Testing one word per candidate necklace suffices because the seed itself is invariant under rotations. A 39-word answer cannot contain a full orbit of size 29 under a 29-cycle. This does not exclude partial orbits or different automorphisms.

```sh
g++ -O3 -mpopcnt -std=c++20 cyclic29.cpp -o cyclic29
./cyclic29
```

## All normalized order-28 Hadamard cores on 27 points

Normalize one row and one column of a Hadamard matrix of order 28 and remove them. Using the size-13 blocks gives a symmetric 2-(27,13,6) design. Embed all 27 blocks in 29 coordinates by leaving two fresh coordinates unused. How far can this core grow?

Any additional row must use both fresh coordinates. For its t points in the original design, the 27 intersection sizes i have Σi=13t and Σi(i−1)=6t(t−1). As i ≤ 6, the second sum is at most 5Σi, so t ≤ 11. Weight 13 then forces t=11. Two additions are compatible precisely when their eleven-subsets intersect in at most four points.

Using [Brendan McKay’s catalogue](https://users.cecs.anu.edu.au/~bdm/data/hadamard.html), we tested all 487 representatives, all 28 choices of row and all 28 choices of column: **381,808 normalizations** (not necessarily nonisomorphic). For each, the program enumerates all eligible eleven-subsets and searches their compatibility graph for a clique larger than nine. It checks all choices of removed column together: for a candidate eleven-set, its intersection k with each row difference fixes the allowed side of the removed column when k ≤ 4 or k ≥ 7. The candidate pool never exceeded 351; there were zero buffer overflows. None allowed ten additions. [The 36-word Paley example](paley-36.txt) attains nine; its first 27 rows form the core. Hence the maximum over this construction is 36, not a bound on other codes.

Optional replay with NVIDIA CUDA (replace the architecture as appropriate; do not disable assertions):

```sh
curl -fsSLo had28.txt https://users.cecs.anu.edu.au/~bdm/data/hadamard/had28.txt
sha256sum had28.txt  # 7a3b65e797cf9248b11407f38f82fdbbf20b4689e20f73e0b4865855d6ce7562
nvcc -O3 -std=c++17 -arch=sm_86 hadamard.cu -o hadamard
./hadamard 0 0 487 28
```

For the next search, release more of the paired core or use a different seed. None of these computations supports submitting a negative answer to the unrestricted problem.
