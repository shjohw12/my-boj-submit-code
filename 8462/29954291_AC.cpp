#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int A[100100];

const int sq = sqrt(100100);

struct Query {
    int le,ri,idx;
    bool operator<(Query &O) {
        int a = le/sq, b = O.le/sq;
        return a != b ? a < b : ri < O.ri;
    }
};

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,q; cin>>n>>q;
    for (int i=1; i<=n; i++) cin>>A[i];

    vector<Query> query(q);
    for (int i=0; i<q; i++) {
        cin>>query[i].le>>query[i].ri;
        query[i].idx = i;
    }

    sort(all(query));

    vector<int> res(q);

    int lp = 1, rp = 0;

    vector<int> Cnt(int(1e6) + 5);

    int cur = 0;

    for (auto &[le,ri,idx] : query) {
        while (rp < ri) {
            int a = A[rp + 1];
            cur += (Cnt[a] * 2 + 1) * a;
            ++Cnt[a];
            ++rp;
        }
        while (le < lp) {
            int a = A[lp - 1];
            cur += (Cnt[a] * 2 + 1) * a;
            ++Cnt[a];
            --lp;
        }
        while (rp > ri) {
            int a = A[rp];
            cur += (-2 * Cnt[a] + 1) * a;
            --Cnt[a];
            --rp;
        }
        while (le > lp) {
            int a = A[lp];
            cur += (-2 * Cnt[a] + 1) * a;
            --Cnt[a];
            ++lp;
        }
        res[idx] = cur;
    }

    for (int i=0; i<q; i++) cout<<res[i]<<'\n';

    return 0;
}