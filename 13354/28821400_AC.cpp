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

    int cnt = 0;

    vector<vector<bool> > vis(n+5, vector<bool>(m+5, 0));

    for (int i=1; i<=n; i++) {
        for (int j=1; j<=m; j++) {
            if (A[i][j]) continue;
            vis[i][j] = 1;
            ++cnt;
            vector<pi> v;
            for (int k=0; k<4; k++) {
                int ii = i + dx[k], jj = j + dy[k];
                if (ii >= 1 && ii <= n && jj >= 1 && jj <= m && vis[ii][jj]) {
                    pi f = Find(pi(ii,jj));
                    if (f.x == i && f.y == j) continue;
                    v.push_back(f);
                }
            }
            sort(all(v));
            v.erase(unique(all(v)), v.end());
            cnt -= sz(v);
            for (auto &[x,y] : v) {
                root[x][y] = pi(i,j);
            }
        }
    }
    reverse(all(query));


    vector<int> res; res.reserve(q);

    for (auto &[x1,y1,x2,y2] : query) {

        res.push_back(cnt);

        if (x1 == x2) {
            for (int i=y1; i<=y2; i++) {
                if (--A[i][x1] == 0) {
                    ++cnt;

                    vector<pi> v;
                    for (int k=0; k<4; k++) {
                        int ii = i + dx[k], jj = x1 + dy[k];
                        if (ii >= 1 && ii <= n && jj >= 1 && jj <= m && !A[ii][jj]) {
                            v.push_back(Find(pi(ii,jj)));
                        }
                    }
                    sort(all(v));
                    v.erase(unique(all(v)), v.end());
                    cnt -= sz(v);
                    for (auto &[x,y] : v) {
                        root[x][y] = pi(i,x1);
                    }

                }
            }
        }
        else {
            for (int i=x1; i<=x2; i++) {
                if (--A[y1][i] == 0) {
                    ++cnt;

                    vector<pi> v;
                    for (int k=0; k<4; k++) {
                        int ii = y1 + dx[k], jj = i + dy[k];
                        if (ii >= 1 && ii <= n && jj >= 1 && jj <= m && !A[ii][jj]) {
                            v.push_back(Find(pi(ii,jj)));
                        }
                    }
                    sort(all(v));
                    v.erase(unique(all(v)), v.end());
                    cnt -= sz(v);
                    for (auto &[x,y] : v) {
                        root[x][y] = pi(y1,i);
                    }

                }
            }
        }
    }


    reverse(all(res));
    for (auto &i : res) cout<<i<<'\n';

    return 0;
}