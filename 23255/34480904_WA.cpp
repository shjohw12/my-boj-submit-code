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


    int n, m; cin >> n >> m;
    vector<vector<int>> adj(n + 5);
    while (m--) {
        int a, b; cin >> a >> b;
        if (a > b) {
            swap(a, b);
        }
        adj[a].push_back(b);
    }

    vector<int> res(n + 5);

    for (int i = 1; i <= n; i++) {
        ++res[i];
        for (auto nxt : adj[i]) {
            if (res[nxt] + 1 == res[i]) {
                ++res[nxt];
            }
        }
    }

    for (int i = 1; i <= n; i++) {
        cout << res[i] << ' ';
    }
    cout << '\n';







    return 0;
}