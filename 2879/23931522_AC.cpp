#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    int dif[1010];
    for (int i=1; i<=n; i++) cin>>dif[i];
    for (int i=1; i<=n; i++) {
        int a; cin>>a;
        dif[i]-=a;
    }

    int prv = dif[1];
    int res = 0;
    for (int i=2; i<=n; prv=dif[i++]) {
        if (!prv) {
            prv = dif[i];
            continue;
        }
        if (prv*dif[i]<0) {
            res += abs(prv);
            prv = dif[i];
            continue;
        }
        if (abs(prv) > abs(dif[i])) {
            res += abs(prv-dif[i]);
        }
    }

    cout<<res+abs(prv)<<'\n';

    return 0;
}