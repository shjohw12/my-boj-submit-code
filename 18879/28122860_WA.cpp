#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

pi A[100100];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    for (int i=1; i<=n; i++) cin>>A[i].x>>A[i].y;
    sort(A+1, A+n+1);

    set<int,greater<int> > se;
    se.insert(A[1].y);
    int res = 1;

    int mn = A[1].y, mx = A[1].y;

    for (int i=2; i<=n; i++) {
        if (A[i].y >= mx) {
            mx = A[i].y;
            res = 1;
        }
        else if (A[i].y < mn) {
            mn = A[i].y;
            ++res;
        }
    }

    cout<<res<<'\n';

    return 0;
}