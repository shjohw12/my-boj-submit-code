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

int A[55];
int B[55];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    for (int i=1; i<=n; i++) cin>>A[i];
    for (int i=1; i<=n; i++) cin>>B[i];

    sort(A+1, A+n+1);
    sort(B+1, B+n+1, greater<int>());

    int res = 0;
    for (int i=1; i<=n; i++) {
        res += A[i]*B[i];
    }

    cout<<res<<'\n';

    return 0;
}