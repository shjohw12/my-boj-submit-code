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
const int dx[] = {-1,0,0,1};
const int dy[] = {0,-1,1,0};

int n;
int A[70][70];
int B[70][70];
bool visited[70][70];
int cur;

void f(int _up, int _down, int _left, int _right, int l) {
    if (_down - _up + 1 == (1<<l)) {
        for (int len=1<<l, step=0; len>=2; len-=2, step++) {
            int up = _up + step;
            int down = _down - step;
            int left = _left + step;
            int right = _right - step;


            vector<int> v[4];
            for (int i=up, j=left; j<=right; j++) {
                v[0].push_back(A[i][j]);
            }
            for (int i=up, j=right; i<=down; i++) {
                v[1].push_back(A[i][j]);
            }
            for (int i=down, j=right; j>=left; j--) {
                v[2].push_back(A[i][j]);
            }
            for (int i=down, j=left; i>=up; i--) {
                v[3].push_back(A[i][j]);
            }


            for (int i=0; i<4; i++) reverse(all(v[i]));

            for (int i=up, j=left; j<=right; j++) {
                A[i][j] = v[3].back();
                v[3].pop_back();
            }
            for (int i=up, j=right; i<=down; i++) {
                A[i][j] = v[0].back();
                v[0].pop_back();
            }
            for (int i=down, j=right; j>=left; j--) {
                A[i][j] = v[1].back();
                v[1].pop_back();
            }
            for (int i=down, j=left; i>=up; i--) {
                A[i][j] = v[2].back();
                v[2].pop_back();
            }

        }
        return;
    }
    int upmid = (_up+_down)/2, leftmid = (_left+_right)/2;
    f(_up, upmid, _left, leftmid, l);
    f(_up, upmid, leftmid+1, _right, l);
    f(upmid+1, _down, _left, leftmid, l);
    f(upmid+1, _down, leftmid+1, _right, l);
}

void dfs(int ro, int co) {
    visited[ro][co] = 1;
    ++cur;
    for (int d=0; d<4; d++) {
        int nr = ro+dx[d], nc = co+dy[d];
        if (nr < 0 || nc < 0 || nr >= (1<<n) || nc >= (1<<n) || !A[nr][nc] || visited[nr][nc]) continue;
        dfs(nr, nc);
    }
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int q; cin>>n>>q;
    for (int i=0; i<1<<n; i++) {
        for (int j=0; j<1<<n; j++) cin>>A[i][j];
    }

    while (q--) {
        int l; cin>>l;
        f(0, (1<<n)-1, 0, (1<<n)-1, l);
        vector<vector<bool> > chk(1<<n, vector<bool>(1<<n, 0));
        for (int i=0; i<1<<n; i++) {
            for (int j=0; j<1<<n; j++) {
                int cnt = 0;
                for (int d=0; d<4; d++) {
                    int ii = i+dx[d], jj = j+dy[d];
                    if (ii < 0 || jj < 0 || ii >= (1<<n) || jj >= (1<<n) || !A[ii][jj]) continue;
                    ++cnt;
                }
                if (A[i][j] > 0 && cnt <= 2) {
                    chk[i][j] = 1;
                }
            }
        }

        for (int i=0; i<1<<n; i++) {
            for (int j=0; j<1<<n; j++) {
                if (chk[i][j]) --A[i][j];
            }
        }
    }

    int sum = 0;
    int mx = 0;

    for (int i=0; i<1<<n; i++) {
        for (int j=0; j<1<<n; j++) {
            sum += A[i][j];
            if (A[i][j] && !visited[i][j]) {
                cur = 0;
                dfs(i,j);
                mx = max(mx, cur);
            }
        }
    }

    cout<<sum<<'\n'<<mx<<'\n';
    return 0;
}