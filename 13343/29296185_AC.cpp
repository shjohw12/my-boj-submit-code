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

    int n,m; cin>>n>>m;
    bool win = 1;
    while (1) {
        if (n>m) swap(n,m);
        if (m%n==0 || m>=2*n) break;
        m -= n;
        win ^= 1;
    }
    cout<<(win ? "win" : "lose")<<'\n';


    return 0;
}