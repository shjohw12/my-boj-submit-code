#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

vector<pi> adj[100100];
int dist[100100];
int par[100100];
int par_w[100100];
int pre[100100];
int num;

vector<int> cycle;

void dfs(int cur, int p=-1) {
    pre[cur] = ++num;
    for (auto &[w, nxt] : adj[cur]) {
        if (nxt == p) continue;
        if (!pre[nxt]) {
            dist[nxt] = dist[cur] ^ w;
            par_w[nxt] = w;
            dfs(nxt, par[nxt] = cur);
        }
        else if (pre[nxt] < pre[cur]) {
            int d = w;
            for (int i=cur; i!=nxt; i=par[i]) {
                d ^= par_w[i];
            }
            cycle.push_back(d);
        }
    }
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,m,q; cin>>n>>m>>q;
    while (m--) {
        int a,b,w; cin>>a>>b>>w;
        adj[a].push_back(pi(w, b));
        adj[b].push_back(pi(w, a));
    }

    dfs(1);

    vector<int> basis;

    for (auto &i : cycle) {
        int cur = i;

        for (auto &j : basis) {
            if ((cur^j) < cur) {
                cur ^= j;
            }
        }

        if (cur) {
            basis.push_back(cur);
        }
    }

    sort(all(basis), greater<int>());
    assert(sz(basis) <= 63);


    while (q--) {
        int a,b; cin>>a>>b;
        int d = dist[a] ^ dist[b];
        for (auto &i : basis) {
            if (d & (1<<(__lg(i)))) {
                d ^= i;
            }
        }
        cout<<d<<'\n';
    }

    return 0;
}