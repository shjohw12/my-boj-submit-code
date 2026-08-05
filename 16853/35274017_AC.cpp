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

    SAT(int n) : n(n), adj(2 * n + 5), rev(2 * n + 5), vis(2 * n + 5), scc(2 * n + 5), sccinv(2 * n + 5) {}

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

        return true;
    }
};



int s2i(string s) {
    if (s == "BLACK") {
        return 0;
    }
    if (s == "RED") {
        return 1;
    }
    if (s == "GREEN") {
        return 2;
    }
    if (s == "BLUE") {
        return 4;
    }
    if (s == "YELLOW") {
        return 3;
    }
    if (s == "PURPLE") {
        return 5;
    }
    if (s == "CYAN") {
        return 6;
    }
    if (s == "WHITE") {
        return 7;
    }
    assert(0);
}



signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);


    int n, m; cin >> n >> m;
    SAT sat(3 * n);

    while (m--) {
        int A, B; char c;
        string s, t;
        cin >> A >> B >> c >> s >> t;
        --A, --B;

        int x = s2i(s), y = s2i(t);

        for (int i = 0; i < 3; i++) {
            if (!(x & (1 << i)) && (y & (1 << i))) {
                cout << "THINKINGFACE" << '\n';
                return 0;
            }
        }


        for (int i = 0; i < 3; i++) {
            if (!(x & (1 << i)) && (y & (1 << i))) {
                cout << "THINKINGFACE" << '\n';
                return 0;
            }

            if (!(x & (1 << i))) {
                continue;
            }



            int a = i * n + A, b = i * n + B;

            if (y & (1 << i)) {
                // 둘 중 하나
                if (c == 'L') {
                    sat.addedge(sat.na(b), a);
                }
                // 둘 다
                else if (c == 'H') {
                    sat.addedge(sat.na(a), a);
                    sat.addedge(sat.na(b), b);
                }
                else {
                    throw;
                }
            }
            else {
                // 둘 다 X
                if (c == 'L') {
                    sat.addedge(a, sat.na(a));
                    sat.addedge(b, sat.na(b));
                }
                // 둘 다 이면 안됨
                else if (c == 'H') {
                    sat.addedge(b, sat.na(a));
                }
                else {
                    throw;
                }
            }
        }

    }

    cout << (sat.solve() ? "ALIEN" : "THINKINGFACE") << '\n';




    return 0;
}