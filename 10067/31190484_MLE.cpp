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


    int n, K; cin >> n >> K;
    vector<int> S(n + 5);

    for (int i = 1; i <= n; i++) {
        cin >> S[i]; S[i] += S[i - 1];
    }


    int ans;

    vector<vector<int>> par(n + 5, vector<int>(K + 5));

    vector<vector<pi>> line(K + 5);

    vector<int> ptr(K + 5);

    line[0].push_back(pi(0, 0));

    auto cross = [&](pi a, pi b) -> double {
        return (a.second - b.second) / double(S[b.first] - S[a.first]);
    };

    ++K;

    for (int i = 1; i <= n; i++) {
        for (int k = min(i, K); k; k--) {
            auto &v = line[k - 1];

            while (sz(v) >= 2) {
                if (S[v.back().first] == S[v[sz(v) - 2].first]) {
                    if (v[sz(v) - 2].second <= v.back().second) {
                        swap(v.back(), v[sz(v) - 2]);
                    }
                    v.pop_back();
                }
                else break;
            }

            while (sz(v) >= 3 && cross(v.back(), v[sz(v) - 2]) < cross(v[sz(v) - 2], v[sz(v) - 3])) {
                swap(v.back(), v[sz(v) - 2]);
                v.pop_back();
            }

            while (ptr[k] < sz(v) - 2 && cross(v[ptr[k]], v[ptr[k] + 1]) < S[i]) {
                ++ptr[k];
            }

            int dp = S[v[ptr[k]].first] * S[i] + v[ptr[k]].second;

            par[i][k] = v[ptr[k]].first;
            // printf("par[%lld][%lld] : %lld\n", i, k, par[i][k]);

            line[k].push_back(pi(i, dp - S[i] * S[i]));

            if (i == n && k == K) ans = dp;
        }
    }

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