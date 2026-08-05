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

    int n,K; cin>>n>>K;

    vector<int> v(n);
    for (auto &i : v) cin>>i;

    sort(all(v));

    vector<int> u(n-1);

    for (int i=1; i<n; i++) {
        u[i-1] = v[i] - v[i-1];
    }

    sort(all(u), greater<int>());

    int res = v[n-1] + 1 - v[0];

    for (int i=0; i<K-1; i++) {
        res -= u[i] - 1;
    }

    cout<<res<<'\n';


    return 0;
}