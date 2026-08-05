#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int, int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
 
 
 
int cnt[105][50050];
 
 
 
signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
 
 
 
    int n; cin >> n;
    set<string> se;
    map<string, int> ma;
    map<int, string> dic;
    for (int i = 1; i <= n; i++) {
        string a, b;
        int s, t;
        cin >> a >> b >> s >> t;
        assert(s < t);
        if (se.count(a)) {
            continue;
        }
 
        se.insert(a);
 
        auto it = ma.find(b);
 
        int idx;
 
        if (it == ma.end()) {
            ma[b] = idx = sz(ma);
            dic[idx] = b;
        }
        else {
            idx = it->second;
        }
 
 
        for (int j = s; j < t; j++) {
            ++cnt[idx][j];
        }
    }
 
    using Z = tuple<int, string, pair<int, int>>;
    vector<Z> v;
 
    for (int i = 0; i < sz(ma); i++) {
        for (int j = 1; j < 50000;) {
 
            if (cnt[i][j] == 0) {
                ++j;
                continue;
            }
 
            int k = j;
 
            while (k < 49999 && cnt[i][j] == cnt[i][k + 1]) {
                ++k;
            }
 
 
            v.emplace_back(-cnt[i][j], dic[i], pi(j, k));
 
            j = k + 1;
        }
    }
 
    auto [_, p, q] = *min_element(all(v));
 
    cout << p << ' ' << q.first << ' ' << q.second + 1 << '\n';
 
 
 
 
 
 
    return 0;
}
