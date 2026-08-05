#include<bits/stdc++.h>

using namespace std;

struct edge {
    int w, u, v;

    bool operator<(const edge &O) const {
        return w > O.w;
    }
};

struct node {
    map<int, int> cnt;
};

vector<node> nodes;

vector<int> par;

vector<int> C;


int Find(int x) {
    if (par[x] == -1) {
        return x;
    }
    par[x] = Find(par[x]);
    return par[x];
}

vector<long long> res;

void Union(int w, int x, int y) {
    x = Find(x);
    y = Find(y);
    if (x == y) {
        return;
    }
    if (nodes[x].cnt.size() > nodes[y].cnt.size()) {
        swap(x, y);
    }

    for (auto [k, v]: nodes[x].cnt) {
        res[k] += (long long) w * v * nodes[y].cnt[k];
        nodes[y].cnt[k] += v;
    }

    par[x] = y;
}


int main() {
#ifdef LOCAL
    freopen("input.txt", "r", stdin);
#endif

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, K, M;
    cin >> n >> K >> M;

    C.resize(n);
    for (auto &x: C) {
        cin >> x;
        --x;
    }


    vector<edge> edges(M);
    for (auto &x: edges) {
        cin >> x.u >> x.v >> x.w;
        --x.u;
        --x.v;
    }

    sort((edges).begin(), (edges).end());

    res.resize(K);
    par.resize(n, -1);
    nodes.resize(n);
    for (int i = 0; i < n; i++) {
        nodes[i].cnt[C[i]] = 1;
    }

    for (auto [w, u, v]: edges) {
        Union(w, u, v);
    }

    for (int i = 0; i < K; i++) {
        cout << res[i] << '\n';
    }

    return 0;
}