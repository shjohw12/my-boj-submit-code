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
const int N = 5e5;

int A[55];

int f(int le, int ri) {
    if (ri-le<=1) return -1;
    int mid=(le+ri)/2;
    int ret=max(f(le,mid), f(mid+1,ri));
    int sum=0;
    vector<int> dp1(N+5, 0);
    vector<int> dp2(N+5, 0);
    for (int i=le; i<=mid; i++) {
        vector<pii> v;
        for (int j=0; j<=sum; j++) {
            if (j && !dp1[j]) continue;
            if (dp1[j+A[i]] < dp1[j]+A[i]) {
                v.pb({j+A[i], dp1[j]+A[i]});
            }
            if (dp1[abs(j-A[i])] < dp1[j]+A[i]) {
                v.pb({abs(j-A[i]), dp1[j]+A[i]});
            }
        }
        sum+=A[i];
        for (auto &cur : v) {
            dp1[cur.fi] = max(dp1[cur.fi], cur.se);
        }
    }
    sum=0;

    for (int i=mid+1; i<=ri; i++) {
        vector<pii> v;
        for (int j=0; j<=sum; j++) {
            if (j && !dp2[j]) continue;
            if (dp2[j+A[i]] < dp2[j]+A[i]) {
                v.pb({j+A[i], dp2[j]+A[i]});
            }
            if (dp2[abs(j-A[i])] < dp2[j]+A[i]) {
                v.pb({abs(j-A[i]), dp2[j]+A[i]});
            }
        }
        sum+=A[i];
        for (auto &cur : v) {
            dp2[cur.fi] = max(dp2[cur.fi], cur.se);
        }
    }
    for (int i=0; i<=500000; i++) {
        if (dp1[i]&&dp2[i]) {
            ret=max(ret, (dp1[i]+dp2[i])/2);
        }
    }
    return ret;
}


signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    if (n==1) {
        cout<<-1<<'\n';
        return 0;
    }
    for (int i=1; i<=n; i++) cin>>A[i];
    cout<<f(1,n)<<'\n';
    return 0;
}