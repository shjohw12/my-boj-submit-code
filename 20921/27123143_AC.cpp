#include<bits/stdc++.h>
#define int long long
#define double long double
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int n,k; cin>>n>>k;
    while (n>0 && k>n-1) {
        k -= n-1;
        cout<<n--<<' ';
    }
    cout<<k+1<<' ';
    for (int i=1; i<=n; i++) {
        if (i==k+1) continue;
        cout<<i<<' ';
    }
    cout<<'\n';
    return 0;
}