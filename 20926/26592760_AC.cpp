#include<bits/stdc++.h>
#define int long long
#define sz(x) (int)(x).size()
#define all(x) (x).begin(),(x).end()
#define pb push_back
#define mp make_pair
#define mt make_tuple
#define x first
#define y second
using namespace std;
using pi = pair<int,int>;
using ti = tuple<int,int,int,int>;

const int inf = 0x3f3f3f3f3f3f3f3f;
const int minf = 0xc0c0c0c0c0c0c0c0;
const int dx[] = {-1, 0, 0, 1};
const int dy[] = {0, -1, 1, 0};

char A[505][505];
int dist[505][505][4];

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int w,h; cin>>h>>w;
    for (int i=1; i<=w; i++) cin>>(A[i]+1);
    pi S=mp(0,0);
    pi T;
    for (int i=1; i<=w; i++) {
        for (int j=1; j<=h; j++) {
            if (A[i][j] == 'T') {
                S = mp(i,j);
            }
            else if (A[i][j] == 'E') {
                T = mp(i,j);
            }
        }
    }
    memset(dist, 0x3f, sizeof dist);
    priority_queue<ti,vector<ti>,greater<ti> > pq;
    for (int i=0; i<4; i++) {
        pq.push(mt(dist[S.x][S.y][i]=0, S.x, S.y, i));
    }
    while (sz(pq)) {
        auto [curdist, x, y, dir] = pq.top(); pq.pop();
        if (dist[x][y][dir] != curdist) continue;
        int xx = x+dx[dir], yy = y+dy[dir];
        if (!A[xx][yy] || A[xx][yy] == 'H') continue;
        if (A[xx][yy] == 'R') {
            for (int i=0; i<4; i++) {
                if (dist[x][y][i] > curdist) {
                    pq.push(mt(dist[x][y][i]=curdist, x, y, i));
                }
            }
        }
        else if (A[xx][yy] == 'E') {
            dist[xx][yy][dir] = min(dist[xx][yy][dir], curdist);
        }
        else {
            int nxtdist = A[xx][yy] - '0';
            if (dist[xx][yy][dir] > curdist+nxtdist) {
                pq.push(mt(dist[xx][yy][dir]=curdist+nxtdist, xx, yy, dir));
            }
        }
    }
    int res = inf;
    for (int i=0; i<4; i++) res = min(res, dist[T.x][T.y][i]);
    if (res == inf) res = -1;
    cout<<res<<'\n';
    return 0;
}