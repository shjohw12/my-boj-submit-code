#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



struct Query {
    int l, r, idx;
    bool operator<(Query O) {
        if ((l >> 8) != (O.l >> 8)) {
            return l < O.l;
        }
        return r < O.r;
    }
};



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n, k; cin >> n >> k;
    vector<int> a(n + 5);

    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        a[i] ^= a[i - 1];
    }

    int Q; cin >> Q;
    vector<Query> query(Q);
    for (int i = 0; i < Q; i++) {
        auto &[l, r, idx] = query[i];
        cin >> l >> r;
        idx = i;
    }

    sort(all(query));

    vector<ll> res(Q);

    ll ans = 0;

    vector<int> lcnt(1 << 20);
    vector<int> rcnt(1 << 20);

    for (int q = 0, lp = 1, rp = 0; q < Q; q++) {
        auto [l, r, idx] = query[q];

        while (rp < r) {
            ++rp;
            ++rcnt[a[rp]];
            ++lcnt[a[rp - 1]];
            ans += lcnt[a[rp] ^ k];
        }
        while (l < lp) {
            --lp;
            ++rcnt[a[lp]];
            ++lcnt[a[lp - 1]];
            ans += rcnt[a[lp - 1] ^ k];
        }
        while (rp > r) {
            ans -= lcnt[a[rp] ^ k];
            --rcnt[a[rp]];
            --lcnt[a[rp - 1]];
            --rp;
        }
        while (l > lp) {
            ans -= rcnt[a[lp - 1] ^ k];
            --rcnt[a[lp]];
            --lcnt[a[lp - 1]];
            ++lp;
        }

        res[idx] = ans;
    }


    for (int i = 0; i < Q; i++) {
        cout << res[i] << '\n';
    }


    return 0;
}