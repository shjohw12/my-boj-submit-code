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

    int n,T; cin>>n>>T;
    vector<pi> A(n);
    for (auto &[i,j] : A) cin>>j>>i;
    sort(all(A), greater<pi>());

    int res = 0;

    for (int i=0,j=T-1; i<n && j>=0; i++,j--) {
        res += A[i].first * j + A[i].second;
    }

    cout<<res<<'\n';


    return 0;
}