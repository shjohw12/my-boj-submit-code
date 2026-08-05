#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



int par[100100];
int rnk[100100];
int W[100100];
int S[100100];
vector<pi> v[100100];

int Find(int x) {
    while (par[x] != -1) {
        x = par[x];
    }
    return x;
}

int lv(int x) {
    int ret = 0;
    while (par[x] != -1) {
        x = par[x];
        ++ret;
    }
    return ret;
}

void Union(int x, int y, int w) {
    x = Find(x), y = Find(y);
    if (x != y) {
        if (rnk[x] > rnk[y]) {
            swap(x, y);
        }
        par[x] = y;
        W[x] = w;
        S[y] += S[x];
        if (rnk[x] == rnk[y]) {
            ++rnk[y];
        }
        v[y].emplace_back(w, S[y]);
    }
}

pi getlca(int x, int y) {
    int lx = lv(x), ly = lv(y);
    int d = lx - ly;
    if (lx < ly) {
        swap(x, y);
        d = -d;
    }

    int mx = 0;

    while (d--) {
        mx = max(mx, W[x]);
        x = par[x];
    }


    while (x != y) {
        mx = max({ mx,W[x],W[y] });
        x = par[x], y = par[y];
    }

    return pi(x, mx);
}


signed main() {
    ios::sync_with_stdio(0); cin.tie(0);




    int n, m; cin >> n >> m;
    using ti = tuple<int, int, int>;
    vector<ti> edge(m);
    for (auto &[k, i, j] : edge) {
        cin >> i >> j >> k;
    }

    sort(all(edge));

    memset(par, -1, sizeof(par));
    fill(S, S + 100100, 1);


    for (auto &[w, x, y] : edge) {
        Union(x, y, w);
    }

    int Q; cin >> Q;

    while (Q--) {
        int x, y; cin >> x >> y;
        if (Find(x) != Find(y)) {
            cout << -1 << '\n';
        }
        else {
            auto [lca, val] = getlca(x, y);
            auto it = prev(lower_bound(all(v[lca]), pi(val, inf)));
            cout << val << ' ' << it->second << '\n';
        }
    }





    return 0;
}