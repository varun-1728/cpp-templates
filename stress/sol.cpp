#include<bits/stdc++.h>
using namespace std;

#define int long long
#define endl "\n"

/*
 * SOLUTION UNDER TEST — the fast one you want to verify.
 * Paste your contest code into solve(). This uses your normal template.
 *
 * TestCases:
 *   false -> one test case per run (recommended default for stressing).
 *   true  -> generator must emit `t` then t cases; use this only when you
 *            want to catch "forgot to reset global state" bugs.
 *   Keep this flag identical in sol.cpp and brute.cpp, and matching gen.cpp.
 *
 * Demo: max subarray sum via Kadane in O(n).
 */

bool TestCases = false;

void solve()
{
    int n; cin >> n;
    vector<int> a(n);
    for (auto& x : a) cin >> x;

    int best = LLONG_MIN, cur = 0;
    for (int i = 0; i < n; i++) {
        cur += a[i];
        best = max(best, cur);
        if (cur < 0) cur = 0;
    }
    cout << best << endl;
}

signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    int t = 1;
    if (TestCases) cin >> t;
    while (t--) solve();
}
