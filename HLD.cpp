#include<bits/stdc++.h>
using namespace std;

#define int long long
#define endl "\n"

bool TestCases = false;

#define sz 100001

int n;
int value[sz];
vector<int> graph[sz];

int depth[sz],subtreesize[sz],parent[sz],heavy[sz];

void rec(int nn,int pp,int dd){
    depth[nn] = dd;
    subtreesize[nn] = 1;
    parent[nn] = pp;
    int heavySize = 0;

    for(auto v:graph[nn]){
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

int linearchain[sz],pos[sz],head[sz];
int idx = 0;

void recHLD(int nn,int cc){
    head[nn] = cc;
    linearchain[idx] = value[nn];
    pos[nn] = idx++;

    if(heavy[nn]!=0){
        recHLD(heavy[nn],cc);
    }

    for(auto v:graph[nn]){
        if(v!=parent[nn] && v!=heavy[nn]){
            recHLD(v,v);
        }
    }
}

int lca(int a,int b){
    while(head[a]!=head[b]){
        if(depth[head[a]]<depth[head[b]]) swap(a,b);
        a = parent[head[a]];
    }

    return depth[a]<depth[b] ? a:b;
}

void solve(){
    int q; cin>>n>>q;

    for(int i=1;i<=n-1;i++){
        int u,v; cin>>u>>v;
        graph[u].push_back(v);
        graph[v].push_back(u);
    }

    rec(1,0,0);
    recHLD(1,1);

    while(q--){
        int a,b; cin>>a>>b;
        cout<<lca(a,b)<<endl;
    }
    
    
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