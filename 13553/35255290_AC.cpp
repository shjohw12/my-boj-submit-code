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


int tree[100100];

const int SZ = 100'000;

void update(int idx, int val) {
    for (; idx <= SZ; idx += idx & -idx) {
        tree[idx] += val;
    }
}

int solve(int idx) {
    int ret = 0;
    for (; idx; idx -= idx & -idx) {
        ret += tree[idx];
    }
    return ret;
}

int solve(int L, int R) {
    if (L < 1) {
        L = 1;
    }
    if (R > SZ) {
        R = SZ;
    }
    return max(solve(R) - solve(L - 1), int(0));
}


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n, k; cin >> n >> k;
    vector<int> a(n + 5);

    for (int i = 1; i <= n; i++) {
        cin >> a[i];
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

    for (int q = 0, lp = 1, rp = 0; q < Q; q++) {
        auto [l, r, idx] = query[q];


        while (rp < r) {
            ++rp;
            ans += solve(a[rp] - k, a[rp] + k);
            update(a[rp], 1);
        }
        while (l < lp) {
            --lp;
            ans += solve(a[lp] - k, a[lp] + k);
            update(a[lp], 1);
        }
        while (rp > r) {
            update(a[rp], -1);
            ans -= solve(a[rp] - k, a[rp] + k);
            --rp;
        }
        while (l > lp) {
            update(a[lp], -1);
            ans -= solve(a[lp] - k, a[lp] + k);
            ++lp;
        }

        res[idx] = ans;
    }


    for (int i = 0; i < Q; i++) {
        cout << res[i] << '\n';
    }




    return 0;
}