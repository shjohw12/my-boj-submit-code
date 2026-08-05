#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
const int inf = 1e18;


int arr[1001001];
int tree[1001001 * 4];
int lazy[1001001 * 4];

void init(int nidx, int st, int en) {
    if (st == en) {
        tree[nidx] = arr[st];
        return;
    }
    int mid = (st + en) >> 1;

    init(nidx << 1, st, mid);
    init(nidx << 1 | 1, mid + 1, en);

    tree[nidx] = tree[nidx << 1] + tree[nidx << 1 | 1];
}


void prop(int nidx, int st, int en) {
    if (lazy[nidx] != 0) {
        tree[nidx] += (en - st + 1) * lazy[nidx];
        if (st != en) {
            lazy[nidx << 1] += lazy[nidx];
            lazy[nidx << 1 | 1] += lazy[nidx];
        }
        lazy[nidx] = 0;
    }
}

int le, ri;

int solve(int nidx, int st, int en) {
    prop(nidx, st, en);

    if (st > ri || en < le || le > ri) {
        return 0;
    }
    if (le <= st && en <= ri) {
        return tree[nidx];
    }
    int mid = (st + en) >> 1;

    int ret = solve(nidx << 1, st, mid) + solve(nidx << 1 | 1, mid + 1, en);

    return ret;
}

int adding;

void update(int nidx, int st, int en) {
    prop(nidx, st, en);

    if (st > ri || en < le || le > ri) {
        return;
    }

    if (le <= st && en <= ri) {
        tree[nidx] += (en - st + 1) * adding;
        if (st != en) {
            lazy[nidx << 1] += adding;
            lazy[nidx << 1 | 1] += adding;
        }
        return;
    }

    int mid = (st + en) >> 1;
    update(nidx << 1, st, mid);
    update(nidx << 1 | 1, mid + 1, en);

    tree[nidx] = tree[nidx << 1] + tree[nidx << 1 | 1];
}




signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

#ifdef LOCAL
    freopen("output.txt", "w", stdout);
#endif

    int n, m, k; cin >> n >> m >> k;

    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    init(1, 0, n - 1);

    m += k;

    while (m--) {
        int a; cin >> a;
        if (a == 1) {
            int b, c, d; cin >> b >> c >> d;
            --b, --c;
            le = b, ri = c, adding = d;
            update(1, 0, n - 1);
        }
        else {
            int b, c; cin >> b >> c;
            --b, --c;
            le = b, ri = c;
            cout << solve(1, 0, n - 1) << '\n';
        }
    }





    return 0;
}

