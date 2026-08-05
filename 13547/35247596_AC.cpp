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


int A[100100];



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);



    int n; cin >> n;
    for (int i = 0; i < n; i++) {
        cin >> A[i];
    }

    int Q; cin >> Q;
    vector<Query> query(Q);
    for (int i = 0; i < Q; i++) {
        auto &[l, r, idx] = query[i];
        cin >> l >> r;
        --l, --r;
        idx = i;
    }

    sort(all(query));

    vector<int> res(Q);

    vector<int> Cnt(1001001);

    for (int q = 0, lp = 0, rp = -1, ans = 0; q < Q; q++) {
        auto [l, r, idx] = query[q];

        while (rp < r) {
            ++rp;
            ++Cnt[A[rp]];
            if (Cnt[A[rp]] == 1) {
                ++ans;
            }
        }
        while (l < lp) {
            --lp;
            ++Cnt[A[lp]];
            if (Cnt[A[lp]] == 1) {
                ++ans;
            }
        }
        while (rp > r) {
            if (Cnt[A[rp]] == 1) {
                --ans;
            }
            --Cnt[A[rp]];
            --rp;
        }
        while (l > lp) {
            if (Cnt[A[lp]] == 1) {
                --ans;
            }
            --Cnt[A[lp]];
            ++lp;
        }

        res[idx] = ans;
    }

    for (int i = 0; i < Q; i++) {
        cout << res[i] << '\n';
    }




    return 0;
}