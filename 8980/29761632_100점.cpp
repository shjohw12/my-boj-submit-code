#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

vector<pi> v[2020];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,C; cin>>n>>C;

    int m; cin>>m;
    while (m--) {
        int a,b,c; cin>>a>>b>>c;
        v[a].push_back(pi(b, c));
    }

    map<int,int,greater<int>> ma;

    int res = 0;

    int w = 0;

    for (int i=1; i<=n; i++) {
        auto it = ma.find(i);
        if (it != ma.end()) {
            res += it->second;
            w -= it->second;
            ma.erase(it);
        }
        for (auto &[a,b] : v[i]) {
            ma[a] += b;
            w += b;
        }
        while (w > C) {
            auto it = ma.begin();
            if (it->second > w - C) {
                it->second -= w - C;
                w = C;
            }
            else {
                w -= it->second;
                ma.erase(it);
            }
        }
    }

    cout<<res<<'\n';

    return 0;
}