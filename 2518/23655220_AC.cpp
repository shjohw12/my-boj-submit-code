#include<bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;

int dp[105][105][105][3];
bool inq[105][105][105][3];

struct qd {
    int x,y,z,w;
};

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);

    int n; cin>>n;

    vector<int> v[3];

    v[0].pb(1); v[1].pb(n/3+1); v[2].pb(n/3*2+1);

    for (int i=0; i<3; i++) {
        int m; cin>>m;
        while (m--) {
            int a; cin>>a;
            v[i].pb((a-n/3*i+n)%n);
        }
    }

    memset(dp, 0x77, sizeof(dp));

    queue<qd> q;

    q.push({0,0,0,0});
    dp[0][0][0][0] = 0;

    while (zmrl(q)) {
        qd cur = q.front(); q.pop();

        int x=cur.x, y=cur.y, z=cur.z, w=cur.w;

        inq[x][y][z][w] = false;

        int s;
        if (!w) s=v[0][x];
        else if (w==1) s=v[1][y];
        else s=v[2][z];

        int ll=n, rr=n;


        if (x<zmrl(v[0])-1) {
            int nxt = v[0][x+1];
            ll = min(ll, (s-nxt+n)%n);
            rr = min(rr, (nxt-s+n)%n);
        }

        if (y<zmrl(v[1])-1) {
            int nxt = v[1][y+1];
            ll = min(ll, (s-nxt+n)%n);
            rr = min(rr, (nxt-s+n)%n);
        }

        if (z<zmrl(v[2])-1) {
            int nxt = v[2][z+1];
            ll = min(ll, (s-nxt+n)%n);
            rr = min(rr, (nxt-s+n)%n);
        }

        int xx=x, yy=y, zz=z, ww=0;

        if (x<zmrl(v[0])-1 && ll == (s-v[0][x+1]+n)%n) {
            ww=0;
            xx++;
        }

        if (y<zmrl(v[1])-1 && ll == (s-v[1][y+1]+n)%n) {
            ww=1;
            yy++;
        }

        if (z<zmrl(v[2])-1 && ll == (s-v[2][z+1]+n)%n) {
            ww=2;
            zz++;
        }

        if (dp[xx][yy][zz][ww] > dp[x][y][z][w] + ll) {
            dp[xx][yy][zz][ww] = dp[x][y][z][w] + ll;
            if (!inq[xx][yy][zz][ww]) {
                inq[xx][yy][zz][ww] = true;
                q.push({xx,yy,zz,ww});
            }
        }

        xx=x, yy=y, zz=z;

        if (x<zmrl(v[0])-1 && rr == (v[0][x+1]-s+n)%n) {
            ww=0;
            xx++;
        }

        if (y<zmrl(v[1])-1 && rr == (v[1][y+1]-s+n)%n) {
            ww=1;
            yy++;
        }

        if (z<zmrl(v[2])-1 && rr == (v[2][z+1]-s+n)%n) {
            ww=2;
            zz++;
        }

        if (dp[xx][yy][zz][ww] > dp[x][y][z][w] + rr) {
            dp[xx][yy][zz][ww] = dp[x][y][z][w] + rr;
            if (!inq[xx][yy][zz][ww]) {
                inq[xx][yy][zz][ww] = true;
                q.push({xx,yy,zz,ww});
            }
        }

    }



    cout << min(dp[zmrl(v[0])-1][zmrl(v[1])-1][zmrl(v[2])-1][0],
    min(dp[zmrl(v[0])-1][zmrl(v[1])-1][zmrl(v[2])-1][1], dp[zmrl(v[0])-1][zmrl(v[1])-1][zmrl(v[2])-1][2])) << '\n';

    return 0;
}