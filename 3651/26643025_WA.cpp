#include<bits/stdc++.h>
#define int __int128_t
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

int comb(int a, int b) {
    if (a==b) return 1;
    if (b==0) return 1;
    if (b==1) return a;
    if (b+1==a) return a;
    return comb(a-1, b-1) + comb(a-1, b);
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int comb[60][60];
    comb[0][0] = 1;
    for (int i=1; i<60; i++) {
        comb[i][0] = 1;
        for (int j=1; j<=i; j++) comb[i][j] = comb[i-1][j-1] + comb[i-1][j];
    }
    long long M; cin>>M;
    int m = M;
    vector<pi> res;
    res.pb(mp(m,1)); res.pb(mp(m,m-1));
    int sq = sqrt(2*M);
    for (int i=sq-2; i<=sq+2; i++) {
        if (i*(i-1) == 2*m) {
            res.pb(mp(i,2)); res.pb(mp(i,i-2));
            break;
        }
    }
    for (int i=3; i<30; i++) {
        int cur = comb[i*2-1][i];
        int j=i*2;
        for (; j<1000000; j++) {
            cur *= j/(j-i);
            if (cur >= m) break;
        }
        if (cur == m) {
            res.pb(mp(j,i)); res.pb(mp(j,j-i));
        }
    }
    sort(all(res));
    res.erase(unique(all(res)), res.end());
    for (auto &[x,y] : res) {
        long long a = x, b = y;
        cout<<a<<' '<<b<<'\n';
    }
    return 0;
}