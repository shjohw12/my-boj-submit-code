#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define fi first
#define se second
using namespace std;
using pi = pair<int,int>;

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;



signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
    int n; cin>>n;
    pi A[70];
    for (int i=1; i<=n; i++) {
        cin>>A[i].fi>>A[i].se;
        A[i].se = -A[i].se;
    }
    sort(A+1, A+n+1, greater<pi>());
    int a = A[5].fi;
    int res = 0;
    for (int i=6; i<=n; i++) {
        if (A[i].fi == a) res++;
    }
    cout<<res<<'\n';
    return 0;
}