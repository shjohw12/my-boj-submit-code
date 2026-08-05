#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int c,n; cin>>c>>n;
    int A[20020];
    for (int i=1; i<=c; i++) cin>>A[i];
    sort(A+1, A+c+1);
    multiset<pii> cow;
    for (int i=1; i<=n; i++) {
        int a,b; cin>>b>>a;
        cow.insert({a,b});
    }

    int res = 0;
    for (int i=1; i<=c; i++) {
        auto it = cow.lower_bound({c,0});
        if (it != cow.end()) {
            res++;
            cow.erase(it);
        }
    }

    cout << res << '\n';
    return 0;
}