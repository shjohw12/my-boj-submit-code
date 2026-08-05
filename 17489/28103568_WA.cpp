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
const int dx[] = {-1, 0, 0, 1};
const int dy[] = {0, -1, 1, 0};

char A[105][105];
char match[105];
int dist[105][105];
vector<int> adj[105][105];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int n,m,L; cin>>n>>m>>L;
    string pt; cin>>pt;
    for (int i=1; i<=n; i++) cin>>(A[i]+1);
    for (int i=0; i<L; i++) {
        match[pt[i]-'a'] = pt[(i+1)%L];
    }

    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n; j++) {
            int cur = A[i][j] - 'a';
            for (int k=0; k<4; k++) {
                int ii = i+dx[k], jj = j+dy[k];
                if (A[ii][jj] == match[cur]) {
                    adj[i][j].pb(k);
                }
            }
        }
    }

    memset(dist, 0x3f, sizeof dist);
    dist[1][1] = 0;

    for (int tt=n*n-1; tt; tt--) {
        for (int i=1; i<=n; i++) {
            for (int j=1; j<=n; j++) {
                if (dist[i][j] == inf) continue;
                for (auto &k : adj[i][j]) {
                    int ii = i+dx[k], jj = j+dy[k];
                    if (dist[ii][jj] > dist[i][j] - 1) {
                        dist[ii][jj] = dist[i][j] - 1;
                    }
                }
            }
        }
    }

    int res = inf;
    pi P;
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n; j++) {
            if (A[i][j] == pt.back()) {
                if (dist[i][j] < res) {
                    res = dist[i][j];
                    P = pi(i, j);
                }
            }
        }
    }

    if (res == inf) cout<<-1<<'\n';

    for (int tt=L; tt; tt--) {
        for (int i=1; i<=n; i++) {
            for (int j=1; j<=n; j++) {
                if (dist[i][j] == inf) continue;
                for (auto &k : adj[i][j]) {
                    int ii = i+dx[k], jj = j+dy[k];
                    if (dist[ii][jj] > dist[i][j] - 1) {
                        dist[ii][jj] = dist[i][j] - 1;
                    }
                }
            }
        }
    }


    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n; j++) {
            if (A[i][j] == pt.back()) {
                if (dist[i][j] < res) {
                    cout<<-1<<'\n';
                    return 0;
                    res = dist[i][j];
                    P = pi(i, j);
                }
            }
        }
    }

    cout<<(-res+1)/L<<'\n';
    cout<<P.x<<' '<<P.y<<'\n';

    return 0;
}