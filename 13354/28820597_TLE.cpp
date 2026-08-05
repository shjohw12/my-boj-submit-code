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

int n,m;
int A[1010][1010];
pi root[1010][1010];

pi Find(pi p) {
    return root[p.x][p.y] == pi(p.x, p.y) ? pi(p.x, p.y) : root[p.x][p.y] = Find(root[p.x][p.y]);
}

void Union(int i, int j, int ii, int jj) {
    pi f1 = Find(pi(i,j)), f2 = Find(pi(ii,jj));
    if (f1 != f2) {
        root[f1.x][f1.y] = f2;
    }
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    using qi = tuple<int,int,int,int>;
    int q; cin>>n>>m>>q;
    swap(n,m);
    vector<qi> query(q);
    for (auto &[x1,y1,x2,y2] : query) {
        cin>>x1>>y1>>x2>>y2;
        if (x1 == x2) {
            for (int i=y1; i<=y2; i++) {
                A[i][x1]++;
            }
        }
        else {
            for (int i=x1; i<=x2; i++) {
                A[y1][i]++;
            }
        }
    }

    for (int i=1; i<=n; i++) {
        for (int j=1; j<=m; j++) {
            root[i][j] = pi(i, j);
        }
    }

    for (int i=1; i<=n; i++) {
        for (int j=1; j<=m; j++) {
            if (A[i][j]) continue;
            for (int k=0; k<4; k++) {
                int ii = i + dx[k], jj = j + dy[k];
                if (ii >= 1 && ii <= n && jj >= 1 && jj <= m && !A[ii][jj]) {
                    Union(i,j,ii,jj);
                }
            }
        }
    }


    reverse(all(query));


    vector<int> res; res.reserve(q);

    for (auto &[x1,y1,x2,y2] : query) {

        vector<vector<bool> > chk(n+5, vector<bool>(m+5));

        int cnt = 0;

        for (int i=1; i<=n; i++) {
            for (int j=1; j<=m; j++) {
                if (A[i][j]) continue;
                pi ret = Find(pi(i,j));
                if (!chk[ret.x][ret.y]) {
                    // printf("%lld %lld\n", i, j);
                    ++cnt;
                    chk[ret.x][ret.y] = 1;
                }
            }
        }

        // printf("\n\n\n\n");

        res.push_back(cnt);

        if (x1 == x2) {
            for (int i=y1; i<=y2; i++) {
                if (--A[i][x1] == 0) {
                    for (int k=0; k<4; k++) {
                        int ii = i + dx[k], jj = x1 + dy[k];
                        if (ii >= 1 && ii <= n && jj >= 1 && jj <= m && !A[ii][jj]) {
                            Union(i,x1,ii,jj);
                        }
                    }
                }
            }
        }
        else {
            for (int i=x1; i<=x2; i++) {
                if (--A[y1][i] == 0) {
                    for (int k=0; k<4; k++) {
                        int ii = y1 + dx[k], jj = i + dy[k];
                        if (ii >= 1 && ii <= n && jj >= 1 && jj <= m && !A[ii][jj]) {
                            Union(y1,i,ii,jj);
                        }
                    }
                }
            }
        }
    }


    reverse(all(res));
    for (auto &i : res) cout<<i<<'\n';

    return 0;
}