#include<bits/stdc++.h>
using namespace std;


vector<int> adj[250250];
int treepar[250250];

void dfs(int cur) {
    // cerr << "**" << cur << "**" << endl;

    for (auto nxt : adj[cur]) {
        if (treepar[cur] != nxt) {
            treepar[nxt] = cur;
            dfs(nxt);
        }
    }
}

int par[250250];
int comp_size[250250];

int res;

int Find(int x) {
    if (par[x] == -1) {
        return x;
    }
    par[x] = Find(par[x]);
    return par[x];
}

inline int cal(int x) {
    return x * (x - 1) / 2;
}


void Union(int x, int y) {
    x = Find(x), y = Find(y);
    if (x != y) {
        res -= cal(comp_size[x]);
        res -= cal(comp_size[y]);
        par[x] = y;
        comp_size[y] += comp_size[x];
        res += cal(comp_size[y]);
    }
}

int main() {
    int n; cin >> n;
    // freopen("output.txt", "w", stdout);

    for (int i = 1; i < n; i++) {
        int a, b; cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    int Q; cin >> Q;

#define all(x) (x).begin(),(x).end()

    memset(par, -1, sizeof(par));
    fill(&comp_size[0], &comp_size[0] + 250250, 1);

    dfs(1);
    vector<int> v;

    while (Q--) {
        int K; cin >> K;
        v.resize(K);
        for (auto &x : v) {
            cin >> x;
        }
        sort(all(v));

        res = 0;

        for (auto x : v) {
            if (binary_search(all(v), treepar[x])) {
                // cerr << "**" << x << "**" << endl;
                Union(x, treepar[x]);
            }
        }


        cout << res << '\n';

        for (auto x : v) {
            par[x] = -1;
            comp_size[x] = 1;
        }
    }



    return 0;
}