#include<bits/stdc++.h>
using namespace std;

/*
 * CHECKER for Two Sum.
 * Called as:  ./checker <input> <sol_output> <expected_output>
 * Exit 0 = accept sol's answer, exit 1 = reject (reason printed).
 *
 * Read this top-to-bottom — it shows the whole thought process.
 */

int wa(const string& msg) { cout << "WA: " << msg << "\n"; return 1; }

int main(int argc, char** argv) {
    // ---- 1. Re-read the INPUT so we can validate against the real data ----
    ifstream in(argv[1]);
    long long n, target;
    in >> n >> target;
    vector<long long> a(n + 1);
    for (int i = 1; i <= n; i++) in >> a[i];

    // ---- 2. Read what BRUTE said, but ONLY to learn "does a pair exist?" ----
    //     Brute is trusted, so if brute prints -1 no pair exists, and vice versa.
    ifstream exp(argv[3]);
    long long bi;
    exp >> bi;                       // -1, or the first index
    bool solutionExists = (bi != -1);

    // ---- 3. Read and JUDGE sol's output ----
    ifstream out(argv[2]);
    long long i;
    if (!(out >> i)) return wa("sol printed nothing");

    if (i == -1) {
        // sol claims no pair. Accept only if that's actually true.
        if (solutionExists) return wa("sol said -1 but a valid pair exists");
        return 0;                    // correct: no pair, sol agreed
    }

    // sol claims a pair -> it must give a second index too.
    long long j;
    if (!(out >> j)) return wa("sol gave one index, expected two");

    // ---- 4. Validate the pair against the INPUT (this is the core) ----
    if (i < 1 || i > n || j < 1 || j > n) return wa("index out of range");
    if (i == j)                          return wa("indices must be distinct");
    if (a[i] + a[j] != target)
        return wa("a[" + to_string(i) + "]+a[" + to_string(j) + "] != " + to_string(target));

    // Note: we did NOT require sol's pair to equal brute's pair — any valid
    // pair is accepted. That is exactly what a checker buys you over a diff.
    return 0;
}
