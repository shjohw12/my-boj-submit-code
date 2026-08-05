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
    queue<pi> que;
    vector<int> cnt(m + 5);
    for (int i = 1; i <= n; i++) {
        int p, w; cin >> p >> w;
        ++cnt[p];
        que.emplace(p, w);
    }
    vector<pi> v;
 
 
    int fin = m;
 
    int res = 0;
 
    while (sz(que)) {
        auto [p, w] = que.front(); que.pop();
        if (p == fin) {
            vector<pi> t;
            while (sz(v) && v.back().first == p && v.back().second < w) {
                res += 2 * v.back().second;
                t.push_back(v.back());
                v.pop_back();
            }
            v.emplace_back(p, w);
            while (sz(t)) {
                v.push_back(t.back());
                t.pop_back();
            }
            res += w;
            --cnt[p];
            if (cnt[p] == 0) {
                --fin;
            }
        }
        else {
            que.emplace(p, w);
            res += w;
        }
    }
 
    cout << res << '\n';
 
 
 
    return 0;
}
