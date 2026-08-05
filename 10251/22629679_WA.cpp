#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
const int inf = 1e9;

pii gas[105][105];
int n,m, dp[105][105][205][2];

// dir : 0 down 1 right
int f(int r, int c, int left, int dir) {
    if (left < 0) return inf;
    if (r == n-1 && c == m-1) return 0;
    if (dp[r][c][left][dir] > 0) return dp[r][c][left][dir];
    int &ret = dp[r][c][left][dir];
    if (r == n-1) {
        if (dir) return ret = f(r, c+1, left, dir) + gas[r][c].fi;
        return ret = f(r, c+1, left-1, !dir) + gas[r][c].fi;
    }
    if (c == m-1) {
        if (dir) return ret = f(r+1, c, left-1, !dir) + gas[r][c].se;
        return ret = f(r+1, c, left, dir) + gas[r][c].se;
    }
    if (dir) {
        return ret = min(f(r, c+1, left, dir) + gas[r][c].fi, f(r+1, c, left-1, !dir) + gas[r][c].se);
    }
    return ret = min(f(r+1, c, left, dir) + gas[r][c].se, f(r, c+1, left-1, !dir) + gas[r][c].fi);
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int TC; cin>>TC;
    for (int tc=1; tc<=TC; tc++) {
        int l,g; cin>>n>>m>>l>>g;
        for (int i=0; i<n; i++) {
            for (int j=0; j<m-1; j++) {
                int a; cin>>a;
                gas[i][j].fi = a;
            }
        }
        for (int i=0; i<n-1; i++) {
            for (int j=0; j<m; j++) {
                int a; cin>>a;
                gas[i][j].se = a;
            }
        }
        for (int i=0; i<n; i++) {
            for (int j=0; j<m; j++) {
                for (int k=1; k<=min(n-1, m-1)*2+1; k++) {
                    dp[i][j][k][0] = dp[i][j][k][1] = 0;
                }
            }
        }
        bool flag = false;
        for (int i=1; i<=min(n-1, m-1)*2+1; i++) {
            if (min(f(0, 0, i, 0), f(0, 0, i, 1)) <= g) {
                flag = true;
                cout << (n+m-2)*l + i << '\n';
                break;
            }
        }
        if (!flag) cout << -1 << '\n';
    }
    return 0;
}