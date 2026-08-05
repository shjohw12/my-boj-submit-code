#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define fi first
#define se second
using namespace std;
using pi = pair<int,int>;

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

set<int> adj[200200];
bool match[200200];
int root[200200];
int edge[200200];
int vtx[200200];

void dfs(int cur) {
    for (auto &nxt : adj[cur]) {
        if (!match[nxt]) {
            match[nxt] = true;
            dfs(nxt);
        }
    }
}

int Find(int x) {
    return root[x] == x ? x : root[x] = Find(root[x]);
}

signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
    int n,m; cin>>n>>m;
    for (int i=1; i<=n; i++) {
        root[i] = i;
        vtx[i] = 1;
    }
    for (int i=1; i<=m; i++) {
        int a,b; cin>>a>>b;
        if (a==b) continue;
        adj[a].insert(b);
    }
    for (int i=1; i<=n; i++) {
        for (auto &nxt : adj[i]) {
            if (!adj[nxt].count(i)) {
                match[nxt] = true;
            }
        }
    }
    for (int i=1; i<=n; i++) {
        if (match[i]) dfs(i);
    }
    bool yes = true;
    for (int i=1; i<=n; i++) {
        if (!match[i]) {
            yes = false;
            int fa = Find(i);
            for (auto &nxt : adj[i]) {
                if (!match[nxt]) {
                    adj[nxt].erase(i);
                    int fb = Find(nxt);
                    if (fa != fb) {
                        root[fb] = fa;
                        edge[fa] += edge[fb]+1;
                        vtx[fa] += vtx[fb];
                    }
                    else edge[fa]++;
                }
            }
        }
    }
    if (yes) {
        cout<<"YES"<<'\n';
        return 0;
    }
    vector<bool> flag(n+5, false);
    yes = true;
    for (int i=1; i<=n; i++) {
        if (!match[i]) {
            int f = Find(i);
            if (flag[f]) continue;
            flag[f] = true;
            if (vtx[f] == edge[f]+1) {
                yes = false;
                break;
            }
        }
    }
    cout<<(yes ? "YES" : "NO")<<'\n';
    return 0;
}