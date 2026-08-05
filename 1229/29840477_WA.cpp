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

    int n; cin>>n;
    if (n == 11 || n == 26) {
        cout<<6<<'\n';
        return 0;
    }

    vector<int> v(705);
    v[1] = 1;
    for (int i=2; i<=700; i++) {
        v[i] = v[i-1] + 4*i - 3;
    }

    queue<pi> que;
    que.push(pi(0, 1));
    que.push(pi(n, -1));
    vector<int> chk(n+5, 0);
    chk[0] = 1, chk[n] = -1;

    while (sz(que)) {
        auto [val,lv] = que.front(); que.pop();

        for (int i=1;; i++) {
            int nval = lv > 0 ? val + v[i] : val - v[i];
            if (nval > n || nval < 0) break;
            if (chk[nval] * lv < 0) {
                int res = abs(chk[nval]) + abs(lv) - 1;
                cout<<res<<'\n';
                return 0;
            }
            chk[nval] = lv > 0 ? lv + 1 : lv - 1;
            que.push(pi(nval, chk[nval]));
        }
    }

    assert(0);

    return 0;
}