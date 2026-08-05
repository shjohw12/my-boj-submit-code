#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

pi table[25][1001001];

pi rmq(int le, int ri) {
    int lg = __lg(ri - le);
    return max(table[lg][le], table[lg][ri - (1<<lg) + 1]);
}

int solve(int le, int ri) {
    if (le == ri) return 0;
    pi mx = rmq(le, ri);

    int ret = 0;

    int idx = mx.second;

    if (idx != ri) {
        ret += mx.first - rmq(idx+1, ri).first + solve(idx+1, ri);
    }

    if (idx != le) {
        ret += mx.first - rmq(le, idx-1).first + solve(le, idx-1);
    }

    return ret;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    for (int i=1; i<=n; i++) {
        cin>>table[0][i].first;
        table[0][i].second = i;
    }

    for (int i=1; i<=__lg(n); i++) {
        for (int j=1; j<=n; j++) {
            table[i][j] = table[i-1][j];
            if (j + (1<<i-1) <= n) table[i][j] = max(table[i][j], table[i-1][j + (1<<i-1)]);
        }
    }

    cout<<solve(1,n)<<'\n';

    return 0;
}