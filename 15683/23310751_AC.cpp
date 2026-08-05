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

int n,m;
int sz;
vector<pii> cc;


// 0 up 1 right 2 down 3 left
void f(int r, int c, int d, vector<vector<int> > &v) {
    if (!r || r>n || !c || c>m || v[r][c] == 6) return;
    if (!v[r][c]) v[r][c] = 7;
    if (!d) f(r-1, c, d, v);
    else if (d==1) f(r, c+1, d, v);
    else if (d==2) f(r+1, c, d, v);
    else f(r, c-1, d, v);
}


int dfs(vector<vector<int> > v, int idx) {

    if (idx == sz) {
        int ret = 0;
        for (int i=1; i<=n; i++) {
            for (int j=1; j<=m; j++) {
                if (!v[i][j]) ret++;
            }
        }


        return ret;
    }

    int r = cc[idx].fi, c = cc[idx].se;

    if (v[r][c] == 1) {
        vector<vector<int> > nv = v;
        f(r, c, 0, nv);
        int ret = dfs(nv, idx+1);

        nv = v;
        f(r, c, 1, nv);
        ret = min(ret, dfs(nv, idx+1));


        nv = v;
        f(r, c, 2, nv);
        ret = min(ret, dfs(nv, idx+1));


        nv = v;
        f(r, c, 3, nv);
        ret = min(ret, dfs(nv, idx+1));


        return ret;
    }
    else if (v[r][c] == 2) {

        vector<vector<int> > nv = v;
        f(r, c, 0, nv);
        f(r, c, 2, nv);
        int ret = dfs(nv, idx+1);


        nv = v;
        f(r, c, 3, nv);
        f(r, c, 1, nv);
        ret = min(ret, dfs(nv, idx+1));

        return ret;
    }
    else if (v[r][c] == 3) {
        // 0 up 1 right 2 down 3 left

        vector<vector<int> > nv = v;

        f(r, c, 0, nv);
        f(r, c, 1, nv);
        int ret = dfs(nv, idx+1);



        nv = v;
        f(r, c, 1, nv);
        f(r, c, 2, nv);
        ret = min(ret, dfs(nv, idx+1));



        nv = v;
        f(r, c, 2, nv);
        f(r, c, 3, nv);
        ret = min(ret, dfs(nv, idx+1));



        nv = v;
        f(r, c, 3, nv);
        f(r, c, 0, nv);
        ret = min(ret, dfs(nv, idx+1));


        return ret;

    }
    else if (v[r][c] == 4) {
        // 0 up 1 right 2 down 3 left

        vector<vector<int> > nv = v;

        f(r, c, 0, nv);
        f(r, c, 1, nv);
        f(r, c, 2, nv);
        int ret = dfs(nv, idx+1);


        nv = v;
        f(r, c, 0, nv);
        f(r, c, 1, nv);
        f(r, c, 3, nv);
        ret = min(ret, dfs(nv, idx+1));



        nv = v;
        f(r, c, 0, nv);
        f(r, c, 2, nv);
        f(r, c, 3, nv);
        ret = min(ret, dfs(nv, idx+1));

        nv = v;
        f(r, c, 1, nv);
        f(r, c, 2, nv);
        f(r, c, 3, nv);
        ret = min(ret, dfs(nv, idx+1));

        return ret;


    }
    else {
        // 0 up 1 right 2 down 3 left

        vector<vector<int> > nv = v;

        f(r, c, 0, nv);
        f(r, c, 1, nv);
        f(r, c, 2, nv);
        f(r, c, 3, nv);


        return dfs(nv, idx+1);
    }

}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    cin>>n>>m;
    vector<vector<int> > A(n+2, vector<int>(m+2, 6));
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=m; j++) cin>>A[i][j];
    }

    for (int i=1; i<=n; i++) {
        for (int j=1; j<=m; j++) {
            if (A[i][j] >= 1 && A[i][j] <= 5) cc.pb({i, j});
        }
    }

    sz = zmrl(cc);


    cout << dfs(A, 0) << '\n';

    return 0;
}