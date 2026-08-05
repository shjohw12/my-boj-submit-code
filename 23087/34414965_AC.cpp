#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;





const int mod = int(1e9) + 9;

using ti = tuple<int, int, int>;

vector<pi> adj[100100];
ti dp[100100];


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);



    int n, m, S, T; cin >> n >> m >> S >> T;
    while (m--) {
        int a, b, c; cin >> a >> b >> c;
        adj[a].push_back(pi(c, b));
    }

    memset(dp, 0x3f, sizeof(dp));

    dp[S] = ti(0, 0, 1);

    priority_queue<ti, vector<ti>, greater<ti>> pq;

    pq.push(ti(0, 0, S));

    while (sz(pq)) {
        auto [d, e, cur] = pq.top(); pq.pop();

        auto [dd, ee, cnt] = dp[cur];

        if (tie(d, e) != tie(dd, ee)) {
            continue;
        }

        for (auto [w, nxt] : adj[cur]) {
            auto &[nxtd, nxte, nxtcnt] = dp[nxt];

            if (nxtd > d + w || (nxtd == d + w && nxte > e + 1)) {
                nxtd = d + w, nxte = e + 1;
                nxtcnt = cnt;
                pq.push(ti(nxtd, nxte, nxt));
            }
            else if (nxtd == d + w && nxte == e + 1) {
                nxtcnt += cnt;
                if (nxtcnt >= mod) {
                    nxtcnt -= mod;
                }
            }

        }
    }

    auto [d, e, cnt] = dp[T];

    if (d == inf) {
        cout << -1 << '\n';
    }
    else {
        cout << d << '\n' << e << '\n' << cnt << '\n';
    }








    return 0;
}