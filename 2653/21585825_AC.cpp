#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 105;

int A[N][N], B[N], cnt;
vector <int> res[N];

int main() {
    int n; scanf("%d", &n);
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=n; j++) scanf("%d", &A[i][j]);
    }
    for (int i=1; i<=n; i++) {
        if (B[i] == 2) continue;
        vector <int> v;
        for (int j=1; j<=n; j++) {
            if (!A[i][j]) {
                if (B[j] == 2) {
                    printf("0");
                    return 0;
                }
                B[j] = 1;
                v.pb(j);
            }
        }
        if (v.size() == 1) {
            printf("0");
            return 0;
        }
        for (int a : v) {
            for (int j=1; j<=n; j++) {
                if (!A[a][j] && B[j] != 1) {
                    printf("0");
                    return 0;
                }
            }
        }
        cnt++;
        for (int a : v) {
            B[a] = 2;
            res[cnt].pb(a);
        }
    }
    printf("%d\n", cnt);
    for (int i=1; i<=cnt; i++) {
        for (int a : res[i]) printf("%d ", a);
        putchar('\n');
    }
    return 0;
}