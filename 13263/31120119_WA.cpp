#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

using ld = long double;

ld cross(pi a, pi b) {
    return (b.second - a.second) / ld(a.first - b.first);
}


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n; cin >> n;
    vector<int> A(n + 5), B(n + 5);
    for (int i = 1; i <= n; i++) cin >> A[i];
    for (int i = 1; i <= n; i++) cin >> B[i];

    vector<int> dp(n + 5);

    deque<pi> line(1, pi(B[1], 0));

    for (int i = 2; i <= n; i++) {
        while (sz(line) >= 3 && cross(line.back(), line[sz(line) - 1]) < cross(line[sz(line) - 1], line[sz(line) - 2])) {
            swap(line.back(), line[sz(line) - 1]);
            line.pop_back();
        }

        while (sz(line) >= 2 && cross(line[0], line[1]) < A[i]) line.pop_front();

        dp[i] = A[i] * line[0].first + line[0].second;

        line.push_back(pi(B[i], dp[i]));
    }

    cout << dp[n] << '\n';

    return 0;
}