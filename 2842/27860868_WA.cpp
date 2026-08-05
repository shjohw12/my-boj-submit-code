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

    for (int le=0, ri=sz(u)-1; le<=ri;) {
        int mid = le+ri>>1;
        int here = -1;
        for (int lo=mid, hi=sz(u)-1; lo<=hi;) {
            int mmid = lo+hi>>1;
            for (int i=0; i<n*n; i++) root[i] = i;

            for (int i=0; i<n; i++) {
                for (int j=0; j<n; j++) {
                    if (B[i][j] < u[mid] || B[i][j] > u[mmid]) continue;
                    int cur = i*n + j;
                    for (int k=0; k<8; k++) {
                        int ii = i+dx[k], jj = j+dy[k];
                        if (ii < 0 || ii >= n || jj < 0 || jj >= n || B[ii][jj] < u[mid] || B[ii][jj] > u[mmid]) continue;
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
                hi=mmid-1;
                here = mmid;
            }
            else {
                lo=mmid+1;
            }
        }
        if (~here) {
            le=mid+1;
            res = min(res, u[here]-u[mid]);
        }
        else {
            ri=mid-1;
        }
    }
    cout<<res<<'\n';
    return 0;
}