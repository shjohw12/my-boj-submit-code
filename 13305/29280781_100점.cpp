#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int A[100100];
int B[100100];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n; --n;
    for (int i=1; i<=n; i++) cin>>A[i];
    for (int i=1; i<=n; i++) cin>>B[i];

    int res = A[1]*B[1];
    int prv = B[1];

    for (int i=2; i<=n; i++) {
        if (B[i] <= prv) {
            res += A[i]*B[i];
            prv = B[i];
        }
        else {
            res += A[i]*prv;
        }
    }

    cout<<res<<'\n';

    return 0;
}