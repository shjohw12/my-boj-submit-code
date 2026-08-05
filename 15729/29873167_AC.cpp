#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int A[1001001];
int B[1001001];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    for (int i=1; i<=n; i++) cin>>B[i];

    int res = 0;

    for (int i=1; i<=n; i++) {
        if (A[i] == B[i]) continue;
        ++res;
        for (int j=i; j<=min(i+2, n); j++) {
            A[j] ^= 1;
        }
    }

    cout<<res<<'\n';


    return 0;
}