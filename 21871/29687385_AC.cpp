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

    int n,k; cin>>n>>k;
    int x = 2*n - k + 1;
    int res = 0;
    if (x > 0) {
        int num = (x + 2) / 2;
        res = ( (x & 1 ? 1 : 0) + x ) * num;
    }
    if (k%2 == 0 && k/2 <= n) {
        res += k - 1;
    }

    res = (2*n+1)*(2*n+1) - res;

    cout<<res<<'\n';



    return 0;
}