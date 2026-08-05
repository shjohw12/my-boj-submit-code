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

    int n,m; cin>>n>>m;
    priority_queue<int,vector<int>,greater<int>> pq;
    while (n--) {
        int a; cin>>a;
        pq.push(a);
    }
    while (m--) {
        int a = pq.top(); pq.pop();
        int b = pq.top(); pq.pop();
        pq.push(a+b); pq.push(a+b);
    }
    int res = 0;
    while (sz(pq)) {
        res += pq.top(); pq.pop();
    }
    cout<<res<<'\n';


    return 0;
}