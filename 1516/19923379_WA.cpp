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
        if (in[i] == 0) q.push({i, T[i]});
    }
    while (!q.empty()) {
        pii p = q.front();
        q.pop();
        res[p.fi] = p.se;
        for (int c : g[p.fi]) {
            if ((--in[c]) == 0) q.push({c, T[c] + p.se});
        }
    }
    for (int i = 1; i <= n; i++) printf("%d\n", res[i]);
    return 0;
}