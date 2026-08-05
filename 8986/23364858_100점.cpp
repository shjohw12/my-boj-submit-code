#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
const int inf = 1e18;

int n, A[100100];

int f(int x) {
    int ret = 0;
    for (int i=1; i<n; i++) {
        ret += abs(i*x - A[i]);
    }
    return ret;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    cin>>n;
    for (int i=0; i<n; i++) cin>>A[i];
    int le = 0, ri = A[n-1];
    while (ri-le >= 3) {
        int lmid = (le*2+ri)/3, rmid=(le+ri*2)/3;
        if (f(lmid) > f(rmid)) le = lmid;
        else ri = rmid;
    }
    int res = inf;
    for (int i=le; i<=ri; i++) {
        res = min(res, f(i));
    }
    cout << res << '\n';
    return 0;
}