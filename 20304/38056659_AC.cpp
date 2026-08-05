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
#ifdef LOCAL
    freopen("debug.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(20);





    int n; cin >> n;
    int m; cin >> m;

    vector<int> que(m);
    vector<int> dist(n + 1, inf);
    for (int i = 0; i < m; i++) {
        cin >> que[i];
        dist[que[i]] = 0;
    }

    for (int top = 0; top < sz(que); top++) {
        int cur = que[top];
        for (int i = 0; i < 25; i++) {
            int nxt = cur ^ (1LL << i);
            if (nxt <= n && dist[nxt] == inf) {
                dist[nxt] = dist[cur] + 1;
                que.push_back(nxt);
            }
        }
    }

    cout << *max_element(all(dist)) << '\n';






















    return 0;
}