#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



const int mod = int(1e9) + 7;

void add(int &a, int b) {
    a += b;
    if (a >= mod) {
        a -= mod;
    }
    else if (a < 0) {
        a += mod;
    }
}

void mul(int &a, int b) {
    a = a * b % mod;
}


int A[100100];
int tree[100100 * 4];
int lazy1[100100 * 4];
int lazy2[100100 * 4];
int lazy3[100100 * 4];


void init(int nidx, int st, int en) {
    if (st == en) {
        tree[nidx] = A[st];
        return;
    }
    int mid = (st + en) / 2;
    init(nidx * 2, st, mid);
    init(nidx * 2 + 1, mid + 1, en);
    tree[nidx] = tree[nidx * 2] + tree[nidx * 2 + 1];
    add(tree[nidx], 0);
}


void prop(int nidx, int st, int en) {
    if (lazy3[nidx]) {
        tree[nidx] = (en - st + 1) * lazy3[nidx] % mod;
    }

    if (lazy2[nidx] != 1) {
        mul(tree[nidx], lazy2[nidx]);
    }

    if (lazy1[nidx]) {
        add(tree[nidx], (en - st + 1) * lazy1[nidx] % mod);
    }

    if (st == en) {
        lazy2[nidx] = 1;
        lazy3[nidx] = lazy1[nidx] = 0;
        return;
    }


    if (lazy3[nidx]) {
        lazy1[nidx * 2] = lazy1[nidx * 2 + 1] = 0;
        lazy2[nidx * 2] = lazy2[nidx * 2 + 1] = 1;
        lazy3[nidx * 2] = lazy3[nidx * 2 + 1] = lazy3[nidx];
    }

    if (lazy2[nidx] != 1) {
        mul(lazy1[nidx * 2], lazy2[nidx]);
        mul(lazy2[nidx * 2], lazy2[nidx]);
        mul(lazy1[nidx * 2 + 1], lazy2[nidx]);
        mul(lazy2[nidx * 2 + 1], lazy2[nidx]);
    }

    if (lazy1[nidx]) {
        add(lazy1[nidx * 2], lazy1[nidx]);
        add(lazy1[nidx * 2 + 1], lazy1[nidx]);
    }

    lazy2[nidx] = 1;
    lazy3[nidx] = lazy1[nidx] = 0;
}

void update(int nidx, int st, int en, int le, int ri, int t, int val) {
    prop(nidx, st, en);
    if (le > ri || en < le || st > ri) {
        return;
    }

    if (le <= st && en <= ri) {
        if (t == 1) {
            add(tree[nidx], (en - st + 1) * val % mod);
            if (st != en) {
                add(lazy1[nidx * 2], val);
                add(lazy1[nidx * 2 + 1], val);
            }
        }
        else if (t == 2) {
            mul(tree[nidx], val);
            if (st != en) {
                mul(lazy1[nidx * 2], val);
                mul(lazy2[nidx * 2], val);
                mul(lazy1[nidx * 2 + 1], val);
                mul(lazy2[nidx * 2 + 1], val);
            }
        }
        else if (t == 3) {
            tree[nidx] = (en - st + 1) * val % mod;
            if (st != en) {
                lazy1[nidx * 2] = lazy1[nidx * 2 + 1] = 0;
                lazy2[nidx * 2] = lazy2[nidx * 2 + 1] = 1;
                lazy3[nidx * 2] = lazy3[nidx * 2 + 1] = val;
            }
        }
        else {
            throw;
        }
        // cout << st << ' ' << en << ' ' << tree[nidx] << '\n' << endl;
        return;
    }

    int mid = (st + en) / 2;

    update(nidx * 2, st, mid, le, ri, t, val);
    update(nidx * 2 + 1, mid + 1, en, le, ri, t, val);
    tree[nidx] = tree[nidx * 2] + tree[nidx * 2 + 1];
    add(tree[nidx], 0);
    // cout << st << ' ' << en << ' ' << tree[nidx] << '\n' << endl;
}



int solve(int nidx, int st, int en, int le, int ri) {
    prop(nidx, st, en);
    if (le > ri || en < le || st > ri) {
        return 0;
    }

    if (le <= st && en <= ri) {
        return tree[nidx];
    }
    int mid = (st + en) / 2;

    int ret = solve(nidx * 2, st, mid, le, ri) + solve(nidx * 2 + 1, mid + 1, en, le, ri);
    add(ret, 0);

    return ret;
}



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> A[i];
    }

    init(1, 1, n);

    fill(&lazy2[0], &lazy2[0] + 100100 * 4, 1);

    int Q; cin >> Q;
    while (Q--) {
        int t; cin >> t;
        if (t <= 3) {
            int x, y, v; cin >> x >> y >> v;
            update(1, 1, n, x, y, t, v);
        }
        else {
            int x, y; cin >> x >> y;
            cout << solve(1, 1, n, x, y) << '\n';
        }
    }


    return 0;
}