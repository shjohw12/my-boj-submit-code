#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define mp make_pair
#define Swap(x, y, Type) { \
    Type Tmp = (x); \
    (x) = (y); \
    (y) = Tmp; \
}
typedef long long ll;
typedef unsigned long long ull;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
typedef pair <int, bool> pib;
const int nsize = 101;
const int msize = 501;
const int inf = 1e9;

int n, m, x, y;
vector <pib> v[nsize];
int dp[nsize][msize];

int f(int curs, int curg, int dest, int val) {
    vector <pib> tmp = v[curs];
    int start = 0, end = tmp.size() - 1;
    while (start < end) {
        int h = (start + end) / 2;
        if (tmp[h].first < curg) start = h + 1;
        else end = h;
    }
    if (dp[curs][curg] >= 0) return val + dp[curs][curg];
    if (tmp.size() < 1 || tmp[start].first < curg) {
        if (curs == dest) return val;
        if (curg >= m) return val + abs(curs - dest) * y;
        int res = inf;
        if (curs > 1) res = min(res, f(curs - 1, curg + 1, dest, val + y));
        if (curs < n) res = min(res, f(curs + 1, curg + 1, dest, val + y));
        return (dp[curs][curg] = res - val) + val;
    }
    int res = f(curs, tmp[start].first + 1, dest, val + x);
    if (tmp[start].second) { // right
        res = min(res, f(curs + 1, tmp[start].first + 1, dest, val));
        if (curs > 1) res = min(res, f(curs - 1, tmp[start].first + 1, dest, val + y));
    }
    else { // left
        res = min(res, f(curs - 1, tmp[start].first + 1, dest, val));
        if (curs < n) res = min(res, f(curs + 1, tmp[start].first + 1, dest, val + y));
    }
    return (dp[curs][curg] = res - val) + val;
}

int main() {
    int a, b;
    scanf("%d %d %d %d %d %d", &n, &m, &a, &b, &x, &y);
    for (int i = 1; i <= m; i++) {
        int p;
        scanf(" %d", &p);
        v[p+1].pb({i, false});
        v[p].pb({i, true});
    }
    memset(dp, -1, sizeof(dp));
    printf("%d", f(a, 0, b, 0));
    return 0;
}