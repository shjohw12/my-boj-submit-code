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

int n;
int A[200200];
pi rmx[20][200200];
vector<int> res;

inline int lg(int x) {
    return 31 - __builtin_clz(x);
}

pi rmax(int le, int ri) {
    int x = lg(ri-le+1);
    return max(rmx[x][le], rmx[x][ri-(1<<x)+1]);
}

void f(int le, int ri, int lim) {
    pi ret = rmax(le, ri);
    if (ret.x < lim) return;
    if (A[ret.y-1] < A[ret.y] || A[ret.y+1] < A[ret.y]) {
        res.pb(ret.y);
    }
    if (le == ri) return;
    if (ret.y-1 >= 1 && le <= ret.y-1) {
        f(le, ret.y-1, max(lim, ret.x-ret.y+2+le));
    }
    if (ret.y+1 <= n && ri >= ret.y+1) {
        f(ret.y+1, ri, max(lim, ret.x+ret.y+2-ri));
    }
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    cin>>n;
    if (n==1) {
        cout<<1<<'\n';
        return 0;
    }
    for (int i=1; i<=n; i++) {
        cin>>A[i];
        rmx[0][i] = pi(A[i], i);
    }
    A[0] = A[n+1] = inf;
    for (int i=1; i<=lg(n); i++) {
        for (int j=1; j+(1<<i-1) <= n; j++) {
            rmx[i][j] = max(rmx[i-1][j], rmx[i-1][j+(1<<i-1)]);
        }
    }
    f(1,n,0);
    if (sz(res) == 0) cout<<-1<<'\n';
    else {
        sort(all(res));
        for (auto &i : res) cout<<i<<' ';
        cout<<'\n';
    }
    return 0;
}