#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nmax = 2e3+5;

vector <int> adj[nmax], rev[nmax];
bitset<nmax> bs;
stack <int> s;
vector <int> bcc[nmax];
int bcc_num[nmax], bcc_cnt;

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

bool check(int vtx) {
    bs[vtx] = true;
    if (vtx == 1) return false;
    bool ret = true;
    for (int next : adj[vtx]) {
        if (!bs[vtx]) ret = ret && check(next);
    }
    return ret;
}

int main() {
    while (1) {
        int n, m;
        if (scanf("%d%d", &n,&m) != 2) break;
        for (int i = 1; i <= 2*n; i++) {
            adj[i].clear(), rev[i].clear(), bcc[i].clear(), bcc_num[i] = 0;
        }
        bs.reset();
        bcc_cnt = 1;
        bool agr = false, neg = false;
        while (m--) {
            int a, b;
            scanf("%d%d", &a,&b);
            if (a == 1 || b == 1) agr = true;
            if (a == -1 || b == -1) neg = true;
            a = (a > 0) ? a*2 : (-a)*2-1;
            b = (b > 0) ? b*2 : (-b)*2-1;
            adj[(a & 1) ? a+1 : a-1].pb(b);
            adj[(b & 1) ? b+1 : b-1].pb(a);
            rev[b].pb((a & 1) ? a+1 : a-1);
            rev[a].pb((b & 1) ? b+1 : b-1);
        }
        if ((!agr) && neg) {
            printf("no\n");
            continue;
        }
        for (int i = 1; i <= 2*n; i++) {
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
        int i;
        for (i = 1; i <= n; i++) {
            if (bcc_num[i*2] == bcc_num[i*2-1]) {
                printf("no\n");
                break;
            }
        }
        if (i <= n) continue;
        printf("%s\n", check(2) ? "yes" : "no");
    }
    return 0;
}