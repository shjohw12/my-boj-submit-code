#include <bits/stdc++.h>
#define pb push_back
#define fi first
#define se second
using namespace std;
using ll = long long;
using pii = pair <int, int>;
using pll = pair <ll, ll>;

const int N = 2005, mod = 1e9+7;

char A[N][N];
int pw[N*N];

int main() {
    int n, m; scanf("%d%d", &n,&m);
    for (int i=1; i<=n; i++) {
        getchar();
        for (int j=1; j<=m; j++) A[i][j] = getchar();
    }
    pw[0] = 1;
    for (int i=1; i<=n*m; i++) pw[i]=pw[i-1]*2%mod;
    int cnt = 0;
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=m; j++) {
            bool flag = true;
            for (int k=0; k<4; k++) {
                int ii=i+"1102"[k]-'1', jj=j+"0211"[k]-'1';
                if (ii >= 1 && ii <= n && jj >= 1 && jj <= m && A[ii][jj] != A[i][j]) {
                    flag = false;
                    break;
                }
            }
            if (flag) cnt++;
        }
    }
    printf("%d\n", pw[cnt]);
    return 0;
}