#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;


const int MAXN = 100100;

vector<int> adj[MAXN + 5];
int par[MAXN + 5], sub[MAXN + 5];
int in[MAXN + 5], inv[MAXN + 5], top[MAXN + 5], dep[MAXN + 5];
int num = 0;

// i를 루트로 하는 서브트리
// in[i] ~ in[i] + sub[i] - 1

// i를 포함하는 체인의 꼭대기 정점부터 i까지
// in[top[i]] ~ in[i]


void getsub(int cur) {
    sub[cur] = 1;

    if (sz(adj[cur]) >= 2 && adj[cur][0] == par[cur]) {
        swap(adj[cur][0], adj[cur][1]);
    }

    for (int i = 0; i < sz(adj[cur]); i++) {
        if (adj[cur][i] == par[cur]) {
            continue;
        }
        par[adj[cur][i]] = cur;
        getsub(adj[cur][i]);
        sub[cur] += sub[adj[cur][i]];
        if (sub[adj[cur][i]] > sub[adj[cur][0]]) {
            swap(adj[cur][i], adj[cur][0]);
        }
    }
}

void hld(int cur) {
    in[cur] = ++num;
    inv[num] = cur;

    for (auto nxt : adj[cur]) {
        if (nxt == par[cur]) {
            continue;
        }
        top[nxt] = nxt == adj[cur][0] ? top[cur] : nxt;
        dep[nxt] = dep[cur] + (nxt != adj[cur][0]);
        hld(nxt);
    }
}


int tree[100100 * 4];
int lazy[100100 * 4];

void prop(int nidx, int st, int en) {
    if (lazy[nidx] == -1) {
        return;
    }

    tree[nidx] = (en - st + 1) * lazy[nidx];
    if (st != en) {
        lazy[nidx * 2] = lazy[nidx * 2 + 1] = lazy[nidx];
    }

    lazy[nidx] = -1;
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

    return solve(nidx * 2, st, mid, le, ri) + solve(nidx * 2 + 1, mid + 1, en, le, ri);
}

void update(int nidx, int st, int en, int le, int ri, int val) {
    prop(nidx, st, en);

    if (le > ri || en < le || st > ri) {
        return;
    }

    if (le <= st && en <= ri) {
        tree[nidx] = (en - st + 1) * val;

        if (st != en) {
            lazy[nidx * 2] = lazy[nidx * 2 + 1] = val;
        }
        return;
    }

    int mid = (st + en) / 2;

    update(nidx * 2, st, mid, le, ri, val);
    update(nidx * 2 + 1, mid + 1, en, le, ri, val);
    tree[nidx] = tree[nidx * 2] + tree[nidx * 2 + 1];
}



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n; cin >> n;
    for (int i = 1; i <= n; i++) {
        int p; cin >> p;
        if (i != 1) {
            adj[p].push_back(i);
        }
    }

    getsub(1);
    hld(1);

    memset(lazy, -1, sizeof(lazy));

    update(1, 1, num, 1, num, 1);

    int Q; cin >> Q;
    while (Q--) {
        int t, a; cin >> t >> a;
        int L = in[a] + 1, R = in[a] + sub[a] - 1;
        if (t == 1) {
            if (L <= R) {
                update(1, 1, num, L, R, 1);
            }
        }
        else if (t == 2) {
            if (L <= R) {
                update(1, 1, num, L, R, 0);
            }
        }
        else if (t == 3) {
            if (L <= R) {
                cout << solve(1, 1, num, L, R) << '\n';
            }
            else {
                cout << 0 << '\n';
            }
        }
    }






    return 0;
}