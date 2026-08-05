#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

vector<int> v[10010];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    for (int i=1; i<=n; i++) {
        int g,d; cin>>g>>d;
        v[d].push_back(g);
    }

    priority_queue<int,vector<int>,greater<int>> pq;

    for (int i=1; i<=10000; i++) {
        for (auto j : v[i]) pq.push(j);
        while (sz(pq) > i) pq.pop();
    }

    int res = 0;
    while (sz(pq)) {
        res += pq.top(); pq.pop();
    }

    cout<<res<<'\n';

    return 0;
}