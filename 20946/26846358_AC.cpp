#include<bits/stdc++.h>
#define int long long
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int n; cin>>n;
    priority_queue<int,vector<int>,greater<int> > pq;
    for (int i=2; i*i<=n; i++) {
        while (n%i==0) {
            pq.push(i);
            n/=i;
        }
    }
    if (n>1) pq.push(n);
    if (sz(pq) == 1) {
        cout<<-1<<'\n';
    }
    else {
        while (sz(pq)) {
            int cur = pq.top();
            pq.pop();
            cur *= pq.top();
            pq.pop();
            if (sz(pq) == 1) {
                cur *= pq.top();
                pq.pop();
            }
            cout<<cur<<' ';
        }
        cout<<'\n';
    }
    return 0;
}