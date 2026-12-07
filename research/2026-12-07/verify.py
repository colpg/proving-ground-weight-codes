"""Independent certificate checks. Plain Python, no solver or Lean installation."""
from collections import Counter
from itertools import combinations
from pathlib import Path
import argparse

def distances(words):
    if len(set(words)) != len(words):
        raise ValueError("Repeated word")
    if any(not 0 <= x < 2**29 or x.bit_count() != 13 for x in words):
        raise ValueError("Wrong length or weight")
    hist = Counter((a ^ b).bit_count() for a,b in combinations(words,2))
    if min(hist, default=14) < 14:
        raise ValueError(f"Invalid distance distribution: {hist}")
    return dict(sorted(hist.items()))

def check(path, expected, hist):
    words = [int(row) for row in path.read_text().split()]
    assert len(words) == expected and distances(words) == hist
    print(path.name, len(words), distances(words))
    return words

if __name__ == "__main__":
    p = argparse.ArgumentParser()
    p.add_argument("--incumbent", type=Path, help="1 binary word per line, in Echols's published order")
    args = p.parse_args()
    here = Path(__file__).resolve().parent
    alternate = check(here / "alternate-38.txt",38,{14:606,16:24,18:60,26:13})
    paley = [int(x) for x in (here / "paley-36.txt").read_text().split()]
    base = paley[:27]
    assert len(paley) == 36 and all(x < 2**27 for x in base)
    assert all(x >> 27 == 3 for x in paley[27:])
    assert all((x & y).bit_count() == 6 for x,y in combinations(base,2))
    assert all(sum(x >> i & 1 for x in base) == 13 for i in range(27))
    assert all(sum((x >> i & 1) * (x >> j & 1) for x in base) == 6
               for i,j in combinations(range(27),2))
    print("paley-36.txt",len(paley),distances(paley))
    if args.incumbent:
        original=[int(row,2) for row in args.incumbent.read_text().split()]
        assert distances(original)=={14:585,16:53,18:52,26:13}
        shared=set(original)&set(alternate)
        assert len(shared)==26 and shared=={x for x in original if not x>>28}
        assert all(sum((x&y)==0 for y in shared)==1 for x in shared)
        print("Shared 26 rows form 13 disjoint pairs. Distinct distance histograms rule out equivalence.")
