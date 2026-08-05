#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



struct SAT {
    int n;
    vector<vector<int>> adj;
    vector<vector<int>> rev;
    vector<bool> vis;
    vector<int> post;

    vector<vector<int>> scc;
    vector<int> sccinv;
    int sccnum = 0;

    vector<bool> tf;

    SAT(int n) : n(n), adj(2 * n + 5), rev(2 * n + 5), vis(2 * n + 5), scc(2 * n + 5), sccinv(2 * n + 5), tf(n + 5) {}

    int na(int x) {
        return 2 * n - 1 - x;
    }

    void addedge(int a, int b) {
        adj[a].push_back(b);
        adj[na(b)].push_back(na(a));

        rev[b].push_back(a);
        rev[na(a)].push_back(na(b));
    }


    void getpost(int cur) {
        vis[cur] = true;

        for (auto nxt : rev[cur]) {
            if (!vis[nxt]) {
                getpost(nxt);
            }
        }
        post.push_back(cur);
    }

    void getscc(int cur) {
        vis[cur] = false;

        scc[sccnum].push_back(cur);
        sccinv[cur] = sccnum;

        for (auto nxt : adj[cur]) {
            if (vis[nxt]) {
                getscc(nxt);
            }
        }
    }


    bool solve() {
        for (int i = 0; i < 2 * n; i++) {
            if (!vis[i]) {
                getpost(i);
            }
        }

        reverse(all(post));

        for (auto i : post) {
            if (vis[i]) {
                ++sccnum;
                getscc(i);
            }
        }


        for (int i = 0; i < n; i++) {
            if (sccinv[na(i)] == sccinv[i]) {
                return false;
            }
        }

        for (int i = 0; i < n; i++) {
            tf[i] = sccinv[i] < sccinv[na(i)];
        }

        return true;
    }
};




signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);



    int n, m; cin >> n >> m;

    SAT sat(n);

    while (m--) {
        int a, b; cin >> a >> b;

        if (a < 0) {
            a = sat.na(-a - 1);
        }
        else {
            --a;
        }

        if (b < 0) {
            b = sat.na(-b - 1);
        }
        else {
            --b;
        }

        sat.addedge(sat.na(a), b);
    }

    if (sat.solve() == false) {
        cout << 0 << '\n';
    }
    else {
        cout << 1 << '\n';
        for (int i = 0; i < n; i++) {
            cout << sat.tf[i] << ' ';
        }
        cout << '\n';
    }





    return 0;
}