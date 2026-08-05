#pragma GCC optimize("Ofast,unroll-loops")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,avx2,fma,tune=native")
#include<bits/stdc++.h>
// #define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

const int N = 10010010;

int mindiv[N+5];
int dp[N+5];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    for (int i=2; i<=N; i+=2) mindiv[i] = 2;
    for (int i=3; i<=N; i+=2) {
        if (mindiv[i]) continue;
        mindiv[i] = i;
        if (ll(i)*i > N) continue;
        for (int j=i*i; j<=N; j+=i*2) {
            if (!mindiv[j]) mindiv[j] = i;
        }
    }

    int a,b,c,d; cin>>a>>b>>c>>d;

    ll res = ll(b-a+1) * (d-c+1);

    dp[0] = 1;

    vector<bool> chk(b+5);

    for (int i=a; i<=b; i++) {
        if (chk[i]) continue;
        int x = i;
        vector<int> t;
        while (x > 1) {
            int d = mindiv[x];
            while (x%d == 0) x /= d;
            t.push_back(d);
        }

        int cur = 0;

        for (int bit=1; bit<1<<sz(t); bit++) {

            dp[bit] = t[__builtin_ctz(bit)] * dp[bit ^ (bit & -bit)];

            int y = d / dp[bit] - (c + dp[bit]-1) / dp[bit] + 1;
            if (__builtin_popcount(bit) & 1) {
                res -= y;
                cur -= y;
            }
            else {
                res += y;
                cur += y;
            }
        }

        for (auto k : t) {
            for (ll j=ll(i)*k; j<=b; j*=k) {
                if (chk[j]) continue;
                chk[j] = 1;
                res += cur;
            }
        }
    }

    cout<<res<<'\n';

    return 0;
}