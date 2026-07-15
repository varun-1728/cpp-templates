#include<bits/stdc++.h>
using namespace std;

#define int long long
#define endl "\n"

bool TestCases = false;


typedef complex<double> cmpl;
double pi = acos(-1);

vector<cmpl> fft(vector<cmpl> vec) {
    int n = vec.size();
    if(n==1) return vec;
    
    vector<cmpl> even(n/2),odd(n/2);
    for(int i=0;i<n/2;i++) {
        even[i] = vec[2*i];
        odd[i] = vec[2*i+1];
    }
    auto feven = fft(even), fodd = fft(odd);
    vector<cmpl> ans(n);
    for(int i=0;i<n/2;i++) {
        cmpl num(cos((2*pi*i)/n),sin((2*pi*i)/n));
        ans[i] = feven[i]+num*fodd[i];
        ans[i+n/2] = feven[i]-num*fodd[i];
    }
    return ans;
}


vector<cmpl> ifft(vector<cmpl> vec) {
    int n = vec.size();
    if(n==1) return vec;

    vector<cmpl> even(n/2),odd(n/2);
    for(int i=0;i<n/2;i++) {
        cmpl num(cos((2*pi*i)/n),sin((2*pi*i)/n));
        even[i] = (vec[i]+vec[i+n/2])/((cmpl)2);
        odd[i] = (vec[i]-vec[i+n/2])/((cmpl)2*num);
    }
    auto feven = ifft(even), fodd = ifft(odd);
    vector<cmpl> ans(n);
    for(int i=0;i<n/2;i++) {
        ans[2*i] = feven[i];
        ans[2*i+1] = fodd[i];
    }
    return ans;
}


vector<int> multiply(vector<int> p,vector<int> q) {
    int n = 1;
    while(n<p.size()+q.size()-1) n*=2;
    vector<cmpl> pcmp(n),qcmp(n);
    for(int i=0;i<p.size();i++) pcmp[i] = p[i];
    for(int i=0;i<q.size();i++) qcmp[i] = q[i];
    auto pans = fft(pcmp) , qans = fft(qcmp);
    vector<cmpl> rans(n);
    for(int i=0;i<n;i++) rans[i] = pans[i]*qans[i];
    vector<cmpl> rcmp = ifft(rans);
    vector<int> r(n);
    for(int i=0;i<n;i++) r[i] = round(rcmp[i].real());
    return r;
}




















void solve()
{

}

signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    int t = 1;
    if(TestCases)
    {
        cin >> t;
    }

    while(t--)
    {
        solve();
    }
}