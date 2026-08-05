#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;











signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);







    int t; cin >> t;

    vector<int> v(t);
    for (int tt = 0; tt < t; tt++) {
        int n; cin >> n;

        vector<vector<int>> adj(n);

        for (int i = 1; i < n; i++) {
            int a, b; cin >> a >> b;
            adj[a].push_back(b);
            adj[b].push_back(a);
        }

        vector<int> par(n, -1);

        vector<int> cent;

        function<int(int)> getcent = [&](int cur) {
            int ret = 1;

            for (auto nxt : adj[cur]) {
                if (nxt != par[cur]) {
                    par[nxt] = cur;
                    int sub = getcent(nxt);
                    if (sub > n / 2) {
                        break;
                    }
                    ret += sub;
                }
            }

            if (n - ret <= n / 2) {
                cent.push_back(cur);
            }

            return ret;
        };

        getcent(0);

        int val = 0;

        function<pair<int, int>(int)> solve = [&](int cur) {
            auto ret = pair(1LL, 1LL);
            vector<pair<int, int>> ch;
            for (auto nxt : adj[cur]) {
                if (nxt != par[cur]) {
                    par[nxt] = cur;
                    ch.push_back(solve(nxt));
                }
            }
            sort(all(ch));
            for (auto x : ch) {
                ret.first <<= x.second;
                ret.first |= x.first;
                ret.second += x.second;
            }
            ret.first <<= 1, ret.second++;
            return ret;
        };

        for (auto root : cent) {
            fill(all(par), -1);
            val = max(val, solve(root).first);
        }
        
        v[tt] = val;
    }

    sort(all(v));
    v.erase(unique(all(v)), v.end());

    cout << sz(v) << '\n';



    return 0;
}