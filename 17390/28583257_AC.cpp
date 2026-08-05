#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define pb(x) push_back(x)
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int A[300300];
int psum[300300];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,q; cin>>n>>q;
    for (int i=1; i<=n; i++) cin>>A[i];
    sort(A+1, A+n+1);
    for (int i=1; i<=n; i++) psum[i] = psum[i-1] + A[i];
    while (q--) {
        int a,b; cin>>a>>b;
        cout<<psum[b] - psum[a-1]<<'\n';
    }

    return 0;
}