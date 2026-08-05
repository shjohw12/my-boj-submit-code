#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



struct node {
    int pf, sf, mx, all;
};

int A[100100];
int S[100100];
node tree[100100 * 4];

void init(int nidx, int st, int en) {
    if (st == en) {
        tree[nidx] = { A[st], A[st], A[st], A[st] };
        return;
    }

    int mid = (st + en) / 2;

    init(nidx << 1, st, mid);
    init(nidx << 1 | 1, mid + 1, en);

    node &ln = tree[nidx << 1], &rn = tree[nidx << 1 | 1];

    tree[nidx].pf = max(ln.pf, ln.all + rn.pf);
    tree[nidx].sf = max(rn.sf, rn.all + ln.sf);
    tree[nidx].mx = max({ ln.mx, rn.mx, ln.sf + rn.pf });
    tree[nidx].all = ln.all + rn.all;
}

node solve(int nidx, int st, int en, int le, int ri) {
    if (le > ri || st > ri || en < le) {
        return { minf, minf, minf, 0 };
    }

    if (le <= st && en <= ri) {
        return tree[nidx];
    }

    node ret;

    int mid = (st + en) / 2;

    node ln = solve(nidx << 1, st, mid, le, ri), rn = solve(nidx << 1 | 1, mid + 1, en, le, ri);

    ret.pf = max(ln.pf, ln.all + rn.pf);
    ret.sf = max(rn.sf, rn.all + ln.sf);
    ret.mx = max({ ln.mx, rn.mx, ln.sf + rn.pf });
    ret.all = ln.all + rn.all;

    return ret;
}



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n; cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> A[i];
        S[i] = A[i];
        S[i] += S[i - 1];
    }


    init(1, 1, n);


    int Q; cin >> Q;
    while (Q--) {
        int x1, y1, x2, y2; cin >> x1 >> y1 >> x2 >> y2;

        if (y1 < x2) {
            cout << solve(1, 1, n, x1, y1).sf + solve(1, 1, n, x2, y2).pf - (S[x2 - 1] - S[y1]) << '\n';
        }
        else {
            if (y1 > y2) {
                y1 = y2;
            }

            int res = solve(1, 1, n, x1, x2 - 1).sf + solve(1, 1, n, x2, y2).pf;
            res = max(res, solve(1, 1, n, x2, y1).mx);
            res = max(res, solve(1, 1, n, x2, y1).sf + solve(1, 1, n, y1 + 1, y2).pf);

            cout << res << '\n';
        }

    }





    return 0;
}