#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

using P = pair<int, ll>;


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n, K; cin >> n >> K;
    vector<int> S(n + 5);

    for (int i = 1; i <= n; i++) {
        cin >> S[i]; S[i] += S[i - 1];
    }


    ll ans = -1;

    vector<vector<int>> par(n + 5, vector<int>(K + 5));

    vector<deque<P>> line(K + 5);

    line[0].push_back(pi(0, 0));

    auto cross = [&](P a, P b) -> double {
        return (a.second - b.second) / double(S[b.first] - S[a.first]);
    };

    ++K;

    for (int i = 1; i <= n; i++) {
        for (int k = min(i, K); k; k--) {
            auto &dq = line[k - 1];

            while (sz(dq) >= 2) {
                if (S[dq.back().first] == S[dq[sz(dq) - 2].first]) {
                    if (dq[sz(dq) - 2].second <= dq.back().second) {
                        swap(dq.back(), dq[sz(dq) - 2]);
                    }
                    dq.pop_back();
                }
                else break;
            }

            while (sz(dq) >= 3 && cross(dq.back(), dq[sz(dq) - 2]) < cross(dq[sz(dq) - 2], dq[sz(dq) - 3])) {
                swap(dq.back(), dq[sz(dq) - 2]);
                dq.pop_back();
            }

            while (sz(dq) >= 2 && cross(dq[0], dq[1]) < S[i]) {
                dq.pop_front();
            }

            ll dp = S[dq[0].first] * ll(S[i]) + dq[0].second;

            par[i][k] = dq[0].first;
            // printf("par[%lld][%lld] : %lld\n", i, k, par[i][k]);

            line[k].push_back(P(i, dp - ll(S[i]) * S[i]));

            if (i == n && k == K) ans = dp;
        }
    }

    assert(~ans);

    cout << ans << '\n';

    vector<int> res;

    for (int i = par[n][K]; i; i = par[i][--K]) {
        res.push_back(i);
    }

    reverse(all(res));

    for (auto i : res) cout << i << ' ';

    cout << '\n';

    return 0;
}