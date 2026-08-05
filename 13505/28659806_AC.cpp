#include<bits/stdc++.h>
#define int ll
#define sz(x) int((x).size())
#define all(x) (x).begin(),(x).end()
#define x first
#define y second
using namespace std;
using ll = long long;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

int chd[100100*30][2];
int sz = 1;

void insert(int val) {
    int cur = 0;
    for (int i=29; ~i; i--) {
        bool nxt = val & (1<<i);
        if (!chd[cur][nxt]) {
            chd[cur][nxt] = sz++;
        }
        cur = chd[cur][nxt];
    }
}

int solve(int val) {
    int ret = 0;
    int cur = 0;
    for (int i=29; ~i; i--) {
        bool bit = val & (1<<i);
        if (chd[cur][bit^1]) {
            ret |= (1<<i);
            cur = chd[cur][bit^1];
        }
        else {
            cur = chd[cur][bit];
        }
    }
    return ret;
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);


    int n; cin>>n;
    int res = 0;
    int a; cin>>a;
    insert(a);
    for (int i=2; i<=n; i++) {
        cin>>a;
        res = max(res, solve(a));
        insert(a);
    }

    cout<<res<<'\n';

    return 0;
}