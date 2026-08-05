#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

vector<int> v[200200];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    for (int i=1; i<=n; i++) {
        int a,b; cin>>a>>b;
        v[a].push_back(b);
    }
    priority_queue<int,vector<int>,greater<int>> pq;
    for (int i=1; i<=n; i++) {
        sort(all(v[i]));
        while (sz(v[i]) && sz(pq) < i) {
            pq.push(v[i].back()); v[i].pop_back();
        }
        while (sz(v[i]) && sz(pq) && pq.top() < v[i].back()) {
            pq.pop();
            pq.push(v[i].back()); v[i].pop_back();
        }
    }

    int res = 0;
    while (sz(pq)) {
        res += pq.top();
        pq.pop();
    }

    cout<<res<<'\n';

    return 0;
}