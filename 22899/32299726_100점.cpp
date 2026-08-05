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
    vector<int> A(n + 5);
    for (int i = 1; i <= n; i++) cin >> A[i];

    vector<vector<int>> v(n + 5);

    for (int i = 1; i <= n; i++) {
        int b; cin >> b;
        v[A[i]].push_back(b);
    }


    priority_queue<pi, vector<pi>, greater<pi>> pq;

    for (int i = 1; i <= n; i++) {
        sort(all(v[i]));
        if (sz(v[i])) pq.push(pi(0, i));
    }


    priority_queue<int> mx;
    int sum = 0;

    for (int L = 1; L <= n; L++) {
        while (sz(pq) && pq.top().first == L - 1) {
            auto [_, i] = pq.top(); pq.pop();
            sum += v[i][L - 1];
            mx.push(v[i][L - 1]);
            if (sz(v[i]) > L) pq.push(pi(L, i));
        }

        if (sz(mx) < K) cout << -1 << ' ';
        else {
            while (sz(mx) > K) {
                sum -= mx.top(); mx.pop();
            }
            cout << sum << ' ';
        }
    }

    cout << '\n';

    return 0;
}