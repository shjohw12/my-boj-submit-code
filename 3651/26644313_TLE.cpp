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
    // int le=4, ri=100000000, pos=0;
    // while (le<=ri) {
    //     int mid = le+ri>>1;
    //     if (mid*(mid-1) <= 2*m) {
    //         pos=mid;
    //         le=mid+1;
    //     }
    //     else {
    //         ri=mid-1;
    //     }
    // }
    // if (pos*(pos-1) == 2*m) {
    //     res.pb(mp(pos,2)); res.pb(mp(pos,pos-2));
    // }
    for (int i=2; i<30; i++) {
        int j=i*2;
        int cur = comb[j][i];
        while (cur<m) {
            ++j;
            cur=cur*j/(j-i);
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