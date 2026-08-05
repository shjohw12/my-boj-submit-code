#include<bits/stdc++.h>
#define int long long
#define zmrl(x) signed((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m; cin>>n>>m;
    int A[200200];
    vector<pii> rq;
    for (int i=1; i<=n+m; i++) {
        cin>>A[i];
        if (A[i]<0) {
            rq.pb(mp(A[i], i));
        }
    }
    sort(ahen(rq));
    int le=0, ri=m, res;
    while (le<=ri) {
        int mid = (le+ri)/2;
        int x = 0;
        vector<bool> ac(n+m+5, true);
        for (int i=0; i<mid; i++) {
            ac[rq[i].se] = false;
        }
        for (int i=1; i<=n+m&&x>=0; i++) {
            if (!ac[i]) continue;
            x += A[i];
        }
        if (x>=0) {
            ri=mid-1;
            res=mid;
        }
        else {
            le=mid+1;
        }
    }
    vector<bool> ac(n+m+5, true);
    for (int i=0; i<res; i++) ac[rq[i].se] = false;
    for (int i=1; i<=n+m; i++) {
        if (!ac[i]) cout<<"declined\n";
        else if (A[i]>0) cout<<"resupplied\n";
        else cout<<"approved\n";
    }
    return 0;
}