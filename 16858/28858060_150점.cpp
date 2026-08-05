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

int C[200200];
int V[200200];
int match[200200];
int par[200200];
map<int,int,greater<int> > ma[200200];
int level[200200];
vector<pi> adj[200200];

void dfs(int cur) {
    for (auto &[nxt, d] : adj[cur]) {
        dfs(nxt);
        match[cur] += match[nxt];
        level[nxt] += d;

        if (sz(ma[cur]) < sz(ma[nxt])) {
            swap(ma[cur], ma[nxt]);
            swap(level[cur], level[nxt]);
        }

        for (auto &[dist, num] : ma[nxt]) {
            ma[cur][dist + level[nxt] - level[cur]] += num;
        }

        ma[nxt].clear();
    }

    if (V[cur] >= 1) {
        auto it = ma[cur].lower_bound(V[cur] - level[cur]);
        while (it != ma[cur].end() && C[cur]) {
            if (it->y > C[cur]) {
                match[cur] += C[cur];
                it->y -= C[cur];
                C[cur] = 0;
            }
            else {
                match[cur] += it->y;
                C[cur] -= it->y;
                it = ma[cur].erase(it);
            }
        }
    }
}


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    for (int i=1; i<=n; i++) cin>>C[i];
    for (int i=1; i<=n; i++) {
        cin>>V[i];
        if (V[i] == -1) {
            ma[i][0] = C[i];
        }
    }

    for (int i=2; i<=n; i++) {
        cin>>par[i];
    }

    for (int i=2; i<=n; i++) {
        int d; cin>>d;
        adj[par[i]].push_back(pi(i, d));
    }

    dfs(1);
    cout<<match[1]<<'\n';
    return 0;
}