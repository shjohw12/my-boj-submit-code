#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nsize = 21;
const int inf = 1e9;

vector <pii> w1[nsize];
vector <pii> w2[nsize];
bool visited[nsize];
int res = inf;
vector <pii> dp[nsize];

void dfs(int vtx, int cw1, int cw2) {
    if (vtx == 1) {
        res = min(res, cw1*cw2);
        return;
    }
    visited[vtx] = true;
    for (int i = 0; i < w1[vtx].size(); i++) {
        if (!visited[w1[vtx][i].se]) {
            bool valid = true;
            for (pii p : dp[w1[vtx][i].se]) {
                if (cw1 + w1[vtx][i].fi >= p.fi &&
                cw2 + w2[vtx][i].fi >= p.se) {
                    valid = false;
                    break;
                }
            }
            if (valid) {
                dp[w1[vtx][i].se].pb({cw1 + w1[vtx][i].fi,
                cw2 + w2[vtx][i].fi});
                dfs(w1[vtx][i].se, cw1 + w1[vtx][i].fi,
                cw2 + w2[vtx][i].fi);
            }
        }
    }
    visited[vtx] = false;
}

int main() {
    int n;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            char c;
            scanf(" %c", &c);
            if (c != '.') w1[i].pb({c - '0', j});
        }
    }
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            char c;
            scanf(" %c", &c);
            if (c != '.') w2[i].pb({c - '0', j});
        }
    }
    dfs(0, 0, 0);
    printf("%d", (res == inf) ? -1 : res);
    return 0;
}