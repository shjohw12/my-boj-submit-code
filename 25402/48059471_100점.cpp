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
int V[1001001];
bool in_S[250250];

long long res;

int Find(int x) {
    if (par[x] == -1) {
        return x;
    }
    par[x] = Find(par[x]);
    return par[x];
}

inline long long cal(int x) {
    return (long long)(x) * (x - 1) / 2;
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
    ios::sync_with_stdio(0);
    cin.tie(0);


    int n; cin >> n;

#ifdef LOCAL
    freopen("output.txt", "w", stdout);
#endif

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

    while (Q--) {
        int K; cin >> K;
        for (int i = 1; i <= K; i++) {
            cin >> V[i];
            in_S[V[i]] = true;
        }
        res = 0;

        for (int i = 1; i <= K; i++) {
            if (in_S[treepar[V[i]]]) {
                Union(V[i], treepar[V[i]]);
            }
        }

        cout << res << '\n';

        for (int i = 1; i <= K; i++) {
            par[V[i]] = -1;
            comp_size[V[i]] = 1;
            in_S[V[i]] = false;
        }
    }



    return 0;
}