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

int A[100100];
int chd[100100*35][2];
int sz;

void Insert(int val) {
    int cur = 0;
    for (int i=30; ~i; i--) {
        int nxt = (val>>i) & 1;
        if (!chd[cur][nxt]) {
            chd[cur][nxt] = sz++;
        }
        cur = chd[cur][nxt];
    }
}

int Search(int val) {
    int cur = 0;
    int ret = 0;
    for (int i=30; ~i; i--) {
        int nxt = (val>>i) & 1;
        if (chd[cur][nxt^1]) {
            ret ^= 1<<i;
            cur = chd[cur][nxt^1];
        }
        else {
            assert(chd[cur][nxt]);
            cur = chd[cur][nxt];
        }
    }
    return ret;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int TC; cin>>TC;
    int n;
    for (int tc=1; tc<=TC; tc++) {
        memset(chd, 0, sizeof chd);
        sz = 1;
        cin>>n;
        for (int i=1; i<=n; i++) cin>>A[i];
        Insert(0);
        int pxor = 0;
        int res = 0;
        for (int i=1; i<=n; i++) {
            pxor = pxor ^ A[i];
            res = max(res, Search(pxor));
            Insert(pxor);
        }
        cout<<res<<'\n';
    }
    return 0;
}