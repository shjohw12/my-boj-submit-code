#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

pi A[100100];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    for (int i=1; i<=n; i++) cin>>A[i].second;
    for (int i=1; i<=n; i++) cin>>A[i].first;
    sort(A+1, A+n+1);
    int res = 0;
    for (int i=1; i<=n; i++) {
        res += A[i].first * (i-1) + A[i].second;
    }

    cout<<res<<'\n';



    return 0;
}