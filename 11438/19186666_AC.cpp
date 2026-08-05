#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define mp make_pair
#define Abs(x) ( ((x) < 0) ? (-(x)) : (x) )
#define Min(x, y) ( ((x) < (y)) ? (x) : (y) )
#define Max(x, y) ( ((x) > (y)) ? (x) : (y) )
#define Swap(x, y, type) { \
    type Tmp = (x); \
    (x) = (y); \
    (y) = Tmp; \
}
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
typedef pair <int, ll> pil;
typedef pair <ll, int> pli;
const int Size = 1e5+1;

int n, m;
vector <int> T[Size];
bool visited[Size];
int par[Size][21];
int level[Size];

void Tree(int cur, int lev) {
    visited[cur] = true;
    level[cur] = lev;
    vector <int>::iterator iter;
    for (int chd : T[cur]) {
        if (visited[chd]) continue;
        par[chd][0] = cur;
        Tree(chd, lev + 1);
    }
}

int main() {
    scanf("%d", &n);
    for (int i = 1; i < n; i++) {
        int a, b;
        scanf(" %d %d", &a, &b);
        T[a].pb(b); T[b].pb(a);
    }
    Tree(1, 0);
    for (int i = 1; i <= 20; i++) {
        for (int x = 1; x <= n; x++) {
            par[x][i] = par[par[x][i-1]][i-1];
        }
    }
    scanf(" %d", &m);
    while (m--) {
        int a, b;
        scanf(" %d %d", &a, &b);
        if (level[a] > level[b]) Swap(a, b, int);
        for (int i = 20; i >= 0; i--) {
            if ((level[b] - level[a]) >= (1 << i)) b = par[b][i];
        }
        if (a == b) {
            printf("%d\n", a);
            continue;
        }
        for (int i = 20; i >= 0; i--) {
            if (par[a][i] != par[b][i]) {
                a = par[a][i];
                b = par[b][i];
            }
        }
        printf("%d\n", par[a][0]);
    }
    return 0;
}