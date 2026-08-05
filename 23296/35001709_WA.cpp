#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;







signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n; cin >> n;
    vector<int> adj(n + 5);
    vector<int> indeg(n + 5);
    vector<int> outdeg(n + 5);
    for (int i = 1; i <= n; i++) {
        int a; cin >> a;
        adj[i] = a;
        ++outdeg[i];
        ++indeg[a];
    }

    vector<int> src;

    for (int i = 1; i <= n; i++) {
        if (indeg[i] == 0 && outdeg[i] > 0) {
            src.push_back(i);
        }
    }


    vector<int> que(1, 1);
    vector<bool> vis(n + 5);

    vector<int> res;


    for (int top = 0; top < sz(que); top++) {
        int cur = que[top];
        int nxt = adj[cur];

        if (!vis[cur]) {
            res.push_back(nxt);
            que.push_back(nxt);
        }
        else {
            if (sz(src)) {
                que.push_back(src.back());
                res.push_back(src.back());
                src.pop_back();
            }
        }

        vis[cur] = true;
    }


    cout << sz(res) << '\n';
    for (auto i : res) {
        cout << i << ' ';
    }
    cout << '\n';



    return 0;
}