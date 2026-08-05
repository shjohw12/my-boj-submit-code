#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

pi mx[1010][1010];

int solve(int le, int ri) {
    if (le == ri) return 0;

    auto [val, idx] = mx[le][ri];

    int ret = 0;

    if (idx != ri) {
        ret += val - mx[idx+1][ri].first + solve(idx+1, ri);
    }

    if (idx != le) {
        ret += val - mx[le][idx-1].first + solve(le, idx-1);
    }

    return ret;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    for (int i=1; i<=n; i++) {
        cin>>mx[i][i].first;
        mx[i][i].second = i;
    }

    for (int i=1; i<=n; i++) {
        for (int j=i+1; j<=n; j++) {
            mx[i][j] = max(mx[i][j-1], mx[j][j]);
        }
    }

    cout<<solve(1,n)<<'\n';

    return 0;
}