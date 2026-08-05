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

int pw(int a, int b) {
    int ret = 1;
    for (; b; b>>=1, a*=a) {
        if (b&1) ret *= a;
    }
    return ret;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,m;
    for (;;) {
        cin>>m>>n;
        if (n == 0) break;
        int res = 0;
        for (int i=0; i<n; i++) {
            res += pw(m, gcd(i, n));
        }
        if (n & 1) res += n * pw(m, (n>>1) + 1);
        else res += n/2*(pw(m, (n>>1)+1) + pw(m, (n>>1)));
        cout<<res/(n<<1)<<'\n';
    }


    return 0;
}