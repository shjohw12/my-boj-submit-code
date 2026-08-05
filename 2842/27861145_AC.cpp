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
const int dx[] = {-1,-1,-1,0,0,1,1,1};
const int dy[] = {-1,0,1,-1,1,-1,0,1};

int n;
char A[2525][2525];
int B[2525][2525];
int root[2525];

int Find(int x) {
    return root[x] == x ? x : root[x] = Find(root[x]);
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    cin>>n;
    vector<int> u(n*n);
    for (int i=0; i<n; i++) cin>>A[i];
    for (int i=0; i<n; i++) {
        for (int j=0; j<n; j++) {
            cin>>B[i][j];
            u[i*n + j] = B[i][j];
        }
    }
    sort(all(u));
    u.erase(unique(all(u)), u.end());
    vector<int> v;
    for (int i=0; i<n; i++) {
        for (int j=0; j<n; j++) {
            if (A[i][j] != '.') {
                v.pb(i*n + j);
            }
        }
    }
    int res = inf;
    for (int lo=0; lo<sz(u); lo++) {
        int here = -1;
        for (int le=lo, ri=sz(u)-1; le<=ri;) {
            int hi = le+ri>>1;
            for (int i=0; i<n*n; i++) root[i] = i;
            for (int i=0; i<n; i++) {
                for (int j=0; j<n; j++) {
                    if (B[i][j] < u[lo] || B[i][j] > u[hi]) continue;
                    int cur = i*n + j;
                    for (int k=0; k<8; k++) {
                        int ii = i+dx[k], jj = j+dy[k];
                        if (ii < 0 || ii >= n || jj < 0 || jj >= n || B[ii][jj] < u[lo] || B[ii][jj] > u[hi]) continue;
                        int nxt = ii*n + jj;
                        int fa = Find(cur), fb = Find(nxt);
                        if (fa != fb) {
                            root[fa] = fb;
                        }
                    }

                }
            }
            int f = Find(v[0]);
            bool yes = 1;
            for (int i=1; i<sz(v); i++) {
                if (Find(v[i]) != f) {
                    yes = 0;
                    break;
                }
            }
            if (yes) {
                ri=hi-1;
                here=hi;
            }
            else {
                le=hi+1;
            }
        }
        if (~here) {
            res = min(res, u[here]-u[lo]);
        }
    }
    cout<<res<<'\n';
    return 0;
}