#include<iostream>
#include<vector>
#include<algorithm>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

int n,m;
int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};

void dfs(int r, int c, vector<vector<int> > &v) {
    for (int i=0; i<4; i++) {
        int rr = r+dx[i], cc = c+dy[i];
        if (rr<0||rr==n||cc<0||cc==m||v[rr][cc]) continue;
        v[rr][cc] = 2;
        dfs(rr, cc, v);
    }
}



signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    cin>>n>>m;
    vector<vector<int> > A(n, vector<int>(m));
    vector<pii> virus;
    for (int i=0; i<n; i++) {
        for (int j=0; j<m; j++) {
            cin>>A[i][j];
            if (A[i][j] == 2) virus.pb({i, j});
        }
    }
    int res = 0;
    for (int i=0; i<=n*m-3; i++) {
        if (A[i/m][i%m]) continue;
        for (int j=i+1; j<=n*m-2; j++) {
            if (A[j/m][j%m]) continue;
            for (int k=j+1; k<=n*m-1; k++) {
                if (A[k/m][k%m]) continue;
                vector<vector<int> > B = A;
                B[i/m][i%m] = B[j/m][j%m] = B[k/m][k%m] = 1;
                for (auto &cur : virus) {
                    dfs(cur.fi, cur.se, B);
                }
                int cnt = 0;
                for (int ii=0; ii<n; ii++) {
                    for (int jj=0; jj<m; jj++) {
                        if (!B[ii][jj]) cnt++;
                    }
                }
                res = max(res, cnt);
            }
        }
    }
    cout << res << '\n';
    return 0;
}