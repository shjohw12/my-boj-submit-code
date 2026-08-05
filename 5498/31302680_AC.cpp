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

    int n, S; cin >> n >> S;

    vector<int> T(n + 5), F(n + 5), dp(n + 5);

    for (int i = 1; i <= n; i++) {
        cin >> T[i] >> F[i];
        T[i] += T[i - 1], F[i] += F[i - 1];
    }

    deque<pi> v(1, pi(0, 0));

    auto cross = [&](pi l, pi r) ->double {
        return (r.second - l.second) / double(l.first - r.first);
    };

    for (int i = 1; i <= n; i++) {
        while (sz(v) >= 3 && cross(v[sz(v) - 3], v[sz(v) - 2]) > cross(v[sz(v) - 2], v[sz(v) - 1])) {
            swap(v[sz(v) - 2], v[sz(v) - 1]);
            v.pop_back();
        }

        while (sz(v) >= 2 && cross(v[0], v[1]) < S + T[i]) {
            v.pop_front();
        }

        dp[i] = v[0].first * (S + T[i]) + v[0].second + S * F[n] + T[i] * F[i];

        v.push_back(pi(-F[i], dp[i]));
    }

    cout << dp[n] << '\n';

    return 0;
}