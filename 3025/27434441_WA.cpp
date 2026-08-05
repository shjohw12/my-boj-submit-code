#include<bits/stdc++.h>
#define int long long
#define double long double
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;
const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;

char buf[30030][33];
char A[33][30030];
pi where[33];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    cout<<fixed<<setprecision(10);
    int r,c; cin>>r>>c;
    for (int i=1; i<=r; i++) cin>>(buf[i]+1);
    for (int i=1; i<=c; i++) {
        for (int j=1; j<=r; j++) A[i][j] = buf[j][i];
        where[i] = pi(1,i);
    }
    int q; cin>>q;
    while (q--) {
        int col; cin>>col;
        int ro = where[col].y;
        int co = where[col].x;
        int flag = 0;
        while (1) {
            if (ro == r || A[co][ro+1] == 'X') {
                break;
            }
            if (A[co][ro+1] == '.') ++ro;
            else if (co != 1 && A[co-1][ro] == '.' && A[co-1][ro+1] == '.') {
                flag = 1;
                where[col] = pi(co,ro);
                --co;
            }
            else if (co != c && A[co+1][ro] == '.' && A[co+1][ro+1] == '.') {
                flag = 1;
                where[col] = pi(co,ro);
                ++co;
            }
            else break;
        }
        A[co][ro] = 'O';
        if (flag==0) where[col] = pi(co,ro-1);
    }
    for (int i=1; i<=c; i++) {
        for (int j=1; j<=r; j++) buf[j][i] = A[i][j];
    }
    for (int i=1; i<=r; i++) cout<<(buf[i]+1)<<'\n';
    return 0;
}