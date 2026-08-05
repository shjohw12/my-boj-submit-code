#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
const int mod = 1e4+7;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    if (n<=1) {
        cout<<n<<'\n';
        return 0;
    }
    int pw[400400];
    pw[0] = 1;
    for (int i=1; i<=n/3; i++) pw[i]=pw[i-1]*3%mod;
    int res;
    if (n%3==0) {
        res = pw[n/3];
    }
    else if (n%3==1) {
        res = pw[n/3-1]*4%mod;
    }
    else {
        res = pw[n/3]*2%mod;
    }
    cout<<res<<'\n';
    return 0;
}