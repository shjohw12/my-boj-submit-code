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
    vector<pi> v(n);
    for (auto &[x,y] : v) cin>>x>>y;

    int L,P; cin>>L>>P;

    v.push_back(pi(L,-1));
    sort(all(v));

    priority_queue<int> pq;

    int res = 0;
    int prv = 0;

    for (auto &[x,y] : v) {
        P -= x - prv;
        prv = x;
        while (P < 0 && sz(pq)) {
            P += pq.top(); pq.pop();
            ++res;
        }
        if (P < 0) {
            cout<<-1<<'\n';
            return 0;
        }
        pq.push(y);

        if (y == -1) break;
    }


    cout<<res<<'\n';


    return 0;
}