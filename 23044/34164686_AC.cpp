#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin >> n;
    vector<int> c(n + 5), d(n + 5, inf);
    vector<vector<int>> adj(n + 5);

    for (int i = 1; i <= n; i++) {
        cin >> c[i];
    }

    for (int i = 1; i < n; i++) {
        int a, b; cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }


    function<void(int, int, vector<int> &, vector<int> &)> dfs = [&](int cur, int p, vector<int> &c, vector<int> &d) {
        if (c[cur] == 0) {
            d[cur] = 0;
        }
        for (auto nxt : adj[cur]) {
            if (nxt == p) {
                continue;
            }
            dfs(nxt, cur, c, d);
            d[cur] = min(d[cur], d[nxt] + 1);
        }
    };

    function<void(int, int, vector<int> &)> dfs2 = [&](int cur, int p, vector<int> &d) {
        for (auto nxt : adj[cur]) {
            if (nxt == p) {
                continue;
            }
            d[nxt] = min(d[nxt], d[cur] + 1);
            dfs2(nxt, cur, d);
        }
    };

    dfs(1, -1, c, d);
    dfs2(1, -1, d);

    int here = -1;

    for (int le = 1, ri = n; le <= ri;) {
        int mid = (le + ri) / 2;

        vector<int> cc(n + 5, 1), dd(n + 5, inf);

        for (int i = 1; i <= n; i++) {
            if (c[i] == 1 && d[i] >= mid) {
                cc[i] = 0;
            }
        }

        dfs(1, -1, cc, dd);
        dfs2(1, -1, dd);

        bool ok = 1;

        for (int i = 1; i <= n && ok; i++) {
            if (c[i] == 1) {
                if (dd[i] >= mid) {
                    ok = 0;
                }
            }
        }


        if (ok) {
            here = mid;
            le = mid + 1;
        }
        else {
            ri = mid - 1;
        }
    }


    assert(~here);
    cout << here << '\n';



    return 0;
}