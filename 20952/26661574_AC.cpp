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
const int mod = 1e9+7;



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int n,m; cin>>n>>m;
    int A[100100];
    set<int> idx[7];
    for (int i=1; i<=n; i++) {
        cin>>A[i];
        idx[A[i]%7].insert(i);
    }
    int cnt = n;
    int sum = 0;
    while (m--) {
        int b; cin>>b;
        sum += b;
        int r = (7-sum)%7;
        if (r<0) r+=7;
        if (cnt != sz(idx[r])) {
            cnt -= sz(idx[r]);
            idx[r].clear();
        }
        else sum -= b;
    }
    vector<int> v;
    for (int i=0; i<7; i++) {
        for (auto &j : idx[i]) {
            v.pb(j);
        }
    }
    sort(all(v));
    cout<<sz(v)<<'\n';
    for (auto &i : v) cout<<(A[i]+sum)%mod<<' ';
    cout<<'\n';
    return 0;
}