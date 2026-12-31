#!/usr/bin/env python3
"""Check a (v,k,t,m) lotto design by brute force. Python 3.10+, no dependency.

Usage: python3 verify.py designs/25.14.7.10.txt

The file starts with four header lines (v:, k:, t:, m:), then one block per line.
The design is valid if EVERY m-subset of {1..v} shares at least t points with a block.
"""
import sys
import time
from itertools import combinations
from math import comb


def read_design(path):
    params, blocks = {}, []
    with open(path, encoding="utf-8") as f:
        for line in f:
            line = line.strip()
            if not line:
                continue
            if ":" in line:
                name, value = line.split(":")
                params[name.strip()] = int(value)
            else:
                blocks.append([int(x) for x in line.split()])
    return params["v"], params["k"], params["t"], params["m"], blocks


def main(path):
    v, k, t, m, blocks = read_design(path)

    # 1. The blocks themselves must be well formed.
    for i, b in enumerate(blocks, 1):
        if len(b) != k or len(set(b)) != k or min(b) < 1 or max(b) > v:
            sys.exit(f"INVALID: block {i} is not a set of {k} points of 1..{v}")
    if len({frozenset(b) for b in blocks}) != len(blocks):
        sys.exit("INVALID: a block is repeated")

    # 2. Each block becomes a bit mask: bit p-1 is set when the block contains point p.
    masks = [sum(1 << (p - 1) for p in b) for b in blocks]

    # 3. Try every possible draw. No sampling, no shortcut.
    start, count = time.time(), 0
    for draw in combinations(range(1, v + 1), m):
        d = 0
        for p in draw:
            d |= 1 << (p - 1)
        count += 1
        if not any((d & b).bit_count() >= t for b in masks):
            sys.exit(f"INVALID: the draw {draw} meets every block in fewer than {t} points")

    assert count == comb(v, m)
    print(f"VALID: ({v},{k},{t},{m}) design with {len(blocks)} blocks")
    print(f"All {count:,} draws checked in {time.time() - start:.1f} s")


if __name__ == "__main__":
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    main(sys.argv[1])
