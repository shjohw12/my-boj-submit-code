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

    using qi = tuple<int,int,int,int>;

    while (1) {
        int n,m; cin>>n>>m;
        if (n == 0) {
            break;
        }
        vector<qi> query(m);

        for (int i=0; i<m; i++) {
            char t; cin>>t;
            int a,b,w = 0;
            if (t == '!') {
                cin>>a>>b>>w;
            }
            else {
                cin>>a>>b;
            }
            --a, --b;
            query[i] = qi(t == '?', a,b,w);
        }

        vector<int> par(n);
        iota(all(par), 0);

        // root로 부터의 거리
        vector<int> dist(n, 0);

        vector<int> lv(n, 0);

        vector<int> rnk(n, 0);

        vector<int> up(n, 0);

        auto Find = [&](int x) {
            while (x != par[x]) x = par[x];
            return x;
        };

        vector<vector<pi>> adj(n);

        function<void(int,int)> dfs = [&](int cur, int d) {
            dist[cur] += d;
            lv[cur]++;
            for (auto [_,nxt] : adj[cur]) {
                dfs(nxt, d);
            }
        };

        auto Union = [&](int x, int y, int w) {
            int dx = dist[x], dy = dist[y];

            x = Find(x), y = Find(y);
            if (x == y) return;

            int d = dx - dy + w;
            if (rnk[x] < rnk[y]) {
                swap(x, y);
                d = -d;
            }

            if (rnk[x] == rnk[y]) rnk[x]++;

            par[y] = x;
            adj[x].push_back(pi(d, y));
            up[y] = d;
            dfs(y, d);
        };

        auto solve = [&](int x, int y) {
            int ret = 0;

            while (lv[x] > lv[y]) {
                ret -= up[x];
                x = par[x];
            }


            while (lv[y] > lv[x]) {
                ret += up[y];
                y = par[y];
            }

            while (x != y) {
                ret += up[y] - up[x];
                x = par[x];
                y = par[y];
            }

            return ret;
        };


        for (auto &[t,a,b,w] : query) {
            if (t == 1) {
                int x = Find(a), y = Find(b);
                if (x != y) w = -1;
            }
            else {
                Union(a, b, w);
            }
        }

        for (auto &[t,a,b,w] : query) {
            if (t == 0) continue;
            if (w == -1) cout<<"UNKNOWN"<<'\n';
            else {
                cout<<solve(a,b)<<'\n';
            }
        }
    }




    return 0;
}