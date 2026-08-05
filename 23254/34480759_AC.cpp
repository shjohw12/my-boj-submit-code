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


    int n, m; cin >> n >> m;
    vector<int> a(m), b(m);
    for (auto &i : a) {
        cin >> i;
    }

    for (auto &i : b) {
        cin >> i;
    }

    int res = accumulate(all(a), 0LL);

    priority_queue<pi> pq;

    for (int i = 0; i < m; i++) {
        if (a[i] == 100) {
            continue;
        }
        if (a[i] + b[i] > 100) {
            pq.push(pi(100 - a[i], a[i]));
        }
        else {
            pq.push(pi(b[i], a[i]));
        }
    }

    n *= 24;

    while (sz(pq) && n) {
        auto [inc, cur] = pq.top(); pq.pop();

        int t = (100 - cur) / inc;

        if (n <= t) {
            res += n * inc;
            break;
        }

        res += t * inc;

        if (cur + t * inc < 100) {
            pq.push(pi(100 - cur + t * inc, cur + t * inc));
        }

        n -= t;
    }


    cout << res << '\n';





    return 0;
}