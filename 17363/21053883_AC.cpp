#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int N = 105;

char A[N][N];
int main() {
    int n, m;
    scanf("%d%d", &n,&m);
    for (int i=1; i<=n; i++) {
        getchar();
        for (int j=1; j<=m; j++) {
            A[m+1-j][i] = getchar();
        }
    }
    for (int i=1; i<=m; i++) {
        for (int j=1; j<=n; j++) {
            if (A[i][j] == 46 || A[i][j] == 79) putchar(A[i][j]);
            else if (A[i][j] == 45) putchar('|');
            else if (A[i][j] == 124) putchar('-');
            else if (A[i][j] == 47) putchar(92);
            else if (A[i][j] == 92) putchar(47);
            else if (A[i][j] == 94) putchar(60);
            else if (A[i][j] == 60) putchar(118);
            else if (A[i][j] == 118) putchar(62);
            else putchar(94);
        }
        putchar('\n');
    }
    return 0;
}