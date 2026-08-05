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

char A[10][10];
bool chk[10][10];
bool visited[10][10];
vector<int> star;
vector<int> choice;
vector<int> choice2;
int res = 100;
int chkcnt = 0;

pi idx2xy(int idx) {
    return pi(idx/5, idx%5);
}

int xy2idx(int x, int y) {
    return x*5 + y;
}

int dist(pi p, pi q) {
    return abs(p.x-q.x) + abs(p.y-q.y);
}

void dfs2(int idx, int cnt) {
    if (!cnt) {
        int ret = 0;
        // for (auto &i : choice2) {
            // printf("%lld\n", i);
        // }
        // printf("\n\n\n");
        for (int i=0; i<sz(star); i++) {
            ret += dist(idx2xy(star[i]), idx2xy(choice2[i]));
        }
        res = min(res, ret);
        return;
    }
    for (int i=idx; i<sz(choice); i++) {
        swap(choice[i], choice[idx]);
        choice2.pb(choice[idx]);
        dfs2(idx+1, cnt-1);
        choice2.pop_back();
        swap(choice[i], choice[idx]);
    }
}

void chkdfs(int x, int y) {
    visited[x][y] = 1;
    for (int k=0; k<4; k++) {
        int nx = x+dx[k], ny = y+dy[k];
        if (nx < 0 || nx >= 5 || ny < 0 || ny >= 5 || visited[nx][ny] || !chk[nx][ny]) continue;
        chkcnt++;
        chkdfs(nx, ny);
    }
}

void dfs(int idx, int cnt) {
    if (!cnt) {
        assert(sz(choice) == sz(star));
        memset(visited, 0, sizeof visited);
        chkcnt = 1;
        chkdfs(choice[0]/5, choice[0]%5);
        // check
        if (chkcnt == sz(star)) {
            dfs2(0, sz(star));
        }
        return;
    }
    for (int i=idx; i<25; i++) {
        choice.pb(i);
        chk[i/5][i%5] = 1;
        dfs(i+1, cnt-1);
        choice.pop_back();
        chk[i/5][i%5] = 0;
    }
}

signed main() {
    ios::sync_with_stdio(0); cin.tie(0);

    for (int i=0; i<5; i++) cin>>A[i];
    int cnt = 0;
    for (int i=0; i<5; i++) {
        for (int j=0; j<5; j++) {
            if (A[i][j] == '*') {
                ++cnt;
                star.pb(xy2idx(i, j));
            }
        }
    }
    dfs(0, cnt);
    cout<<res<<'\n';
    return 0;
}