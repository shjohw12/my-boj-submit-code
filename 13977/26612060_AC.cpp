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
const int N = 4e6;

int fct[N+5];
int sfct[N+5];

int eea(int a, int b, int &x, int &y) {
    if (!b) {
        x=1, y=0;
        return a;
    }
    int g = eea(b, a%b, x, y);
    y = x-(x=y)*(a/b);
    return g;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    fct[0] = 1;
    for (int i=1; i<=N; i++) {
        fct[i]=fct[i-1]*i%mod;
    }
    sfct[N+1] = 1;
    for (int i=N; i; i--) {
        sfct[i] = sfct[i+1]*i%mod;
    }
    int ninv,_;
    eea(fct[N], mod, ninv, _);
    int q; cin>>q;
    while (q--) {
        int n,k; cin>>n>>k;
        cout<<fct[n]*sfct[k+1]%mod*ninv%mod*sfct[n-k+1]%mod*ninv%mod<<'\n';
    }
    return 0;
}