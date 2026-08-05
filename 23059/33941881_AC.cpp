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
    map<string, vector<string>> adj;
    map<string, int> indeg;
    while (n--) {
        string a, b; cin >> a >> b;
        adj[a].push_back(b);
        if (indeg.count(a) == 0) {
            indeg[a] = 0;
        }
        ++indeg[b];
    }

    using P = pair<int, string>;

    priority_queue<P, vector<P>, greater<P>> que;

    for (auto &[i, j] : indeg) {
        if (j == 0) {
            que.push(P(0, i));
        }
    }

    vector<string> res;

    while (sz(que)) {
        auto [lv, cur] = que.top(); que.pop();
        res.push_back(cur);

        for (auto nxt : adj[cur]) {
            --indeg[nxt];
            if (indeg[nxt] == 0) {
                que.push(P(lv + 1, nxt));
            }
        }
    }


    if (sz(res) != sz(indeg)) {
        cout << -1 << '\n';
    }
    else {
        for (auto i : res) {
            cout << i << '\n';
        }
    }


    return 0;
}