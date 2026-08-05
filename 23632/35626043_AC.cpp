#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

#ifdef LOCAL
void debug_out() { cerr << endl; }
template<typename Head, typename... Tail>
void debug_out(Head H, Tail... T) { cerr << " " << H, debug_out(T...); }
#define debug(...) cerr << #__VA_ARGS__ << " =", debug_out(__VA_ARGS__)
#else
#define debug(...) 0xF
#endif










signed main() {
#ifdef LOCAL
    freopen("debug", "w", stderr);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0);




    int n, m, t; cin >> n >> m >> t;

    vector<int> v(m);
    for (auto &i : v) {
        cin >> i;
    }

    vector<vector<int>> building(n + 5);

    for (int i = 1; i <= n; i++) {
        int k; cin >> k;
        while (k--) {
            int a; cin >> a;
            building[i].push_back(a);
        }
    }

    debug("HI");

    vector<vector<int>> mineral(n + 5);
    vector<int> indeg(n + 5);

    for (int i = 1; i <= n - m; i++) {
        debug(i);

        int x; cin >> x;
        int k; cin >> k;
        indeg[x] = k;
        while (k--) {
            int a; cin >> a;
            mineral[a].push_back(x);
        }
    }


    vector<int> que;

    debug("HI");

    vector<int> dist(n + 5, inf);

    for (auto i : v) {
        que.push_back(i);
        dist[i] = 0;
    }

    vector<int> chk(n + 5);

    debug("HI");

    for (int top = 0; top < sz(que); top++) {
        int cur = que[top];
        for (auto nxt : building[cur]) {
            if (chk[nxt] == 0) {
                chk[nxt] = 1;
                for (auto nnxt : mineral[nxt]) {
                    --indeg[nnxt];
                    if (indeg[nnxt] == 0) {
                        dist[nnxt] = dist[cur] + 1;
                        que.push_back(nnxt);
                    }
                }
            }
        }
    }

    vector<int> res;

    for (int i = 1; i <= n; i++) {
        if (dist[i] <= t) {
            res.push_back(i);
        }
    }

    cout << sz(res) << '\n';
    for (auto i : res) {
        cout << i << ' ';
    }
    cout << '\n';














    return 0;
}