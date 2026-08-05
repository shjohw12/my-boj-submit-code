#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;

int root[500500];
vector<int> adj[500500];
int lv[500500];
int res[500500];
map<int, int> M[500500];

int Find(int x) {
    return root[x] == x ? x : root[x] = Find(root[x]);
}

void dfs(int cur) {
    for (auto &nxt : adj[cur]) {
        lv[nxt] = lv[cur]+1;
        dfs(nxt);
        int st = Find(cur), en = Find(nxt);
        if (zmrl(M[st]) < zmrl(M[en])) {
            root[st] = en;
            for (auto a : M[st]) {
                res[a.fi] += a.se*M[en][a.fi]*lv[cur];
                M[en][a.fi] += a.se;
            }
            M[st].clear();
        }
        else {
            root[en] = st;
            for (auto &a : M[en]) {
                res[a.fi] += a.se*M[st][a.fi]*lv[cur];
                M[st][a.fi] += a.se;
            }
            M[en].clear();
        }
    }
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,q; cin>>n>>q;
    for (int i=1; i<=n; i++) root[i] = i;
    for (int i=2; i<=n; i++) {
        int p; cin>>p;
        adj[p].pb(i);
    }
    for (int i=1; i<=q; i++) {
        int k; cin>>k;
        while (k--) {
            int a; cin>>a;
            M[a][i] = 1;
        }
    }
    dfs(1);
    for (int i=1; i<=q; i++) cout<<res[i]<<'\n';
    return 0;
}