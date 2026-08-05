#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;

int dp1[500500];
int dp2[500500];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    if (n==1) {
        cout<<-1<<'\n';
        return 0;
    }
    int A[55];
    for (int i=1; i<=n; i++) cin>>A[i];
    set<int> s;
    s.insert(A[1]);
    dp1[A[1]]=A[1];
    for (int i=2; i<=n/2; i++) {
        set<pii> t;
        for (auto &cur: s) {
            if (dp1[cur+A[i]] < dp1[cur]+A[i]) {
                t.insert({cur+A[i], dp1[cur]+A[i]});
            }
            if (dp1[abs(cur-A[i])] < dp1[cur]+A[i]) {
                t.insert({abs(cur-A[i]), dp1[cur]+A[i]});
            }
        }
        for (auto &cur: t) {
            s.insert(cur.fi);
            dp1[cur.fi] = cur.se;
        }
    }
    s.clear();
    s.insert(A[n/2+1]);
    dp2[A[n/2+1]]=A[n/2+1];
    for (int i=n/2+2; i<=n; i++) {
        set<pii> t;
        for (auto &cur: s) {
            if (dp2[cur+A[i]] < dp2[cur]+A[i]) {
                t.insert({cur+A[i], dp2[cur]+A[i]});
            }
            if (dp2[abs(cur-A[i])] < dp2[cur]+A[i]) {
                t.insert({abs(cur-A[i]), dp2[cur]+A[i]});
            }
        }
        for (auto &cur: t) {
            s.insert(cur.fi);
            dp2[cur.fi] = cur.se;
        }
    }
    int res=-1;
    for (int i=0; i<=500000; i++) {
        if (dp1[i]&&dp2[i]) {
            res=max(res, (dp1[i]+dp2[i])/2);
        }
    }
    cout<<res<<'\n';
    return 0;
}