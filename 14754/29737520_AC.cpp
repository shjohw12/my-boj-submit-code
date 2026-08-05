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

    using ti = tuple<int,int,int>;
    vector<ti> v;
    int n,m; cin>>n>>m;
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=m; j++) {
            int a; cin>>a;
            v.push_back(ti(a, i, j));
        }
    }

    sort(all(v), greater<ti>());

    vector<bool> chk(n+m+5, 0);

    int res = 0;

    for (auto &[val, i, j] : v) {
        if (chk[i] && chk[n+j]) {
            res += val;
        }
        else {
            chk[i] = chk[n+j] = 1;
        }
    }

    cout<<res<<'\n';

    return 0;
}