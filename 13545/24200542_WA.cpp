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
using pp = pair<pii,int>;
const int sq = 316;

int cnt[100100];
int block[100100/sq];
list<int> dq[200200];

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    int psum[100100];
    psum[0] = 0;
    for (int i=1; i<=n; i++) {
        cin>>psum[i];
        psum[i]+=psum[i-1];
    }
    for (int i=0; i<=n; i++) psum[i]+=n;
    int m; cin>>m;
    pp qry[100100];
    for (int i=1; i<=m; i++) {
        cin>>qry[i].fi.fi>>qry[i].fi.se;
        --qry[i].fi.fi;
        qry[i].se = i;
    }
    sort(qry+1, qry+m+1, [](pp &P, pp &Q) {
        return P.fi.fi/sq != Q.fi.fi/sq ? P.fi.fi/sq < Q.fi.fi/sq : P.fi.se < Q.fi.se;
    });

    int res[100100];
    int lp=0, rp=-1;
    for (int i=1; i<=m; i++) {
        while (qry[i].fi.fi < lp) {
            lp--;
            int prv = zmrl(dq[psum[lp]]) ? dq[psum[lp]].front()-dq[psum[lp]].back() : -1;
            if (prv>=0) {
                cnt[prv]--;
                block[prv/sq]--;
            }
            dq[psum[lp]].pb(lp);
            int cur = dq[psum[lp]].front() - dq[psum[lp]].back();
            cnt[cur]++;
            block[cur/sq]++;
        }
        while (qry[i].fi.se > rp) {
            rp++;
            int prv = zmrl(dq[psum[rp]]) ? dq[psum[rp]].front()-dq[psum[rp]].back() : -1;
            if (prv>=0) {
                cnt[prv]--;
                block[prv/sq]--;
            }
            dq[psum[rp]].push_front(rp);
            int cur = dq[psum[rp]].front() - dq[psum[rp]].back();
            cnt[cur]++;
            block[cur/sq]++;
        }
        while (qry[i].fi.fi < lp) {
            int prv = dq[psum[lp]].front()-dq[psum[lp]].back();
            cnt[prv]--;
            block[prv/sq]--;
            dq[psum[lp]].pop_back();
            int cur = zmrl(dq[psum[lp]]) ? dq[psum[lp]].front()-dq[psum[lp]].back() : -1;
            if (cur>=0) {
                cnt[cur]++;
                block[cur/sq]++;
            }
            lp++;
        }
        while (qry[i].fi.se < rp) {
            int prv = dq[psum[rp]].front()-dq[psum[rp]].back();
            cnt[prv]--;
            block[prv/sq]--;
            dq[psum[rp]].pop_front();
            int cur = zmrl(dq[psum[lp]]) ? dq[psum[lp]].front()-dq[psum[lp]].back() : -1;
            if (cur>=0) {
                cnt[cur]++;
                block[cur/sq]++;
            }
            rp--;
        }
        int k = n/sq;
        while (1) {
            if (!block[k]) {
                k--;
                continue;
            }
            for (int j=min(n, (k+1)*sq-1); j>=k*sq; j--) {
                if (cnt[j]) {
                    res[qry[i].se] = j;
                    break;
                }
            }
            break;
        }
    }
    for (int i=1; i<=m; i++) cout<<res[i]<<'\n';
    return 0;
}