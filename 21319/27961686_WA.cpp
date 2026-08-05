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
    int lim = 0;
    vector<int> res;
    for (int i=n; i>1; i--) {
        if (A[i-1] < A[i] && A[i] >= lim) res.pb(i);
        lim = max(lim, A[i] - n + 3 - n + i);
    }
    if (sz(res) == 0) {
        cout<<-1<<'\n';
    }
    else {
        reverse(all(res));
        for (auto &i : res) cout<<i<<' ';
        cout<<'\n';
    }
    return 0;
}