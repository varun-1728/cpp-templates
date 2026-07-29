#include<bits/stdc++.h>
using namespace std;

/*
 * GENERATOR — prints one random TEST on stdout.
 * The driver passes the run index as argv[1], used as the RNG seed, so any
 * failing case is reproducible with:  ./gen <seed>
 *
 * Keep n and the value range SMALL: brute stays fast and counterexamples are
 * short enough to read by hand. Widen the ranges only once it survives.
 *
 * SINGLE vs MULTI test case:
 *   Default (below) emits ONE case and matches TestCases=false in sol/brute.
 *   To stress multi-testcase behaviour (catch global-state-reset bugs), set
 *   TestCases=true in sol.cpp AND brute.cpp, then wrap the body like:
 *
 *       int t = rnd(1, 5);
 *       cout << t << "\n";
 *       while (t--) { ...emit one case... }
 */

mt19937_64 rng;
long long rnd(long long l, long long r) { return l + (long long)(rng() % (unsigned long long)(r - l + 1)); }

int main(int argc, char** argv) {
    rng.seed(argc > 1 ? atoll(argv[1]) : 0);

    // ---------------- customize below for your problem ----------------
    int n = rnd(1, 10);
    cout << n << "\n";
    for (int i = 0; i < n; i++) cout << rnd(-10, 10) << " \n"[i == n - 1];
    // ------------------------------------------------------------------
    return 0;
}
