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

    int TC; cin>>TC;
    int n;
    for (int tc=1; tc<=TC; tc++) {
        cin>>n;
        priority_queue<int,vector<int>,greater<int>> pq;
        for (int i=1; i<=n; i++) {
            int a; cin>>a;
            pq.push(a);
        }

        int res = 0;

        while (sz(pq) >= 2) {
            int t = pq.top(); pq.pop();
            t += pq.top(); pq.pop();
            res += t;
            pq.push(t);
        }

        cout<<res<<'\n';
    }
    return 0;
}