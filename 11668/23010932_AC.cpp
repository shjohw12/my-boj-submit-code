#include <bits/stdc++.h>
#define int long long
#define zmrl(x) (int)((x).size())
#define ahen(x) (x).begin(), (x).end()
#define pb push_back
#define fi first
#define se second
using namespace std;
using pii = pair<int, int>;
using pp = pair<pii, pii>;

pii operator+(pii a, pii b) { return {a.fi+b.fi, a.se+b.se}; }
pii operator-(pii a, pii b) { return {a.fi-b.fi, a.se-b.se}; }
int operator%(pii a, pii b) { return a.fi*b.se - a.se*b.fi; }

vector<int> adj[2020], rev[2020];
vector<int> post;
bool visited[2020];
int sccinv[2020];
int cnt;

void dfs(int cur) {
    visited[cur] = true;
    for (auto &nxt : rev[cur]) {
        if (!visited[nxt]) dfs(nxt);
    }
    post.pb(cur);
}

void dfs2(int cur) {
    visited[cur] = false;
    sccinv[cur] = cnt;
    for (auto &nxt : adj[cur]) {
        if (visited[nxt]) dfs2(nxt);
    }
}

int ccw(pii a, pii b, pii c) {
    // AB와 AC 외적
    int dir = (b-a)%(c-a);
    return dir < 0 ? -1 : !!dir;
}

bool cross(pp a, pp b) {
    pii A = a.fi, B = a.se, C = b.fi, D = b.se;
    // AB를 기준으로 C, D의 위치, CD를 기준으로 A, B의 위치.
    int c1 = ccw(A, B, C)*ccw(A, B, D);
    int c2 = ccw(C, D, A)*ccw(C, D, B);
    // 네 점이 일직선 위에 있는 경우
    if (!c1 && !c2) {
        if (A > B) swap(A, B);
        if (C > D) swap(C, D);
        // A C B D 순서이면 교차
        return C <= B && A <= D;
    }
    return c1 <= 0 && c2 <= 0;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n,m; cin>>n>>m;
    pii A[1010];
    for (int i=1; i<=n; i++) {
        int x,y; cin>>x>>y;
        A[i] = {x, y};
    }
    pp pipe[1010];
    for (int i=1; i<=m; i++) {
        int s,x,y; cin>>s>>x>>y;
        pipe[i] = {{A[s].fi, A[s].se}, {x, y}};
    }
    for (int i=1; i<m; i++) {
        for (int j=i+1; j<=m; j++) {
            if (cross(pipe[i], pipe[j])) {
                if (pipe[i].se == pipe[j].fi || pipe[j].se == pipe[i].fi || pipe[i].fi == pipe[j].fi) continue;
                adj[i*2+1].pb(j*2);
                rev[j*2].pb(i*2+1);
                adj[i*2].pb(j*2+1);
                rev[j*2+1].pb(i*2);
                adj[j*2+1].pb(i*2);
                rev[i*2].pb(j*2+1);
                adj[j*2].pb(i*2+1);
                rev[i*2+1].pb(j*2);
            }
        }
    }
    for (int i=2; i<=m*2+1; i++) {
        if (!visited[i]) dfs(i);
    }
    reverse(ahen(post));
    for (auto &cur : post) {
        if (visited[cur]) {
            cnt++;
            dfs2(cur);
        }
    }
    for (int i=1; i<=m; i++) {
        if (sccinv[i*2] == sccinv[i*2+1]) {
            cout << "impossible" << '\n';
            return 0;
        }
    }
    cout << "possible" << '\n';
    return 0;
}