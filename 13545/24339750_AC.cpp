#include<bits/stdc++.h>
#define zmrl(x) int((x).size())
#define ahen(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define fi first
#define se second
using namespace std;
using pii = pair<int,int>;
const int sq = 316;

struct query {
    int le,ri,idx;
};

int cnt[100100];
int block[100100/sq];
list<int> dq[200200];

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    int psum[100100];
    psum[0] = n;
    for (int i=1; i<=n; i++) {
        cin>>psum[i];
        psum[i]+=psum[i-1];
    }
    int m; cin>>m;
    query Q[100100];
    for (int i=1; i<=m; i++) {
        cin>>Q[i].le>>Q[i].ri;
        --Q[i].le;
        Q[i].idx = i;
    }
    sort(Q+1, Q+m+1, [](query &p, query &q) {
        return p.le/sq != q.le/sq ? p.le/sq < q.le/sq : p.ri < q.ri;
    });
    int res[100100];
    int lp=Q[1].le;
    int rp = lp-1;
    for (int i=1; i<=m; i++) {
        while (Q[i].le < lp) {
            lp--;
            int prv = zmrl(dq[psum[lp]]) ? dq[psum[lp]].front()-dq[psum[lp]].back() : -1;
            if (prv>=0) {
                cnt[prv]--;
                block[prv/sq]--;
            }
            dq[psum[lp]].push_back(lp);
            int cur = dq[psum[lp]].front() - dq[psum[lp]].back();
            cnt[cur]++;
            block[cur/sq]++;
        }
        while (Q[i].ri > rp) {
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
        while (Q[i].le > lp) {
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
        while (Q[i].ri < rp) {
            int prv = dq[psum[rp]].front()-dq[psum[rp]].back();
            cnt[prv]--;
            block[prv/sq]--;
            dq[psum[rp]].pop_front();
            int cur = zmrl(dq[psum[rp]]) ? dq[psum[rp]].front()-dq[psum[rp]].back() : -1;
            if (cur>=0) {
                cnt[cur]++;
                block[cur/sq]++;
            }
            rp--;
        }
        int k = n/sq;
        while (!block[k]) k--;
        k = min(n, (k+1)*sq-1);
        while (!cnt[k]) k--;
        res[Q[i].idx] = k;
    }
    for (int i=1; i<=m; i++) cout<<res[i]<<'\n';
    return 0;
}