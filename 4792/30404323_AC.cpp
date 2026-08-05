#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;





signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    while (1) {
        int n,m,k; cin>>n>>m>>k;
        if (n == 0) break;
        vector<pi> red,blue;
        while (m--) {
            char t; int a,b; cin>>t>>a>>b;
            --a, --b;
            if (t == 'R') red.push_back(pi(a,b));
            else blue.push_back(pi(a,b));
        }

        int mn = inf, mx = minf;

        for (int tt=2; tt; tt--) {
            vector<int> par(n,-1);
            function<int(int)> Find = [&](int x) {
                return par[x] == -1 ? x : par[x] = Find(par[x]);
            };
            int chk = n-1;
            int cnt = 0;
            for (auto [i,j] : blue) {
                i = Find(i), j = Find(j);
                if (i == j) continue;
                par[i] = j;
                ++cnt;
                --chk;
                if (chk == 0) break;
            }

            if (chk == 0) {
                if (tt == 2) mx = max(mx, n-1);
                else mn = min(mn, 0LL);
                swap(blue,red);
                continue;
            }

            for (auto [i,j] : red) {
                i = Find(i), j = Find(j);
                if (i == j) continue;
                par[i] = j;
                --chk;
                if (chk == 0) break;
            }

            if (chk) break;

            if (tt == 2) mx = max(mx, cnt);
            else mn = min(mn, n-1 - cnt);

            swap(blue,red);
        }

        cout<<(mn <= k && k <= mx)<<'\n';
    }



    return 0;
}