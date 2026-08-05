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
const int dx[] = {-1,-1,0,1,1,1,0,-1};
const int dy[] = {0,1,1,1,0,-1,-1,-1};

struct node {
    int r,c,m,s,d;
};

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    int N,M,K; cin>>N>>M>>K;

    vector<node> cur(M);

    for (auto &[r,c,m,s,d] : cur) {
        cin>>r>>c>>m>>s>>d;
        --r, --c;
    }

    while (K--) {
        vector<node> tmp[50][50];

        for (auto &[r,c,m,s,d] : cur) {
            int nr = ((r+s*dx[d])%N+N)%N, nc = ((c+s*dy[d])%N+N)%N;
            tmp[nr][nc].push_back({nr,nc,m,s,d});
        }

        vector<node> nxt;

        for (int i=0; i<N; i++) {
            for (int j=0; j<N; j++) {

                int sz = sz(tmp[i][j]);
                if (sz == 0) continue;
                if (sz == 1) {
                    nxt.push_back(tmp[i][j][0]);
                    continue;
                }

                int allm = 0;
                int alls = 0;
                bool allod = 1;
                bool allev = 1;

                for (auto &[r,c,m,s,d] : tmp[i][j]) {
                    allm += m;
                    alls += s;
                    if (d&1) allev = 0;
                    else allod = 0;
                }
                if (allm/5==0) continue;

                for (int nd=(allod||allev ? 0 : 1); nd<=7; nd+=2) {
                    nxt.push_back({i,j,allm/5, alls/sz, nd});
                }

            }
        }
        swap(cur,nxt);

    }

    int res = 0;

    for (auto &[r,c,m,s,d] : cur) {
        res += m;
    }

    cout<<res<<'\n';


    return 0;
}