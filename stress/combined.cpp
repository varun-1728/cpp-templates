#include<bits/stdc++.h>
using namespace std;

#define int long long
#define endl "\n"

/*
 * SINGLE-BINARY stress test — everything in ONE process, no forking, no files.
 * ~100x-1000x faster than stress.sh (zero process-spawn / file-I/O per test).
 *
 * Compile:  g++ -O2 -std=c++17 combined.cpp -o combined
 * Run:      ./combined            # 1,000,000 tests
 *           ./combined 50000000   # custom count
 *
 * Uses your normal template style (#define int long long, endl, signed main).
 * Your solutions live here as FUNCTIONS: take the Test struct, return the
 * answer -- instead of reading cin / writing cout. Adapt a solve() by swapping
 * `cin >> x` for reads off the Test struct and `cout << ans` for `return ans`.
 *
 * NOTE: argc/argv in signed main stay `signed`/`char**` on purpose -- the
 * `#define int long long` must not touch main's signature.
 */

mt19937_64 rng;
int rnd(int l, int r) { return l + (int)(rng() % (unsigned long long)(r - l + 1)); }

// ---- the test case as data (replaces gen.cpp's stdout) ----
struct Test { int n; vector<int> a; };

Test gen(int seed) {
    rng.seed(seed);
    Test t;
    t.n = rnd(1, 10);
    t.a.resize(t.n);
    for (auto& x : t.a) x = rnd(-10, 10);
    return t;
}

// ---- brute: trusted, O(n^2) ----
int brute(const Test& t) {
    int best = LLONG_MIN;
    for (int i = 0; i < t.n; i++) { int s = 0; for (int j = i; j < t.n; j++) { s += t.a[j]; best = max(best, s); } }
    return best;
}

// ---- sol: fast, Kadane ----
int sol(const Test& t) {
    int best = LLONG_MIN, cur = 0;
    for (int i = 0; i < t.n; i++) { cur += t.a[i]; best = max(best, cur); if (cur < 0) cur = 0; }
    return best;
}

void dump(const Test& t) {
    cout << t.n << endl;
    for (int i = 0; i < t.n; i++) cout << t.a[i] << " \n"[i == t.n - 1];
}

signed main(signed argc, char** argv) {
    int runs = argc > 1 ? atoll(argv[1]) : 1000000;
    for (int i = 1; i <= runs; i++) {
        Test t = gen(i);
        int e = brute(t), g = sol(t);
        if (e != g) {
            cout << "FAILED on seed " << i << endl << "----- input -----" << endl;
            dump(t);
            cout << "----- sol -----" << endl << g << endl << "----- brute -----" << endl << e << endl;
            return 1;
        }
        if (i % 200000 == 0) cerr << "\rpassed " << i << "/" << runs;
    }
    cerr << endl;
    cout << "All " << runs << " tests passed." << endl;
    return 0;
}
