#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int nsize = 505;

int T[nsize];
int in[nsize];
vector <int> g[nsize];
queue <pii> q;
int res[nsize];
int main() {
    int n;
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {
        int t;
        scanf("%d", &t);
        T[i] = t;
        int p;
        scanf("%d", &p);
        while (p > 0) {
            in[i]++;
            g[p].pb(i);
            scanf("%d", &p);
        }
    }
    for (int i = 1; i <= n; i++) {
        if (in[i] == 0) q.push({i, res[i] = T[i]});
    }
    while (!q.empty()) {
        pii p = q.front();
        q.pop();
        for (int c : g[p.fi]) {
            res[c] = max(res[c], p.se);
            if ((--in[c]) == 0) {
                res[c] += T[c];
                q.push({c, res[c]});
            }
        }
    }
    for (int i = 1; i <= n; i++) printf("%d\n", res[i]);
    return 0;
}