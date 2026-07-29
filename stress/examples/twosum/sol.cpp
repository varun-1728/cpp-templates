#include<bits/stdc++.h>
using namespace std;
#define int long long
#define endl "\n"

// Fast: hashmap, O(n). Often returns a DIFFERENT valid pair than brute
// (this is the whole point — a diff would wrongly reject it).
bool TestCases = false;

void solve() {
    int n, target; cin >> n >> target;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];
    unordered_map<int,int> seen; // value -> index
    for (int i = 1; i <= n; i++) {
        int need = target - a[i];
        if (seen.count(need)) { cout << seen[need] << " " << i << endl; return; }
        seen[a[i]] = i;
    }
    cout << -1 << endl;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int t = 1; if (TestCases) cin >> t;
    while (t--) solve();
}
