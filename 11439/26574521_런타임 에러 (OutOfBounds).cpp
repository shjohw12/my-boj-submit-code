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

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int n,k,mod; cin>>n>>k>>mod;
    vector<bool> flag(mod+5, 0);
    vector<int> prime; prime.pb(2);
    for (int i=3; i<=n; i+=2) {
        if (flag[i]) continue;
        prime.pb(i);
        for (int j=i*i; j<=n; j+=i*2) {
            flag[j] = true;
        }
    }
    auto pw = [&](int a, int b) {
        int ret = 1;
        for (; b; b>>=1, a=a*a%mod) {
            if (b&1) {
                b^=1;
                ret=ret*a%mod;
            }
        }
        return ret;
    };
    int res = 1;
    for (auto &i : prime) {
        int cnt = 0;
        for (int j=i; j<=n; j*=i) {
            cnt += n/j - (n-k)/j - k/j;
        }
        res = res*pw(i,cnt)%mod;
    }
    cout<<res<<'\n';
    return 0;
}