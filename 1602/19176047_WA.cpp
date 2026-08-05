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
const int Size = 5e2+1;

int vtxTime[Size];
pii edgeTime[Size][Size];
int resTime[Size][Size];
int main() {
    int n, m, q;
    scanf("%d %d %d", &n, &m, &q);
    for (int i = 1; i <= n; i++) {
        scanf(" %d", &vtxTime[i]);
    }
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            edgeTime[i][j] = mp(-1, 0);
        }
    }
    while (m--) {
        int a, b, d;
        scanf(" %d %d %d", &a, &b, &d);
        edgeTime[a][b] = edgeTime[b][a] = mp(d, 0);
    }
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (edgeTime[i][j].first > 0) {
                edgeTime[i][j].second = Max(vtxTime[i], vtxTime[j]);
                resTime[i][j] = edgeTime[i][j].first + edgeTime[i][j].second;
            }
        }
    }
    for (int k = 1; k <= n; k++) {
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                if (i == j) continue;
                if (edgeTime[i][k].first > 0 && edgeTime[k][j].first > 0) {
                    if (edgeTime[i][j].first < 0) {
                        edgeTime[i][j] = mp(edgeTime[i][k].first + edgeTime[k][j].first,
                        Max(edgeTime[i][k].second, edgeTime[k][j].second));
                        resTime[i][j] = edgeTime[i][j].first + edgeTime[i][j].second;
                    }
                    else {
                        if (edgeTime[i][j].first > edgeTime[i][k].first + edgeTime[k][j].first) {
                            edgeTime[i][j] = mp(edgeTime[i][k].first + edgeTime[k][j].first,
                            Max(edgeTime[i][k].second, edgeTime[k][j].second));
                            resTime[i][j] = Min(edgeTime[i][j].first + edgeTime[i][j].second, resTime[i][j]);
                        }
                        else resTime[i][j] = Min(edgeTime[i][k].first + edgeTime[k][j].first +
                        Max(edgeTime[i][k].second, edgeTime[k][j].second), resTime[i][j]);
                    }
                }
            }
        }
    }
    while (q--) {
        int s, t;
        scanf(" %d %d", &s, &t);
        if (s == t) printf("%d\n", vtxTime[s]);
        else printf("%d\n", resTime[s][t] ? resTime[s][t] : -1);
    }
    return 0;
}