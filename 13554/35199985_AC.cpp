#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


struct Query {
    int l, r, k, idx;
    bool operator<(Query O) {
        if (l / 300 != O.l / 300) {
            return l < O.l;
        }
        return r < O.r;
    }
};

int SZ = 100000;

int A[100100];
int B[100100];

int Atree[100100];
int Btree[100100];


void update(int *T, int x, int val) {
    for (int i = x; i <= SZ; i += i & -i) {
        T[i] += val;
    }
}

int solve(int *T, int x) {
    int ret = 0;
    for (int i = x; i; i -= i & -i) {
        ret += T[i];
    }
    return ret;
}

int rsum(int *T, int L, int R) {
    if (L > R) {
        return 0;
    }
    return solve(T, R) - solve(T, L - 1);
}



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n; cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> A[i];
    }
    for (int i = 1; i <= n; i++) {
        cin >> B[i];
    }

    int Q; cin >> Q;
    vector<Query> query(Q);

    for (int i = 0; i < Q; i++) {
        auto &[l, r, k, idx] = query[i];
        cin >> l >> r >> k;
        idx = i;
    }

    sort(all(query));

    vector<int> res(Q);

    for (int q = 0, lp = 1, rp = 0; q < Q; q++) {
        auto [l, r, k, idx] = query[q];

        while (rp < r) {
            ++rp;
            update(Atree, A[rp], 1);
            update(Btree, B[rp], 1);
        }
        while (lp > l) {
            --lp;
            update(Atree, A[lp], 1);
            update(Btree, B[lp], 1);
        }
        while (rp > r) {
            update(Atree, A[rp], -1);
            update(Btree, B[rp], -1);
            --rp;
        }
        while (lp < l) {
            update(Atree, A[lp], -1);
            update(Btree, B[lp], -1);
            ++lp;
        }

        // 둘다 k이하, 하나만 k이하
        int sq = sqrt(k);

        int ans = solve(Atree, sq) * solve(Btree, sq);

        for (int i = 1; i <= sq; i++) {
            ans += rsum(Atree, i, i) * rsum(Btree, sq + 1, k / i);
            ans += rsum(Btree, i, i) * rsum(Atree, sq + 1, k / i);
        }

        res[idx] = ans;
    }

    for (int i = 0; i < Q; i++) {
        cout << res[i] << '\n';
    }


    return 0;
}