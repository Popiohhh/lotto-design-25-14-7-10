# A (25,14,7,10) lotto design with 15 blocks

[![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.25842574.svg)]
(https://doi.org/10.5281/zenodo.25842574)

*[Version française](README.fr.md)*

**Result.** 15 tickets of 14 numbers, chosen from 25, such that **every** possible draw of 10 numbers
shares at least 7 numbers with one of the tickets.

| Cell (v,k,t,m) | Listed on 31 Dec 2026 | Here | File |
|---|---|---|---|
| (25,14,7,10) | 16 | **15** | [designs/25.14.7.10.txt](designs/25.14.7.10.txt) |
| (25,11,8,15), the complement | 16 | **15** | [designs/25.11.8.15.txt](designs/25.11.8.15.txt) |

"Listed" is the value shown by the [Covering Repository](https://www.coveringrepository.com), read on
31 December 2026. The first result is published and machine-checked on Cairn Commons as
[C-322](https://cairn-commons.com/claims/C-322).

## Check it yourself

Python 3.10 or later, nothing to install:

```
python3 verify.py designs/25.14.7.10.txt
```

The script tries all 3,268,760 draws, one by one. It takes a few seconds.

## How it was found

Moving single numbers around gives a huge search space. Instead, the 25 points are split into
**12 classes of unequal sizes**, and a ticket must contain a class entirely or not at all. Two draws that
take the same number of points in each class then behave the same, so the program counts the
uncovered draws exactly by enumerating class counts instead of individual draws.

Simulated annealing moves points between classes and classes between tickets, until no draw is left
uncovered. The classes of the published design are:

`{1,2} {3,4,5,6} {7} {8,9} {10,11} {12} {13,14,15,16} {17} {18} {19} {20,21,22,23} {24,25}`

To run the search (Linux, g++ with C++20):

```
g++ -O3 -march=native -std=c++20 -o search/search search/search.cpp
./search/search 25 14 7 10 15 12 200000 9 2 found.txt
python3 verify.py found.txt
```

With seed 2 this found a 15-block design in about 4 minutes on a cloud machine; seed 3 also worked,
seed 1 did not. Rounding differs between processors, so another machine may need another seed.
`search.cpp` is a cleaned-up version of the program that found the published design, so its output is
not the same list of tickets.

## Limits

- 15 is an **upper bound**, not a proven minimum. Searches for 14 blocks failed, which proves nothing.
- No earlier 15-block design was found on the Covering Repository, Lotto Designs, Cairn Commons,
  Zenodo or in ten public GitHub repositories of covering records (31 December 2026). An unpublished
  one may exist.
- It gives no advantage in a real lottery: it says how to group tickets, not which numbers come up.

## Use of AI

The search idea, the code, the computations and this text were produced by Claude Opus 5.6 (Anthropic)
at my request. I started and steered the project, read the current records on the Covering Repository
and on Zenodo, and decided what to publish. The validity of the result does not rest on the AI:
`verify.py` is short and checks every draw.

## Licence

MIT for the code, CC BY 4.0 for the designs. See [LICENSE](LICENSE).
