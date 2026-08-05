#include<bits/stdc++.h>
#define int long long
#define double long double
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

double cross(pi &a, pi &b) {
    return (b.y-a.y)/(double)(a.x-b.x);
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int n; cin>>n;
    vector<pi> t(n);
    for (auto &i : t) cin>>i.x>>i.y;
    sort(all(t));
    pi prv = t[0];
    vector<pi> v;
    v.pb(pi(0,0));
    for (int i=1; i<n; i++) {
        if (t[i].x == prv.x) continue;
        else {
            if (t[i].y == prv.y) prv = t[i];
            else {
                v.pb(prv);
                prv = t[i];
            }
        }
    }
    v.pb(prv);
    n = sz(v)-1;
    int dp[50050];
    dp[0] = 0;
    dp[1] = v[1].x*v[1].y;
    pi st[50050];
    int top=-1;
    st[++top] = pi(v[1].y, dp[0]);
    for (int i=2; i<=n; i++) {
        st[++top] = pi(v[i].y, dp[i-1]);
        while (top>1 && cross(st[top], st[top-1]) < cross(st[top-1], st[top-2])) {
            st[top-1] = st[top];
            --top;
        }
        int here=top;
        for (int le=0, ri=top-1; le<=ri;) {
            int mid = le+ri>>1;
            if (cross(st[mid], st[mid+1]) > v[i].x) {
                here=mid;
                ri=mid-1;
            }
            else {
                le=mid+1;
            }
        }
        dp[i] = v[i].x*st[here].x + st[here].y;
    }
    cout<<dp[n]<<'\n';
    return 0;
}