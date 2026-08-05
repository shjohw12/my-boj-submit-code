#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    priority_queue<int,vector<int>,greater<int> > pq;
    for (int tt=n*n; tt; tt--) {
        int a; cin>>a;
        if (sz(pq) < n) pq.push(a);
        else {
            if (a > pq.top()) {
                pq.pop(); pq.push(a);
            }
        }
    }
    cout<<pq.top()<<'\n';

    return 0;
}