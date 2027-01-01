# Three lotto designs with fewer blocks than the best listed values

[![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.25842574.svg)](https://doi.org/10.5281/zenodo.25842574)

*[Version française](README.fr.md)*

A (v,k,t,m) lotto design is a list of k-number tickets, chosen from v numbers, such that **every**
possible draw of m numbers shares at least t numbers with one of the tickets. Fewer tickets is better.
For example, the first design below has 15 tickets of 14 numbers out of 25, and every draw of 10 numbers
shares at least 7 with one of them.

| Cell (v,k,t,m) | Listed | Read on | Here | File |
|---|---|---|---|---|
| (25,14,7,10) | 16 | 31 Dec 2026 | **15** | [designs/25.14.7.10.txt](designs/25.14.7.10.txt) |
| (25,11,8,15), its complement | 16 | 31 Dec 2026 | **15** | [designs/25.11.8.15.txt](designs/25.11.8.15.txt) |
| (29,15,8,13) | 13 | 1 Jan 2027 | **11** | [designs/29.15.8.13.txt](designs/29.15.8.13.txt) |
| (29,14,9,16), its complement | 13 | 1 Jan 2027 | **11** | [designs/29.14.9.16.txt](designs/29.14.9.16.txt) |
| (29,15,7,11) | 13 | 1 Jan 2027 | **11** | [designs/29.15.7.11.txt](designs/29.15.7.11.txt) |
| (29,14,10,18), its complement | 13 | 1 Jan 2027 | **11** | [designs/29.14.10.18.txt](designs/29.14.10.18.txt) |

"Listed" is the value shown by the [Covering Repository](https://www.coveringrepository.com) on the
date given. The three results are published and machine-checked on Cairn Commons as
[C-322](https://cairn-commons.com/claims/C-322), [C-331](https://cairn-commons.com/claims/C-331) and
[C-332](https://cairn-commons.com/claims/C-332).

## Check it yourself

Python 3.10 or later, nothing to install:

```
python3 verify.py designs/25.14.7.10.txt
```

The script tries every draw, one by one: 3,268,760 for the first design, which takes a few seconds, and up
to 67,863,915 for the 29-number designs, which takes a minute or more.

## How it was found

Moving single numbers around gives a huge search space. Instead, the points are split into
**11 or 12 classes of unequal sizes**, and a ticket must contain a class entirely or not at all. Two draws that
take the same number of points in each class then behave the same, so the program counts the
uncovered draws exactly by enumerating class counts instead of individual draws.

Simulated annealing moves points between classes and classes between tickets, until no draw is left
uncovered. The classes of the (25,14,7,10) design are:

`{1,2} {3,4,5,6} {7} {8,9} {10,11} {12} {13,14,15,16} {17} {18} {19} {20,21,22,23} {24,25}`

To run the search (Linux, g++ with C++20):

```
g++ -O3 -march=native -std=c++20 -o search/search search/search.cpp
./search/search 25 14 7 10 15 12 200000 9 2 found.txt
./search/search 29 15 8 13 11 11 200000 9 1 found2.txt
./search/search 29 15 7 11 11 11 400000 6 11 found3.txt
python3 verify.py found.txt
```

On a cloud machine these three runs took about 4, 2 and 4 minutes. Not every seed works: for the third cell,
four seeds with 200,000 steps per restart all failed, while both seeds tried with 400,000 steps succeeded.
Long restarts matter more than many restarts. Rounding differs between processors, so another machine may need another seed.
`search.cpp` is a cleaned-up version of the program that found the published designs, so its output is
not the same list of tickets.

## Limits

- These are **upper bounds**, not proven minimums. Searches with one block less failed, which proves nothing.
- No earlier design of these sizes was found on the Covering Repository, Cairn Commons, Zenodo or in the
  public GitHub repositories of covering records that were searched. Unpublished ones may exist.
- It gives no advantage in a real lottery: it says how to group tickets, not which numbers come up.

## Use of AI

The search idea, the code, the computations and this text were produced by Claude Opus 5.6 (Anthropic)
at my request. I started and steered the project, read the current records on the Covering Repository
and on Zenodo, and decided what to publish. The validity of the result does not rest on the AI:
`verify.py` is short and checks every draw.

## Licence

MIT for the code, CC BY 4.0 for the designs. See [LICENSE](LICENSE).
