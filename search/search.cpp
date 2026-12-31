// Search for (v,k,t,m) lotto designs by simulated annealing on patterns of point classes.
//
// Idea: do not move single points. Split the v points into p classes of unequal sizes and only
// allow blocks that are unions of whole classes. Two draws that take the same NUMBER of points in
// each class behave the same, so draws are counted by class instead of one by one.
//
// Cost = exact number of m-subsets that meet every block in fewer than t points. 0 = valid design.
//
// Build: g++ -O3 -march=native -std=c++20 -o search search.cpp
// Usage: ./search v k t m blocks classes steps restarts seed output.txt
// The run is deterministic: the same arguments always give the same result.
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <vector>

constexpr int MAXB = 32, MAXP = 24;
int v, k, t, m, nb, np;
double binom[91][31];

struct Rng {  // xorshift64
    uint64_t s;
    uint64_t next() { s ^= s << 13; s ^= s >> 7; s ^= s << 17; return s; }
    int below(int n) { return int(next() % n); }
    double unit() { return double(next() >> 11) * 0x1.0p-53; }
} rng;

struct Pattern {
    std::array<int, MAXP> size{};       // points in each class
    std::array<uint32_t, MAXP> in{};    // in[c] bit b: class c belongs to block b
    std::array<int, MAXB> load{};       // points in each block, never more than k
    bool has(int c, int b) const { return in[c] >> b & 1; }
    void add(int c, int b) { in[c] |= 1u << b; load[b] += size[c]; }
    void drop(int c, int b) { in[c] &= ~(1u << b); load[b] -= size[c]; }
};

// ---- exact cost -------------------------------------------------------------------------------
using Hits = std::array<int8_t, MAXB>;
std::array<Hits, MAXP> step;
std::array<int, MAXP + 1> room;
const Pattern* cur;
double total, limit;

void count(int c, int left, const Hits& hits, double ways) {
    if (left == 0) { total += ways; return; }
    if (c == np || room[c] < left || total > limit) return;
    Hits h = hits;
    for (int take = 0; take <= cur->size[c] && take <= left; take++) {
        count(c + 1, left - take, h, ways * binom[cur->size[c]][take]);
        int8_t top = 0;
        for (int b = 0; b < MAXB; b++) { h[b] = int8_t(h[b] + step[c][b]); top = std::max(top, h[b]); }
        if (top >= t) break;  // some block already has t hits: these draws are covered
    }
}

double cost(const Pattern& p, double stop_above) {
    cur = &p; total = 0; limit = stop_above; room[np] = 0;
    for (int c = np - 1; c >= 0; c--) room[c] = room[c + 1] + p.size[c];
    for (int c = 0; c < np; c++) for (int b = 0; b < MAXB; b++) step[c][b] = b < nb && p.has(c, b);
    count(0, m, Hits{}, 1.0);
    return total;
}

// ---- moves ------------------------------------------------------------------------------------
void fill(Pattern& p, int b) {  // add random classes that still fit
    for (int i = 0; i < 40; i++) {
        int c = rng.below(np);
        if (!p.has(c, b) && p.load[b] + p.size[c] <= k) p.add(c, b);
    }
}
void shrink(Pattern& p, int b, int keep) {  // drop random classes until the block fits
    while (p.load[b] > k) {
        int c = rng.below(np);
        if (c != keep && p.has(c, b)) p.drop(c, b);
    }
}
bool mutate(Pattern& p) {
    if (rng.below(10) < 3) {  // move one point from class i to class j
        int i = rng.below(np), j = rng.below(np);
        if (i == j || p.size[i] <= 1) return false;
        p.size[i]--; p.size[j]++;
        for (int b = 0; b < nb; b++) p.load[b] += int(p.has(j, b)) - int(p.has(i, b));
        for (int b = 0; b < nb; b++) shrink(p, b, -1);
        if (rng.below(2)) for (int b = 0; b < nb; b++) fill(p, b);
    } else {  // add or remove one class in one block
        int b = rng.below(nb), c = rng.below(np);
        if (p.has(c, b)) p.drop(c, b);
        else { if (p.size[c] > k) return false; p.add(c, b); shrink(p, b, c); }
        fill(p, b);
    }
    return true;
}

int main(int argc, char** argv) {
    if (argc != 11) { std::puts("usage: search v k t m blocks classes steps restarts seed output.txt"); return 1; }
    v = atoi(argv[1]); k = atoi(argv[2]); t = atoi(argv[3]); m = atoi(argv[4]);
    nb = atoi(argv[5]); np = atoi(argv[6]);
    long steps = atol(argv[7]); int restarts = atoi(argv[8]); int seed = atoi(argv[9]);
    if (nb > MAXB || np > MAXP || v > 90 || m > 30 || np > v || k > v) { std::puts("parameters out of range"); return 1; }
    for (int i = 0; i <= 90; i++) {
        binom[i][0] = 1;
        for (int j = 1; j <= 30; j++) binom[i][j] = i ? binom[i - 1][j - 1] + binom[i - 1][j] : 0;
    }
    rng.s = uint64_t(seed) * 1000003ull + 99991;
    for (int i = 0; i < 5; i++) rng.next();

    double best = 1e300;
    for (int r = 1; r <= restarts; r++) {
        Pattern p;
        for (int c = 0; c < np; c++) p.size[c] = 1;
        for (int i = np; i < v; i++) p.size[rng.below(np)]++;
        for (int b = 0; b < nb; b++) fill(p, b);
        double now = cost(p, 1e300);
        for (long s = 0; s < steps && now > 0; s++) {
            // Temperature acts on log(cost): a move is judged by the RATIO of uncovered draws.
            double temp = 1.2 * std::pow(0.05 / 1.2, double(s) / double(steps));
            Pattern q = p;
            if (!mutate(q)) continue;
            double accept_below = (now + 1) * std::exp(-temp * std::log(rng.unit() + 1e-300)) - 1;
            double c = cost(q, accept_below);
            if (c <= accept_below) { p = q; now = c; }
            best = std::min(best, now);
        }
        std::printf("restart %d: %.0f uncovered draws (best so far %.0f)\n", r, now, best);
        std::fflush(stdout);
        if (now > 0) continue;

        std::ofstream out(argv[10]);
        out << "v: " << v << "\nk: " << k << "\nt: " << t << "\nm: " << m << "\n";
        for (int b = 0; b < nb; b++) {
            std::vector<int> block; int first = 1;
            for (int c = 0; c < np; c++) {
                if (p.has(c, b)) for (int i = 0; i < p.size[c]; i++) block.push_back(first + i);
                first += p.size[c];
            }
            for (int x = 1; int(block.size()) < k; x++)  // a short block may take any extra point
                if (std::find(block.begin(), block.end(), x) == block.end()) block.push_back(x);
            std::sort(block.begin(), block.end());
            for (size_t i = 0; i < block.size(); i++) out << block[i] << (i + 1 < block.size() ? ' ' : '\n');
        }
        std::printf("FOUND a (%d,%d,%d,%d) design with %d blocks, written to %s\n", v, k, t, m, nb, argv[10]);
        return 0;
    }
    std::puts("nothing found"); return 2;
}
