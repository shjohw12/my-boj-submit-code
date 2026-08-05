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

int Cnt[400400];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m,k; cin>>n>>m>>k;
    for (int i=1; i<=4*n; i++) ++Cnt[i%k];
    int x;
    for (int i=1; i<=m+1; i++) {
        int a,b; cin>>a>>b;
        --Cnt[a%k]; --Cnt[b%k];
        if (i==m+1) x = abs(a%k - b%k);
    }
    priority_queue<int, vector<int>, greater<int> > pq;
    priority_queue<pii, vector<pii>, greater<pii> > pq2;
    int res = 0;
    for (int i=0; i<=k-1; i++) {
        while (Cnt[i] && zmrl(pq) && i-pq.top()>x) {
            --Cnt[i]; pq2.push(mp(pq.top(), i)); pq.pop(); ++res;
        }
        while (Cnt[i]>=2 && zmrl(pq2) && i-pq2.top().fi>x && i-pq2.top().se>x) {
            Cnt[i]-=2;
            int a = pq2.top().fi, b = pq2.top().se;
            pq2.pop();
            pq2.push(mp(a, i));
            pq2.push(mp(b, i));
            ++res;
        }
        while (Cnt[i]--) {
            pq.push(i);
        }
    }
    res = min(res, m-1);
    cout<<res<<'\n';
    return 0;
}