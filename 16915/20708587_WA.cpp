#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 2e5+5;

bitset<nmax> open;
pii room[nmax];

vector <int> adj[nmax], rev[nmax];
bitset<nmax> bs;
stack <int> s;
vector <int> bcc[nmax];
int bcc_num[nmax], bcc_cnt = 1;

void dfs(int vtx) {
    bs[vtx] = true;
    for (int next : rev[vtx]) {
        if (!bs[next]) dfs(next);
    }
    s.push(vtx);
}

void make_bcc(int vtx) {
    bs[vtx] = false;
    bcc[bcc_cnt].pb(vtx);
    bcc_num[vtx] = bcc_cnt;
    for (int next : adj[vtx]) {
        if (bs[next]) make_bcc(next);
    }
}

int main() {
    int n, m;
    scanf("%d%d",&n,&m);
    for (int i = 1; i <= n; i++) {
        int a;
        scanf("%d", &a);
        if (a > 0) open[i] = true;
    }
    for (int i = 1; i <= m; i++) {
        int k;
        scanf("%d", &k);
        while (k--) {
            int a;
            scanf("%d", &a);
            if (room[a].fi) room[a].se = i;
            else room[a].fi = i;
        }
    }
    // 홀수 : false, 짝수 : true
    for (int i = 1; i <= n; i++) {
        // 홀홀 / 짝짝
        int p1 = room[i].fi, p2 = room[i].se;
        if (open[i]) {
            adj[p1*2-1].pb(p2*2-1), rev[p2*2-1].pb(p1*2-1);
            adj[p2*2-1].pb(p1*2-1), rev[p1*2-1].pb(p2*2-1);
            adj[p1*2].pb(p2*2), rev[p2*2].pb(p1*2);
            adj[p2*2].pb(p1*2), rev[p1*2].pb(p2*2);
        }
        // 홀짝 / 짝홀
        else {
            adj[p1*2-1].pb(p2*2), rev[p2*2].pb(p1*2-1);
            adj[p2*2-1].pb(p1*2), rev[p1*2].pb(p2*2-1);
            adj[p1*2].pb(p2*2-1), rev[p2*2-1].pb(p1*2);
            adj[p2*2].pb(p1*2-1), rev[p1*2-1].pb(p2*2);
        }
    }
    for (int i = 1; i <= n*2; i++) {
        if (!bs[i]) dfs(i);
    }
    while (!s.empty()) {
        int cur = s.top();
        s.pop();
        if (bs[cur]) {
            make_bcc(cur);
            bcc_cnt++;
        }
    }
    for (int i = 1; i <= n; i++) {
        if ((bcc_num[i*2]) && bcc_num[i*2] == bcc_num[i*2-1]) {
            printf("0");
            return 0;
        }
    }
    printf("1");
    return 0;
}