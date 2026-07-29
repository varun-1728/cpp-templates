#include<bits/stdc++.h>
using namespace std;
#define int long long
#define endl "\n"

// Trusted: returns the FIRST pair (smallest i, then j). O(n^2).
bool TestCases = false;

void solve() {
    int n, target; cin >> n >> target;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i <= n; i++)
        for (int j = i + 1; j <= n; j++)
            if (a[i] + a[j] == target) { cout << i << " " << j << endl; return; }
    cout << -1 << endl;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int t = 1; if (TestCases) cin >> t;
    while (t--) solve();
}
