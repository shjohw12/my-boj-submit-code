#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


double cross(pi a, pi b) {
    return (a.second - b.second) / double(b.first - a.first);
}


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n, A, B, C; cin >> n >> A >> B >> C;
    vector<int> S(n + 5);
    vector<int> dp(n + 5);
    // S[0] = 0, dp[0] = 0;

    for (int i = 1; i <= n; i++) {
        cin >> S[i]; S[i] += S[i - 1];
    }

    deque<pi> line(1, pi(0, 0));

    for (int i = 1; i <= n; i++) {
        while (sz(line) >= 3 && cross(line.back(), line[sz(line) - 2]) < cross(line[sz(line) - 2], line[sz(line) - 3])) {
            swap(line.back(), line[sz(line) - 2]);
            line.pop_back();
        }

        while (sz(line) >= 2 && cross(line[0], line[1]) < S[i]) {
            line.pop_front();
        }

        dp[i] = line[0].first * S[i] + line[0].second + A * S[i] * S[i] + B * S[i] + C;
        line.push_back(pi(-2 * A * S[i], dp[i] - B * S[i] + A * S[i] * S[i]));
    }

    cout << dp[n] << '\n';

    return 0;
}