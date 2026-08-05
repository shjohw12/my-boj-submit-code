#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define fi first
#define se second
typedef long long ll;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
typedef vector < vector<bool> > matrix;

int n;

matrix f(matrix m, int p) {
    if (p == 1) return m;
    m = f(m, p/2);
    vector < vector<bool> > ret(n+1, vector<bool>(n+1));
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            bool exist = false;
            for (int k = 1; k <= n; k++) {
                exist = exist || (m[i][k] && m[k][j]);
            }
            ret[i][j] = exist;
        }
    }
    return ret;
}


int main() {
    int k, m;
    scanf("%d%d%d", &n,&k,&m);
    vector < vector<bool> > A(n+1, vector<bool>(n+1, false));
    for (int i = 1; i <= n; i++) {
        int a,b;
        scanf("%d%d", &a,&b);
        A[i][a] = A[i][b] = true;
    }
    A = f(A, k);
    while (m--) {
        int a,b;
        scanf("%d%d", &a,&b);
        printf("%s\n", A[a][b] ? "death" : "life");
    }
    return 0;
}