#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define pb push_back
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
    priority_queue<int> pq;
    int sum = 0;
    for (int i=1; i<=n; i++) {
        int a; cin>>a;
        sum += a;
        pq.push(a);
    }
    if (sum != n*(n-1)/2) {
        cout<<-1<<'\n';
        return 0;
    }
    while (sz(pq)) {
        int mx = pq.top(); pq.pop();
        if (mx < 0 || mx > sz(pq)) {
            cout<<-1<<'\n';
            return 0;
        }
        int lose = sz(pq) - mx;
        vector<int> v;
        for (int tt=lose; tt; tt--) {
            int top = pq.top(); pq.pop();
            if (top==0) {
                cout<<-1<<'\n';
                return 0;
            }
            v.pb(top-1);
        }
        for (auto &i : v) pq.push(i);
    }
    cout<<1<<'\n';
    return 0;
}