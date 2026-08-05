#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 1005;

bool A[N][N];

double dist(pii p1, pii p2) {
    p1.fi -= p2.fi, p1.se -= p2.se;
    return sqrt(p1.fi*p1.fi+p1.se*p1.se);
}

int main() {
    int n;
    scanf("%d",&n);
    pii sk, pf;
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n; j++) {
            int a;
            scanf("%d", &a);
            if (a==2) sk={i,j};
            if (a==5) pf={i,j};
            if (a==1) A[i][j] = true;
        }
    }
    if (dist(sk, pf) < 5) {
        printf("0");
        return 0;
    }
    int cnt = 0;
    for (int i=min(sk.fi, pf.fi); i<=max(sk.fi, pf.fi); i++) {
        for (int j=min(sk.se, pf.se); j<=max(sk.se, pf.se); j++) {
            if (A[i][j]) cnt++;
        }
    }
    printf("%d\n", (cnt >= 3) ? 1 : 0);
    return 0;
}