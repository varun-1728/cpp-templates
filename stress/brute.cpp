#include<bits/stdc++.h>
using namespace std;

#define int long long
#define endl "\n"

/*
 * BRUTE FORCE — the solution you TRUST. Correct, not fast.
 * Same template as sol.cpp; keep TestCases in sync.
 * Demo: max subarray sum in O(n^2).
 */

bool TestCases = false;

void solve()
{
    int n; cin >> n;
    vector<int> a(n);
    for (auto& x : a) cin >> x;

    int best = LLONG_MIN;
    for (int i = 0; i < n; i++) {
        int s = 0;
        for (int j = i; j < n; j++) { s += a[j]; best = max(best, s); }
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
