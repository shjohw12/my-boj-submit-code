#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;





signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    vector<vector<int>> adj(n);
    for (int i=1; i<n; i++) {
        int a,b; cin>>a>>b;
        --a, --b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    function<int(int,int,int,vector<int>&)> dfs = [&](int cur, int par, int lv, vector<int> &cnt) {
        ++cnt[lv];
        int mx = 0;
        for (auto nxt : adj[cur]) {
            if (nxt == par) continue;
            mx = max(mx, dfs(nxt, cur, lv+1, cnt));
        }
        return mx + 1;
    };

    int res = 0;

    for (int i=0; i<n; i++) {
        vector<int> pf(n), sf(n);

        for (auto nxt : adj[i]) {
            dfs(nxt, i, 1, sf);
        }

        for (auto nxt : adj[i]) {
            vector<int> tmp(n);
            int lv = dfs(nxt, i, 1, tmp);
            for (int j=1; j<=lv; j++) {
                sf[j] -= tmp[j];
                res += pf[j] * tmp[j] * sf[j];
                pf[j] += tmp[j];
            }
        }
    }

    cout<<res<<'\n';

    return 0;
}