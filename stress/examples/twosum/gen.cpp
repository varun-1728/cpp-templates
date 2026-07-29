#include<bits/stdc++.h>
using namespace std;

mt19937_64 rng;
long long rnd(long long l, long long r) { return l + (long long)(rng() % (unsigned long long)(r - l + 1)); }

int main(int argc, char** argv) {
    rng.seed(argc > 1 ? atoll(argv[1]) : 0);

    int n = rnd(1, 8);
    long long target = rnd(-10, 10);
    cout << n << " " << target << "\n";
    for (int i = 0; i < n; i++) cout << rnd(-5, 5) << " \n"[i == n - 1];
    return 0;
}
