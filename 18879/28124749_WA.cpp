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

    vector<pi> st(1, pi(A[1].y, A[1].y));

    for (int i=2; i<=n; i++) {
        int mn = A[i].y;
        while (sz(st) && st.back().y <= A[i].y) {
            mn = min(mn, st.back().x);
            st.pop_back();
        }
        if (sz(st) && st.back().x <= mn && A[i].y <= st.back().y) continue;
        st.pb(pi(mn, A[i].y));
    }
    cout<<sz(st)<<'\n';
    return 0;
}