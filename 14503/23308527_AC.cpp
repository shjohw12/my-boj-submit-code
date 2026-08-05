#include<iostream>
#include<vector>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

void f(int r, int c, int d, vector<vector<int> > &v) {
    bool flag = false;

    for (int i=0; i<4 && !flag; i++) {

        if (!d) {
            if (!v[r][c-1]) {
                flag = true;
                v[r][c-1] = 2;
                f(r, c-1, (d+3)%4, v);
            }
        }
        else if (d==1) {
            if (!v[r-1][c]) {
                flag = true;
                v[r-1][c] = 2;
                f(r-1, c, (d+3)%4, v);
            }
        }
        else if (d==2) {
            if (!v[r][c+1]) {
                flag = true;
                v[r][c+1] = 2;
                f(r, c+1, (d+3)%4, v);
            }
        }
        else {
            if (!v[r+1][c]) {
                flag = true;
                v[r+1][c] = 2;
                f(r+1, c, (d+3)%4, v);
            }
        }

        d = (d+3)%4;

    }
    if (flag) return;


    if (!d) {
        if (v[r+1][c] == 1) return;
        f(r+1, c, d, v);
    }
    else if (d==1) {
        if (v[r][c-1] == 1) return;
        f(r, c-1, d, v);
    }
    else if (d==2) {
        if (v[r-1][c] == 1) return;
        f(r-1, c, d, v);
    }
    else {
        if (v[r][c+1] == 1) return;
        f(r, c+1, d, v);
    }



}


signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m; cin>>n>>m;
    int r,c,d; cin>>r>>c>>d;
    vector<vector<int> > A(n, vector<int>(m));
    for (int i=0; i<n; i++) {
        for (int j=0; j<m; j++) cin>>A[i][j];
    }
    A[r][c] = 2;
    f(r, c, d, A);
    int res = 0;
    for (int i=0; i<n; i++) {
        for (int j=0; j<m; j++) {
            if (A[i][j] == 2) res++;
        }
    }
    cout << res << '\n';
    return 0;
}