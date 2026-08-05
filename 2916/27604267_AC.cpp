#include<bits/stdc++.h>
#define int long long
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

    int g = 360;
    int n,k; cin>>n>>k;
    while (n--) {
        int a; cin>>a;
        g=gcd(g,a);
    }
    while (k--) {
        int a; cin>>a;
        cout<<(a%g ? "NO" : "YES")<<'\n';
    }
    return 0;
}