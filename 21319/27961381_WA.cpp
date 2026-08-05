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

int A[200200];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n; cin>>n;
    if (n==1) {
        cout<<1<<'\n';
        return 0;
    }
    for (int i=1; i<=n; i++) cin>>A[i];
    int cut = n+1;
    int lim = 0;
    for (int i=n; i>1; i--) {
        if (A[i-1] == A[i]) break;
        if (A[i] < lim) break;
        cut = i;
        lim = max(lim, A[i]+1 - n + 2 - (n-i));
    }
    if (cut == n+1) {
        cout<<-1<<'\n';
    }
    else {
        for (int i=cut; i<=n; i++) cout<<i<<' ';
        cout<<'\n';
    }
    return 0;
}