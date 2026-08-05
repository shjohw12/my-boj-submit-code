#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

vector<int> adj[5050];
int Cnt[5050];
vector<int> v[5050];

void dfs(int cur, int p, int lv) {
    Cnt[lv]++;
    for (auto &nxt : adj[cur]) {
        if (nxt == p) continue;
        dfs(nxt, cur, lv+1);
    }
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    for (int i=1; i<n; i++) {
        int a,b; cin>>a>>b;
        adj[a].pb(b); adj[b].pb(a);
    }

    int res = 0;

    for (int i=1; i<=n; i++) {

        for (auto &j : adj[i]) {
            dfs(j, i, 1);
            for (int k=1;; k++) {
                if (Cnt[k]==0) break;
                v[k].pb(Cnt[k]);
                Cnt[k] = 0;
            }
        }

        for (int j=1;; j++) {
            if (sz(v[j])==0) break;
            int sf = accumulate(all(v[j]), 0LL);
            int pf = 0;
            for (auto &it : v[j]) {
                sf -= it;
                res += pf*it*sf;
                pf += it;
            }
            v[j].clear();
        }
    }
    cout<<res<<'\n';
    return 0;
}