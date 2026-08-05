#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;





signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    vector<int> Cnt(15, 0);
    for (int i=1; i<=n; i++) {
        int a; cin>>a;
        for (int j=0; j<15; j++) {
            if (a & (1<<j)) ++Cnt[j];
        }
    }

    int res = accumulate(all(Cnt), 0LL);

    for (int i=14; i>=0; i--) {
        if (Cnt[i]) {
            res += i;
            break;
        }
    }

    cout<<res<<'\n';

    return 0;
}