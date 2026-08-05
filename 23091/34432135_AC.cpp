#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

const array<int, 32> O = { 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 };

vector<pi> adj[100100];
int par[100100];
int parw[100100];
int wei[100100];
int euler[100100 * 2];
int L[100100], R[100100];
int num = 0;


void geteuler(int cur) {
    ++num;
    euler[num] = cur;
    L[cur] = num;

    for (auto [w, nxt] : adj[cur]) {
        if (nxt == par[cur]) {
            continue;
        }
        par[nxt] = cur;
        parw[nxt] = w;
        wei[nxt] = wei[cur] ^ w;
        geteuler(nxt);
    }

    ++num;
    euler[num] = cur;
    R[cur] = num;
}


struct SEG {
    int st, en;
    vector<array<int, 32>> A;
    vector<int> lazy;

    SEG(int st, int en) : st(st), en(en), A((en - st + 1) * 4 + 5) {}

    SEG(int st, int en, auto origin) : st(st), en(en), A((en - st + 1) * 4 + 5), lazy((en - st + 1) * 4 + 5) {
        init(1, st, en, origin);
    }

    void init(int nidx, int st, int en, auto origin) {
        if (st == en) {
            int node = origin[st];
            A[nidx][wei[node]] = 1;
            return;
        }
        int mid = (st + en) >> 1;

        init(nidx << 1, st, mid, origin);
        init(nidx << 1 | 1, mid + 1, en, origin);

        for (int i = 0; i < 32; i++) {
            A[nidx][i] = A[nidx << 1][i] + A[nidx << 1 | 1][i];
        }
    }

    void prop(int nidx, int st, int en) {
        if (lazy[nidx] == 0) {
            return;
        }

        int la = lazy[nidx];

        array<int, 32> tmp = O;

        for (int i = 0; i < 32; i++) {
            tmp[i ^ la] = A[nidx][i];
        }

        swap(A[nidx], tmp);

        // A[nidx] = lazy[nidx];

        if (st != en) {
            lazy[nidx << 1] ^= la;
            lazy[nidx << 1 | 1] ^= la;

            // lazy[nidx << 1] = lazy[nidx];
            // lazy[nidx << 1 | 1] = lazy[nidx];
        }
        lazy[nidx] = 0;
    }

    array<int, 32> solve(int le, int ri) {
        return solve(1, st, en, le, ri);
    }

    array<int, 32> solve(int nidx, int st, int en, int le, int ri) {
        prop(nidx, st, en);
        if (st > ri || en < le || le > ri) {
            return O;
        }
        if (le <= st && en <= ri) {
            return A[nidx];
        }
        int mid = (st + en) >> 1;

        array<int, 32> lret = solve(nidx << 1, st, mid, le, ri);
        array<int, 32> rret = solve(nidx << 1 | 1, mid + 1, en, le, ri);

        for (int i = 0; i < 32; i++) {
            lret[i] += rret[i];
        }

        return lret;
    }

    void update(int le, int ri, int val) {
        update(1, st, en, le, ri, val);
    }

    void update(int nidx, int st, int en, int le, int ri, int val) {
        prop(nidx, st, en);
        if (st > ri || en < le || le > ri) {
            return;
        }
        if (le <= st && en <= ri) {
            array<int, 32> tmp = O;

            for (int i = 0; i < 32; i++) {
                tmp[i ^ val] = A[nidx][i];
            }

            swap(A[nidx], tmp);

            // A[nidx] = val;

            if (st != en) {
                lazy[nidx << 1] ^= val;
                lazy[nidx << 1 | 1] ^= val;

                // lazy[nidx << 1] = val;
                // lazy[nidx << 1 | 1] = val;
            }
            return;
        }

        int mid = (st + en) >> 1;

        update(nidx << 1, st, mid, le, ri, val);
        update(nidx << 1 | 1, mid + 1, en, le, ri, val);

        for (int i = 0; i < 32; i++) {
            A[nidx][i] = A[nidx << 1][i] + A[nidx << 1 | 1][i];
        }
    }

    // int find_kth(int k) {
    //     return find_kth(1, st, en, k);
    // }

    // int find_kth(int nidx, int st, int en, int k) {
    //     prop(nidx, st, en);

    //     if (st == en) {
    //         return st;
    //     }

    //     int mid = (st + en) >> 1;
    //     prop(nidx << 1, st, mid);

    //     if (A[nidx << 1] >= k) {
    //         return find_kth(nidx << 1, st, mid, k);
    //     }
    //     return find_kth(nidx << 1 | 1, mid + 1, en, k - A[nidx << 1]);
    // }
};


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);



    int n, Q; cin >> n >> Q;
    for (int i = 1; i < n; i++) {
        int a, b, c; cin >> a >> b >> c;
        adj[a].push_back(pi(c, b));
        adj[b].push_back(pi(c, a));
    }

    geteuler(1);

    SEG tree(1, num, euler);


    while (Q--) {

        int type; cin >> type;
        if (type == 1) {
            int a, b, c; cin >> a >> b >> c;
            if (par[a] != b) {
                swap(a, b);
            }

            tree.update(L[a], R[a], parw[a] ^ c);
            parw[a] = c;
        }
        else {
            int C; cin >> C;
            array<int, 32> ret = tree.solve(1, num);
            int res = 0;
            for (int i = 0; i < 32; i++) {
                int j = (C ^ i);
                if (i < j) {
                    res += (ret[i] / 2) * (ret[j] / 2);
                }
            }
            cout << res << '\n';
        }
    }




    return 0;
}