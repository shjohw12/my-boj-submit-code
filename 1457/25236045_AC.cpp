#pragma GCC optimize("Ofast")
#pragma GCC optimize("unroll-loops")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,tune=native")
#include<bits/stdc++.h>
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int a,b,n; cin>>a>>b>>n;
    int res = 0;
    for (int i=2; i<=a+b; i++) {
        for (int j=max(i*2, (a+i-1)/i*i); j<=a+b; j+=i) {
            ++res;
        }
        long long x = i;
        for (int j=1; j<n&&x<=a+b; j++) {
            x*=i;
        }
        if (x>a+b) continue;
        for (int j=(a+x-1)/x*x; j<=a+b; j+=x) {
            --res;
        }
    }
    cout<<res<<'\n';
    return 0;
}