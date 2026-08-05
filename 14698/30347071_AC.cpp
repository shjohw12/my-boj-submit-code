#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
const int mod = int(1e9) + 7;

using lll = __int128_t;

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int TC; cin>>TC;
    int n;
    for (int tc=1; tc<=TC; tc++) {
        cin>>n;
        if (n == 1) {
            cin>>n;
            cout<<1<<'\n';
            continue;
        }

        priority_queue<int,vector<int>,greater<int>> pq;
        while (n--) {
            int a; cin>>a;
            pq.push(a);
        }

        int res = 1;

        while (sz(pq) >= 2) {
            int x = pq.top(); pq.pop();
            x *= pq.top(); pq.pop();
            res = lll(res)*x%mod;
            pq.push(x);
        }

        cout<<res<<'\n';
    }

    return 0;
}