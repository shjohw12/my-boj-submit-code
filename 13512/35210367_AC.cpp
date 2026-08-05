#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



vector<int> adj[100100];
int par[100100], sub[100100];

int in[100100], inv[100100], top[100100], dep[100100];
int num = 0;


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
    ++num;
    in[cur] = num;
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


int color[100100];
int tree[100100 * 4];

void update(int nidx, int st, int en, int idx, int val) {
    if (st == en) {
        tree[nidx] = val;
        return;
    }

    int mid = (st + en) / 2;
    if (idx <= mid) {
        update(nidx * 2, st, mid, idx, val);
    }
    else {
        update(nidx * 2 + 1, mid + 1, en, idx, val);
    }

    tree[nidx] = tree[nidx * 2] + tree[nidx * 2 + 1];
}

int solve(int nidx, int st, int en, int le, int ri) {
    if (le > ri || st > ri || en < le) {
        return 0;
    }

    if (le <= st && en <= ri) {
        return tree[nidx];
    }

    int mid = (st + en) / 2;

    return solve(nidx * 2, st, mid, le, ri) + solve(nidx * 2 + 1, mid + 1, en, le, ri);
}

int find_kth(int le, int ri, int k) {
    if (le == ri) {
        return le;
    }

    int mid = (le + ri) / 2;

    int L = solve(1, 1, num, le, mid);
    if (L >= k) {
        return find_kth(le, mid, k);
    }

    return find_kth(mid + 1, ri, k - L);
}


int getans(int cur) {
    int ret = -1;


    while (cur) {
        int L = in[top[cur]], R = in[cur];
        if (solve(1, 1, num, L, R) > 0) {
            ret = inv[find_kth(L, R, 1)];
        }
        cur = par[top[cur]];
    }

    return ret;
}



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n; cin >> n;
    for (int i = 1; i < n; i++) {
        int a, b; cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    getsub(1);
    hld(1);

    int Q; cin >> Q;
    while (Q--) {
        int t, x; cin >> t >> x;
        if (t == 1) {
            color[x] ^= 1;
            update(1, 1, num, in[x], color[x]);
        }
        else if (t == 2) {
            cout << getans(x) << '\n';
        }
        else {
            throw;
        }
    }






    return 0;
}