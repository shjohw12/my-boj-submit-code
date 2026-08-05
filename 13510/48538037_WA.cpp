#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;

const int inf = 1e18;

array<int, 3> edges[100100];

vector<int> adj[100100];
int par[100100], sub[100100];
int in[100100], inv[100100];
int mxchd[100100];
int top[100100];
int dep[100100];

void getsub(int cur) {
    sub[cur] = 1;

    for (auto nxt : adj[cur]) {
        if (par[cur] != nxt) {
            par[nxt] = cur;
            getsub(nxt);
            sub[cur] += sub[nxt];

            if (sub[nxt] > sub[mxchd[cur]]) {
                mxchd[cur] = nxt;
            }
        }
    }
}

int num = 0;

void hld(int cur) {
    ++num;
    in[cur] = num;
    inv[num] = cur;

    for (auto nxt : adj[cur]) {
        if (par[cur] != nxt) {
            if (nxt == mxchd[cur]) {
                top[nxt] = top[cur];
                dep[nxt] = dep[cur];
            }
            else {
                top[nxt] = nxt;
                dep[nxt] = dep[cur] + 1;
            }

            hld(nxt);
        }
    }
}


// int getlca(int a, int b) {
//     while (top[a] != top[b]) {
//         if (dep[a] < dep[b]) {
//             swap(a, b);
//         }
//         a = par[top[a]];
//     }

//     return in[a] < in[b] ? a : b;
// }

int tree[100100 * 2];

int tree_sz, tree_base;


int solve(int le, int ri) {
    le += tree_sz - tree_base;
    ri += tree_sz - tree_base;

    int ret = -inf;

    while (le <= ri) {
        if (le & 1) {
            ret = max(ret, tree[le]);
            ++le;
        }

        if (~ri & 1) {
            ret = max(ret, tree[ri]);
            --ri;
        }

        le >>= 1, ri >>= 1;
    }

    return ret;
}


void update(int idx, int val) {
    idx += tree_sz - tree_base;
    tree[idx] = val;
    idx >>= 1;
    while (idx > 0) {
        tree[idx] = max(tree[idx << 1], tree[idx << 1 | 1]);
        idx >>= 1;
    }
}


int getans(int a, int b) {
    int ret = 0;

    while (top[a] != top[b]) {
        if (dep[a] < dep[b]) {
            swap(a, b);
        }

        int l = in[top[a]];
        int r = in[a];
        ret = max(ret, solve(l + 1, r));

        a = par[top[a]];
    }

    int l = in[a];
    int r = in[b];
    if (l > r) {
        swap(l, r);
    }

    ret = max(ret, solve(l + 1, r));

    return ret;
}



signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

#ifdef LOCAL
    freopen("output.txt", "w", stdout);
#endif



    int n; cin >> n;
    for (int i = 1; i < n; i++) {
        int a, b, c; cin >> a >> b >> c;
        edges[i] = { a,b,c };
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    getsub(1);
    top[1] = 1;
    hld(1);

    tree_sz = n;
    tree_base = 1;

    for (int i = 1; i < n; i++) {
        int chd = edges[i][0];
        if (par[chd] != edges[i][1]) {
            chd = edges[i][1];
        }

        int w = edges[i][2];
        int idx = in[chd];

        tree[n + idx - tree_base] = w;
    }

    for (int i = n - 1; i > 0; i--) {
        tree[i] = max(tree[i << 1], tree[i << 1 | 1]);
    }

    int Q; cin >> Q;
    while (Q--) {
        int t, a, b; cin >> t >> a >> b;
        if (t == 1) {
            // a번 간선의 비용을 b로 바꾼다
            int chd = edges[a][0];
            if (par[chd] != edges[a][1]) {
                chd = edges[a][1];
            }

            update(in[chd], b);
        }
        else {
            assert(a != b);
            cout << getans(a, b) << '\n';
        }
    }







    return 0;
}

