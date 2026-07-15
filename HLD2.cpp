#include<bits/stdc++.h>
using namespace std;

#define int long long
#define endl "\n"

bool TestCases = false;

vector<vector<int>> conn;
vector<int> value;

struct segtree
{
    int size = 1;
    vector<int> vec;

    void init(int n) {
        while(size<n) size*=2;
        vec.resize(2*size-1);
    }

    void initset(vector<int> &src,int l,int r,int x) {
        if(r-l==1) {
            if(l>=src.size()) return;
            vec[x] = src[l];
            return;
        }
        int m = (l+r)/2;
        initset(src,l,m,2*x+1);
        initset(src,m,r,2*x+2);
        vec[x] = vec[2*x+1]+vec[2*x+2];
    }

    void initset(vector<int> &src) {
        initset(src,0,size,0);
    }

    void set(int i,int val,int x,int l,int r) {
        if(r-l==1) {
            vec[x] = val;
            return;
        }
        int m = (l+r)/2;
        if(i<m) {
            set(i,val,2*x+1,l,m);
        }else {
            set(i,val,2*x+2,m,r);
        }
        vec[x] = vec[2*x+1]+vec[2*x+2];
    }

    void set(int i,int val) {
        set(i,val,0,0,size);
    }

    int calc(int l,int r,int x,int lx,int rx) {
        if(lx>=l && rx<=r) {
            return vec[x];
        }else if(lx>=r || l>=rx) {
            return 0;
        }
        int m = (lx+rx)/2;
        return calc(l,r,2*x+1,lx,m)+calc(l,r,2*x+2,m,rx);
    }

    int calc(int l,int r) {
        return calc(l,r,0,0,size);
    }
};

struct HLD {
    int sz;
    vector<int> depth,subtreesize,parent,heavy,linearchain,pos,head;
    segtree st;

    //depth stores the depth of the nodes
    //subtreesize stores the total nodes in the subtree
    //heavy stores the node which is the heaviest (so we go continue down that part first)
    //linearchain stores the value of the nodes which belong to the same part in a chunk i.e. it stores all the values of one part first then go to the second part
    //pos stores the index of the value of a node in the linearchain
    //head stores the the top most node of a chain

    void rec(int nn,int pp,int dd){
        depth[nn] = dd;
        subtreesize[nn] = 1;
        parent[nn] = pp;
        int heavySize = 0;

        for(auto v:conn[nn]){
            if(v!=pp){
                rec(v,nn,dd+1);
                subtreesize[nn] += subtreesize[v];

                if(subtreesize[v]>heavySize){
                    heavy[nn] = v;
                    heavySize = subtreesize[v];
                }
            }
        }
    }
    int idx = 0;
    void recHLD(int nn,int cc){
        head[nn] = cc;
        linearchain[idx] = value[nn];
        pos[nn] = idx++;

        if(heavy[nn]!=0){
            recHLD(heavy[nn],cc);
        }

        for(auto v:conn[nn]){
            if(v!=parent[nn] && v!=heavy[nn]){
                recHLD(v,v);
            }
        }
    }

    void init(int n) {
        int sz = n;
        depth.resize(n); subtreesize.resize(n); parent.resize(n); heavy.resize(n); 
        linearchain.resize(n-1); pos.resize(n); head.resize(n);
        rec(1,0,0);
        recHLD(1,1);
        st.init(n-1);
        st.initset(linearchain);
    }

    //traversing through the tree
    int query(int a,int b) {
        int ans = 0;
        while(head[a]!=head[b]) {
            if(depth[head[a]]<depth[head[b]]) swap(a,b);
            ans+=st.calc(pos[head[a]],pos[a]+1);
            a = parent[head[a]];
        }
        if(depth[a]<depth[b]) swap(a,b);
        ans+=st.calc(pos[b]+1,pos[a]+1);
        return ans;
    }

};

void solve(){
    
}

signed main(){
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