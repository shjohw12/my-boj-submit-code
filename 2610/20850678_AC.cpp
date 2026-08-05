#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 105;
const int inf = 1e9;

int Set[N];
int dist[N][N];
map <int, pii> M;

int Find(int x) {
    if (Set[x] == x) return x;
    return Set[x] = Find(Set[x]);
}


int main() {
    int n, m;
    scanf("%d%d", &n,&m);
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n; j++) dist[i][j] = inf;
    }
    for (int i=1; i<=n; i++) Set[i] = i;
    while (m--) {
        int a,b;
        scanf("%d%d", &a,&b);
        dist[a][b] = dist[b][a] = 1;
        a = Find(a), b = Find(b);
        if (a != b) Set[a] = b;
    }
    for (int k=1; k<=n; k++) {
        for (int i=1; i<=n; i++) {
            for (int j=1; j<=n; j++) {
                if (dist[i][j] > dist[i][k]+dist[k][j])
                    dist[i][j] = dist[i][k]+dist[k][j];
            }
        }
    }
    for (int i=1; i<=n; i++) {
        int cur = Find(i), tm = 0;
        for (int j=1; j<=n; j++) {
            if (i==j || dist[i][j]>=inf) continue;
            tm = max(tm, dist[i][j]);
        }
        if (!M.count(cur)) {
            M[cur] = {tm, i};
            continue;
        }
        if (M[cur].fi > tm) {
            M[cur] = {tm, i};
        }
    }
    set <int> res;
    for (pair <int, pii> p : M) res.insert(p.se.se);
    printf("%d\n", res.size());
    for (int a : res) printf("%d\n", a);
    return 0;
}