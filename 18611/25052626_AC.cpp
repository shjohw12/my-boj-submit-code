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
    int x = 0;
    priority_queue<pii, vector<pii>, greater<pii> > pq;
    vector<bool> ac(n+m+5, true);
    int A[200200];
    for (int i=1; i<=n+m; i++) {
        cin>>A[i];
        x+=A[i];
        if (A[i]<0) pq.push(mp(A[i],i));
        while (x<0) {
            pii cur = pq.top(); pq.pop();
            x -= cur.fi; ac[cur.se] = false;
        }
    }
    for (int i=1; i<=n+m; i++) {
        if (!ac[i]) cout<<"declined\n";
        else if (A[i]>0) cout<<"resupplied\n";
        else cout<<"approved\n";
    }
    return 0;
}